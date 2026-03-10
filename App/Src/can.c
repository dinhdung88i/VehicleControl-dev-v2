/*
 * user_can.c
 *
 * Created on: Jan 3, 2026
 * Author: dungtiensinh
 */

#include "control.h"
#include "app_typedef.h"
#include "global.h"
#include "bldcMotor.h"
#include "stepMotor.h"
#include "math.h"
#include "config.h"
#include "can.h" 
#include "cmsis_os.h"
#include "remote_control.h"


// KHAI BÁO BIẾN TOÀN CỤC & EXTERN
extern CAN_HandleTypeDef hcan1;
extern VehicleState_t vehicle_state; 
extern ControlMode_t control_mode;
extern RC_Cmd_t rc_cmd;
extern uint8_t check_rc_on_off;
extern CAN_Cmd_t can_cmd_received; 

osThreadId_t canTaskHandle;
osMessageQueueId_t canCmdQueueHandle;

// Biến lưu trạng thái hệ thống dùng chung giữa các Task và Ngắt
volatile uint8_t system_control_mode = STANDBY_MODE; 
volatile uint8_t system_motion_mode  = ACKERMAN_MODE; 

float battery_voltage = 24.0f; // Cập nhật từ cảm biến ADC (nếu có)

// Hàm bọc gửi dữ liệu CAN (Thread-safe)
void CAN_Send_Data(uint32_t ID, uint8_t *data, uint8_t length)
{
    CAN_TxHeaderTypeDef txHeader;
    uint32_t TxMailbox;

    txHeader.StdId = ID;
    txHeader.ExtId = 0x00;
    txHeader.RTR = CAN_RTR_DATA;
    txHeader.IDE = CAN_ID_STD;
    txHeader.DLC = length;
    txHeader.TransmitGlobalTime = DISABLE;

    if (HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) > 0)
    {
        HAL_CAN_AddTxMessage(&hcan1, &txHeader, data, &TxMailbox);
    }
}

// Gửi trạng thái hệ thống (ID: 0x000)
void CAN_Send_SystemStatus(uint8_t system_status, uint8_t current_control_mode, float current_battery_voltage)
{
    uint8_t data[8] = {0};
    uint16_t voltage = (uint16_t)(current_battery_voltage * 10.0f);

    data[0] = system_status;
    data[1] = current_control_mode;
    data[2] = (voltage >> 8) & 0xFF;
    data[3] = voltage & 0xFF;
    CAN_Send_Data(CAN_ID_SYSTEM_STATUS, data, 8);
}

// Gửi phản hồi vận tốc và góc lái (ID: 0x221)
void CAN_Send_MotionFeedback(float actual_linear_velocity_m_s, float actual_steering_angle_deg)
{
    uint8_t data[8] = {0};
    int16_t linear_mm_s = (int16_t)(actual_linear_velocity_m_s * 1000.0f);
    int16_t steer_001_deg = (int16_t)(actual_steering_angle_deg * 100.0f);

    data[0] = (uint8_t)((linear_mm_s >> 8) & 0xFF); 
    data[1] = (uint8_t)(linear_mm_s & 0xFF);        
    // data[2] đến data[5] mặc định là 0x00
    data[6] = (uint8_t)((steer_001_deg >> 8) & 0xFF); 
    data[7] = (uint8_t)(steer_001_deg & 0xFF);        

    CAN_Send_Data(CAN_ID_MOTION_FEEDBACK, data, 8);
}

// Gửi phản hồi chế độ chuyển động (ID: 0x291)
void CAN_Send_MotionModeFeedback(uint8_t current_motion_mode, uint8_t is_transitioning)
{
    uint8_t data[2] = {0};

    switch (current_motion_mode)
    {
        case ACKERMAN_MODE: data[0] = 0x00; break;
        case OBLIQUE_MODE:  data[0] = 0x01; break;
        case SPIN_MODE:     data[0] = 0x02; break;
        default:            data[0] = 0x00; break;
    }

    data[1] = (is_transitioning > 0) ? 0x01 : 0x00;

    CAN_Send_Data(CAN_ID_MOTION_MODE_FEEDBACK, data, 2);
}

