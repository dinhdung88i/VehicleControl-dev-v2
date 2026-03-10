#include "control.h"
#include "cmsis_os.h"
#include "app_typedef.h"
#include "global.h"
#include "bldcMotor.h"
#include "stepMotor.h"
#include "math.h"
#include "config.h"
#include "can.h"
#include "cmsis_os2.h"
#include "stdlib.h"

osThreadId_t controlTaskHandle;
osThreadAttr_t controlTask_attributes = {
  .name = "controlTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
MotionMode_t motion_mode = ACKERMAN_MODE;
ControlMode_t control_mode = STANDBY_MODE;

RC_Cmd_t rc_cmd_received;
CAN_Cmd_t can_cmd_received;
MotionMode_t motion_cmd;

VehicleState_t vehicle_state;

float linear_vel_cmd = 0.0f;
float steering_angle_cmd = 0.0f;
float angular_vel_cmd = 0.0f;

double duty1 = 0.0f;
double duty2 = 0.0f;

double alpha1 ;
double alpha2 ;

uint8_t check_rc_on_off = 0x00; 
uint32_t last_rc_time = 0;
uint32_t now_rc;

extern volatile uint8_t system_control_mode; 
extern volatile uint8_t system_motion_mode;

ControlMode_t checkNewControlMode()
{
    static uint16_t last_ch5_val = 0; // 0 để khởi tạo lần đầu
    
    now_rc = osKernelGetTickCount();
    
    // 1. RÚT SẠCH HÀNG ĐỢI ĐỂ CHỐNG LAG: Luôn lấy gói tin RC mới nhất
    osStatus_t status_rc = osError;
    RC_Cmd_t temp_rc;
    while(osMessageQueueGet(remoteCmdQueueHandle, &temp_rc, NULL, 0) == osOK)
    {
        rc_cmd_received = temp_rc;
        status_rc = osOK;
    }

    if(status_rc == osOK)
    {
        last_rc_time = now_rc;
        check_rc_on_off = 0x00;

        // Khởi tạo vị trí công tắc ở lần đọc đầu tiên
        if (last_ch5_val == 0) last_ch5_val = rc_cmd_received.channels[5];

        // --- TAY CẦM CƯỚP QUYỀN ĐIỀU KHIỂN ---
        if (abs(rc_cmd_received.channels[5] - last_ch5_val) > 200) 
        {
            last_ch5_val = rc_cmd_received.channels[5]; 
            
            if (rc_cmd_received.channels[5] < 1200)      system_control_mode = STANDBY_MODE;
            else if (rc_cmd_received.channels[5] < 1800) system_control_mode = REMOTE_CONTROL_MODE;
            else                                         system_control_mode = CAN_CONTROL_MODE;
        }
    }
    else
    {
        // --- TIMEOUT TAY CẦM (> 200ms) ---
        if(now_rc - last_rc_time > 200)
        {
            check_rc_on_off = 0x02; 
            if (system_control_mode == REMOTE_CONTROL_MODE) {
                system_control_mode = STANDBY_MODE;
            }
        }
    }

    ControlMode_t new_mode = (ControlMode_t)system_control_mode;

    // BẮT SỰ KIỆN ĐỔI MODE ĐỂ RESET VẬN TỐC
    static ControlMode_t prev_control_mode = STANDBY_MODE;
    if (new_mode != prev_control_mode)
    {
        linear_vel_cmd = 0.0f;
        steering_angle_cmd = 0.0f;
        angular_vel_cmd = 0.0f;
        prev_control_mode = new_mode;
    }

    return new_mode;
}
void preTransistionMode()
{
    // Implement any necessary logic for pre-transition mode here
    // For example, you might want to gradually reduce speed or perform safety checks before switching modes
    setBLDCMotorDutyCycle(TIM_CHANNEL_1, 0);
    setBLDCMotorDutyCycle(TIM_CHANNEL_2, 0);
    setBLDCMotorDutyCycle(TIM_CHANNEL_3, 0);
    setBLDCMotorDutyCycle(TIM_CHANNEL_4, 0);
}

void inTransitionMode()
{
    // Implement any necessary logic for in-transition mode here
    // This could involve monitoring certain conditions or timers to determine when the transition is complete
    setBLDCMotorDutyCycle(TIM_CHANNEL_1, 0);
    setBLDCMotorDutyCycle(TIM_CHANNEL_2, 0);
    setBLDCMotorDutyCycle(TIM_CHANNEL_3, 0);
    setBLDCMotorDutyCycle(TIM_CHANNEL_4, 0);
}

void ackermanMotionControl()
{
    // Implement Ackerman steering control logic here
    if(steering_angle_cmd == 0.0f)
    {
        // Move straight
        // setBLDCMotorDutyCycle(TIM_CHANNEL_1, (int8_t)(linear_vel_cmd / MAX_SPEED * 100));
        // setBLDCMotorDutyCycle(TIM_CHANNEL_2, (int8_t)(linear_vel_cmd / MAX_SPEED * 100));
        // setBLDCMotorDutyCycle(TIM_CHANNEL_3, (int8_t)(linear_vel_cmd / MAX_SPEED * 100));
        // setBLDCMotorDutyCycle(TIM_CHANNEL_4, (int8_t)(linear_vel_cmd / MAX_SPEED * 100));
        duty1 = (int8_t)(linear_vel_cmd / MAX_SPEED * 100);
        duty2 = (int8_t)(linear_vel_cmd / MAX_SPEED * 100);
        alpha1 = 0.0f;
        alpha2 = 0.0f;
    }else{
        alpha1 = atan2(L*tan(steering_angle_cmd), L - D*tan(steering_angle_cmd));
        alpha2 = atan2(L*tan(steering_angle_cmd), L + D*tan(steering_angle_cmd));
        if(fabs(alpha1) > fabs(alpha2))
        {
            duty2 = (int8_t)(linear_vel_cmd / MAX_SPEED * 100);
            duty1 = (int8_t)(duty2 * sin(alpha2) / sin(alpha1));
        }
        else
        {
            duty1 = (int8_t)(linear_vel_cmd / MAX_SPEED * 100);
            duty2 = (int8_t)(duty1 * sin(alpha1) / sin(alpha2));
        }
    }
    setBLDCMotorDutyCycle(TIM_CHANNEL_1, (int8_t)duty1);
    setBLDCMotorDutyCycle(TIM_CHANNEL_2, (int8_t)duty2);
    setBLDCMotorDutyCycle(TIM_CHANNEL_3, (int8_t)duty1);
    setBLDCMotorDutyCycle(TIM_CHANNEL_4, (int8_t)duty2);
    setSteeringAngle(1, alpha1);
    setSteeringAngle(2, alpha2);
    setSteeringAngle(3, alpha1);
    setSteeringAngle(4, alpha2);

}

void obliqueMotionControl()
{
    // Implement oblique movement control logic here
    duty1 = (int8_t)(linear_vel_cmd / MAX_SPEED * 100);
    setBLDCMotorDutyCycle(TIM_CHANNEL_1, duty1);
    setBLDCMotorDutyCycle(TIM_CHANNEL_2, duty1);
    setBLDCMotorDutyCycle(TIM_CHANNEL_3, duty1);
    setBLDCMotorDutyCycle(TIM_CHANNEL_4, duty1);
    setSteeringAngle(1, steering_angle_cmd);
    setSteeringAngle(2, steering_angle_cmd);
    setSteeringAngle(3, steering_angle_cmd);
    setSteeringAngle(4, steering_angle_cmd);
}

void spinMotionControl()
{
    // Implement spinning control logic here
    duty1 = (int8_t)(angular_vel_cmd / MAX_ANGULAR_VELOCITY * 100);
    alpha1 = -atan2(L,D);
    alpha2 = atan2(L,D);
    setBLDCMotorDutyCycle(TIM_CHANNEL_1, -duty1);
    setBLDCMotorDutyCycle(TIM_CHANNEL_2, duty1);
    setBLDCMotorDutyCycle(TIM_CHANNEL_3, -duty1);
    setBLDCMotorDutyCycle(TIM_CHANNEL_4, duty1);
    setSteeringAngle(1, alpha1);
    setSteeringAngle(2, alpha2);
    setSteeringAngle(3, alpha2);
    setSteeringAngle(4, alpha1);
    
}
MotionMode_t checkNewMotionMode()
{
    static uint16_t last_ch6_val = 0;
    
    if (check_rc_on_off == 0x00) 
    {
        if (last_ch6_val == 0) last_ch6_val = rc_cmd_received.channels[6];

        // --- TAY CẦM CƯỚP QUYỀN DÁNG DI CHUYỂN ---
        if (abs(rc_cmd_received.channels[6] - last_ch6_val) > 200) 
        {
            last_ch6_val = rc_cmd_received.channels[6]; 
            
            if (rc_cmd_received.channels[6] < 1200)      system_motion_mode = ACKERMAN_MODE;
            else if (rc_cmd_received.channels[6] < 1800) system_motion_mode = OBLIQUE_MODE;
            else                                         system_motion_mode = SPIN_MODE;
        }
    }

    MotionMode_t new_mode = (MotionMode_t)system_motion_mode;

    static MotionMode_t prev_motion_mode = ACKERMAN_MODE;
    if (new_mode != prev_motion_mode)
    {
        linear_vel_cmd = 0.0f;
        steering_angle_cmd = 0.0f;
        angular_vel_cmd = 0.0f;
        prev_motion_mode = new_mode;
    }

    return new_mode;
}

void runControlLogic()
{
    switch (control_mode)
    {
    case STANDBY_MODE:
        linear_vel_cmd = 0.0f;
        steering_angle_cmd = 0.0f;
        angular_vel_cmd = 0.0f;
        break;

    case REMOTE_CONTROL_MODE:
        // Cập nhật vận tốc mượt mà vì biến rc_cmd_received luôn là mới nhất
        linear_vel_cmd = rc_cmd_received.linear_velocity;
        steering_angle_cmd = rc_cmd_received.steering_angle;
        angular_vel_cmd = rc_cmd_received.angular_velocity;
        break;

    case CAN_CONTROL_MODE:
        // Đọc trực tiếp từ can.c, không qua Queue để tránh xung đột
        linear_vel_cmd = can_cmd_received.linear_velocity;
        steering_angle_cmd = can_cmd_received.steering_angle;
        angular_vel_cmd = can_cmd_received.angular_velocity;
        break;

    default:
        break;
    }
}

// MotionMode_t checkNewMotionMode()
// {
//     MotionMode_t new_mode = rc_cmd_received.motion_mode;
    
//     // switch (motion_mode)
//     // {
//     // case ACKERMAN_MODE:
//     //     if(motion_cmd != ACKERMAN_MODE)
//     //     {
//     //         new_mode = PRE_TRANSITION_MODE;
//     //     }
//     //     break;
//     // case OBLIQUE_MODE:
//     //     if(motion_cmd != OBLIQUE_MODE)
//     //     {
//     //         new_mode = PRE_TRANSITION_MODE;
//     //     }
//     //     break;
//     // case SPIN_MODE:
//     //     if(motion_cmd != ACKERMAN_MODE)
//     //     {
//     //         new_mode = PRE_TRANSITION_MODE;
//     //     }
//     //     break;
//     // case PRE_TRANSITION_MODE:
//     //     // Transition logic to determine next mode
//     //     if( vehicle_state.linear_velocity == 0.0f)
//     //     {
//     //         new_mode = IN_TRANSITION_MODE;
//     //     } 
//     //     break;
//     // case IN_TRANSITION_MODE:
//     //     // Transition logic to determine next mode
//     //     if (vehicle_state.steering_angle == steering_angle_cmd)
//     //     {
//     //         new_mode = motion_cmd;
//     //     }
//     //     break;
//     // default:
//     //     break;
//     // }
//     return new_mode;
// }

void runMotionLogic()
{
    switch (motion_mode)
    {
    case ACKERMAN_MODE:
        // Implement Ackerman steering control logic here
        ackermanMotionControl();
        break;
    case OBLIQUE_MODE:
        // Implement oblique movement control logic here
        obliqueMotionControl();
        break;
    case SPIN_MODE:
        // Implement spinning control logic here
        spinMotionControl();
        break;
    case PRE_TRANSITION_MODE:
        preTransistionMode();
        break;
    case IN_TRANSITION_MODE:
        inTransitionMode();
        break;
    default:
        break;
    }
}

void Control_Init(void)
{
    BLDC_Motor_Init(&htim2);
    stepMotorInit(&htim1);
    controlTaskHandle = osThreadNew(ControlTask, NULL, &controlTask_attributes);
}

void ControlTask(void *argument)
{
  /* Infinite loop */
    for(;;)
    {



        control_mode = checkNewControlMode();
        runControlLogic();
        motion_mode = checkNewMotionMode();
        runMotionLogic();
        osDelay(20);
    }
}


void ControlCallback(TIM_HandleTypeDef *htim)
{
    // This callback can be used for timer interrupts if needed
    // For example, you could use it to update vehicle state or perform periodic checks
    posCallback(htim);
}