// TASK XỬ LÝ CAN (FreeRTOS)
void cantask(void *argument)
{
    CAN_Cmd_t local_cmd;
    uint8_t mode = 0x00;

    for(;;)
    {
        if(osMessageQueueGet(canCmdQueueHandle, &local_cmd, NULL, 0) == osOK)
        {
            can_cmd_received = local_cmd; 
        }
        
        // 2. Chuyển đổi control_mode sang chuẩn CAN protocol
        switch(rc_cmd.control_mode)
        {
            case STANDBY_MODE:        mode = 0x00; break;
            case CAN_CONTROL_MODE:    mode = 0x01; break;
            case REMOTE_CONTROL_MODE: mode = 0x03; break;
            default:                  mode = 0x00; break;
        }
        
        // 3. Gửi phản hồi vận tốc nếu đang điều khiển xe
        if (rc_cmd.control_mode == CAN_CONTROL_MODE || rc_cmd.control_mode == REMOTE_CONTROL_MODE)
        {
            CAN_Send_MotionFeedback(rc_cmd.linear_velocity, rc_cmd.steering_angle);
        }

        // 4. Gửi phản hồi Chế độ chuyển động 
        uint8_t is_transitioning = 0x00; 
        /* Bỏ comment đoạn này khi áp dụng State Machine
        if (new_mode == PRE_TRANSITION_MODE || new_mode == IN_TRANSITION_MODE) {
            is_transitioning = 0x01;
        }
        */
        CAN_Send_MotionModeFeedback(rc_cmd.motion_mode, is_transitioning);

        // 5. Gửi trạng thái hệ thống
        CAN_Send_SystemStatus(check_rc_on_off, mode, battery_voltage);

        osDelay(20); // Chu kỳ Task = 20ms
    }
}

// Khởi tạo luồng CAN
void CAN_Init()
{
    canCmdQueueHandle = osMessageQueueNew(8, sizeof(CAN_Cmd_t), NULL);

    const osThreadAttr_t canTask_attributes = {
        .name = "canTask",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal,
    };

    canTaskHandle = osThreadNew(cantask, NULL, &canTask_attributes);
}

// NGẮT NHẬN CAN (CALLBACK)
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if(hcan->Instance != CAN1) return;

    CAN_RxHeaderTypeDef rxHeader;
    uint8_t rxData[8];

    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rxHeader, rxData) == HAL_OK)
    {
        // Lệnh điều khiển vận tốc
        if(rxHeader.StdId == CAN_ID_CMD_FROM_PC) 
        {
            CAN_Cmd_t received_cmd;
            
            int16_t linear_mm_s   = (int16_t)(rxData[0] | (rxData[1] << 8));
            int16_t spin_mm_s     = (int16_t)(rxData[4] | (rxData[5] << 8));
            int16_t steer_001_deg = (int16_t)(rxData[6] | (rxData[7] << 8));

            received_cmd.linear_velocity  = (float)linear_mm_s / 1000.0f; 
            received_cmd.angular_velocity = (float)spin_mm_s / 1000.0f;   
            received_cmd.steering_angle   = (float)steer_001_deg / 100.0f;

            // Gán chế độ di chuyển từ biến đã set ở lệnh 0x141
            received_cmd.motion_mode = system_motion_mode; 

            if(canCmdQueueHandle != NULL)
            {
                osMessageQueuePut(canCmdQueueHandle, &received_cmd, 0, 0);
            }
        }
        // Lệnh đổi Chế độ điều khiển (Control Mode)
        else if(rxHeader.StdId == CAN_ID_CONTROL_MODE_CMD && rxHeader.DLC >= 1)
        {
            switch (rxData[0])
            {
                case 0x00: system_control_mode = STANDBY_MODE; break;
                case 0x01: system_control_mode = CAN_CONTROL_MODE; break;
                case 0x03: system_control_mode = REMOTE_CONTROL_MODE; break;
                default: break; 
            }
        }
        // Lệnh đổi Chế độ di chuyển (Motion Mode)
        else if(rxHeader.StdId == CAN_ID_MOTION_MODE_CMD && rxHeader.DLC >= 1)
        {
            switch (rxData[0])
            {
                case 0x00: system_motion_mode = ACKERMAN_MODE; break; 
                case 0x01: system_motion_mode = OBLIQUE_MODE; break;  
                case 0x02: system_motion_mode = SPIN_MODE; break;     
                default: break; 
            }
        }
    }
}