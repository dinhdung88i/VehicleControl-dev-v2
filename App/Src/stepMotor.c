#include "stepMotor.h"
#include "main.h"


#define  STEP_MOTOR_TIMER TIM1

#define PULSE_PER_REV 400
#define SCALE_FACTOR (44.0*36/17)  // gear ratio 44:17
#define MAX_STEERING_ANGLE 90   // degrees
#define STEP_FREQ 150 
#define POS_PER_REV 1000
#define MAX_STEERING_POS (PULSE_PER_REV*SCALE_FACTOR*MAX_STEERING_ANGLE/360)
#define PI 3.1416f

TIM_HandleTypeDef *step_motor_timer;

int32_t steering_pos = 0;


typedef struct stepMotorPos
{
    /* data */
    int32_t current_half_pos;
    int32_t target_pos;
    int32_t current_pos;
    int8_t dir;
    int8_t active;
    uint8_t return_origin;
    
} stepMotorPos;


stepMotorPos step_motor1_pos = {0,0,0,1,0,0};
stepMotorPos step_motor2_pos = {0,0,0,1,0,0};
stepMotorPos step_motor3_pos = {0,0,0,1,0,0};
stepMotorPos step_motor4_pos = {0,0,0,1,0,0};



void stepMotorInit(TIM_HandleTypeDef *htim)
{
    HAL_TIM_Base_Start_IT(htim);
    step_motor_timer = htim;
    setRPM(step_motor_timer, 300);
}


void pwm_set_frequency(TIM_HandleTypeDef *htim,uint32_t freq_hz)
{
    uint32_t timer_clk = 168000000;
    uint32_t psc = htim->Instance->PSC;

    uint32_t arr = (timer_clk / (psc + 1)) / freq_hz - 1;

    __HAL_TIM_DISABLE(htim); // tắt timer trước khi cập nhật
    htim->Instance->ARR = arr;
    htim->Instance->EGR = TIM_EGR_UG; // cập nhật ngay & reset CNT
    __HAL_TIM_ENABLE(htim); // bật lại timer
}

void setRPM(TIM_HandleTypeDef *htim, uint32_t rpm)
{
    uint32_t freq_hz = (rpm * PULSE_PER_REV) / 60 * 2;
    pwm_set_frequency(htim, freq_hz);
}


void posCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == STEP_MOTOR_TIMER)
    {
        if (step_motor1_pos.active)
        {
            HAL_GPIO_TogglePin(PUL1_GPIO_Port, PUL1_Pin);
            step_motor1_pos.current_half_pos += step_motor1_pos.dir;
            step_motor1_pos.current_pos = step_motor1_pos.current_half_pos / 2;

            if (step_motor1_pos.current_pos == step_motor1_pos.target_pos)
            {
                step_motor1_pos.active = 0;
                HAL_GPIO_WritePin(PUL1_GPIO_Port, PUL1_Pin, GPIO_PIN_RESET);
            }
            if(step_motor1_pos.return_origin)
            {
                if(HAL_GPIO_ReadPin(LIMIT_SW1_GPIO_Port, LIMIT_SW1_Pin) == GPIO_PIN_RESET)
                {
                    step_motor1_pos.active = 0;
                    step_motor1_pos.return_origin = 0;
                    step_motor1_pos.current_half_pos = 0;
                    step_motor1_pos.current_pos = 0;
                    step_motor1_pos.target_pos = 0;
                    HAL_GPIO_WritePin(PUL1_GPIO_Port, PUL1_Pin, GPIO_PIN_RESET);
                }
            }
        }

        // ===== MOTOR 2 =====
        if (step_motor2_pos.active)
        {
            HAL_GPIO_TogglePin(PUL2_GPIO_Port, PUL2_Pin);
            step_motor2_pos.current_half_pos += step_motor2_pos.dir;
            step_motor2_pos.current_pos = step_motor2_pos.current_half_pos / 2;

            if (step_motor2_pos.current_pos == step_motor2_pos.target_pos)
            {
                step_motor2_pos.active = 0;
                HAL_GPIO_WritePin(PUL2_GPIO_Port, PUL2_Pin, GPIO_PIN_RESET);
            }
            if(step_motor2_pos.return_origin)
            {
                if(HAL_GPIO_ReadPin(LIMIT_SW2_GPIO_Port, LIMIT_SW2_Pin) == GPIO_PIN_RESET)
                {
                    step_motor2_pos.active = 0;
                    step_motor2_pos.return_origin = 0;
                    step_motor2_pos.current_half_pos = 0;
                    step_motor2_pos.current_pos = 0;
                    step_motor2_pos.target_pos = 0;
                    HAL_GPIO_WritePin(PUL2_GPIO_Port, PUL2_Pin, GPIO_PIN_RESET);
                }
            }
        }

        // ===== MOTOR 3 =====
        if (step_motor3_pos.active)
        {
            HAL_GPIO_TogglePin(PUL3_GPIO_Port, PUL3_Pin);
            step_motor3_pos.current_half_pos += step_motor3_pos.dir;
            step_motor3_pos.current_pos = step_motor3_pos.current_half_pos / 2;

            if (step_motor3_pos.current_pos == step_motor3_pos.target_pos)
            {
                step_motor3_pos.active = 0;
                HAL_GPIO_WritePin(PUL3_GPIO_Port, PUL3_Pin, GPIO_PIN_RESET);
            }
            if(step_motor3_pos.return_origin)
            {
                if(HAL_GPIO_ReadPin(LIMIT_SW3_GPIO_Port, LIMIT_SW3_Pin) == GPIO_PIN_RESET)
                {
                    step_motor3_pos.active = 0;
                    step_motor3_pos.return_origin = 0;
                    step_motor3_pos.current_half_pos = 0;
                    step_motor3_pos.current_pos = 0;
                    step_motor1_pos.target_pos = 0;
                    HAL_GPIO_WritePin(PUL3_GPIO_Port, PUL3_Pin, GPIO_PIN_RESET);
                }
            }
        }

        // ===== MOTOR 4 =====
        if (step_motor4_pos.active)
        {
            HAL_GPIO_TogglePin(PUL4_GPIO_Port, PUL4_Pin);
            step_motor4_pos.current_half_pos += step_motor4_pos.dir;
            step_motor4_pos.current_pos = step_motor4_pos.current_half_pos / 2;

            if (step_motor4_pos.current_pos == step_motor4_pos.target_pos)
            {
                step_motor4_pos.active = 0;
                HAL_GPIO_WritePin(PUL4_GPIO_Port, PUL4_Pin, GPIO_PIN_RESET);
            }
            if(step_motor4_pos.return_origin)
            {
                if(HAL_GPIO_ReadPin(LIMIT_SW4_GPIO_Port, LIMIT_SW4_Pin) == GPIO_PIN_RESET)
                {
                    step_motor4_pos.active = 0;
                    step_motor4_pos.return_origin = 0;
                    step_motor4_pos.current_half_pos = 0;
                    step_motor4_pos.current_pos = 0;
                    step_motor4_pos.target_pos = 0;
                    HAL_GPIO_WritePin(PUL4_GPIO_Port, PUL4_Pin, GPIO_PIN_RESET);
                }
            }
        }
    }
}

void setMotorPos1(int32_t pos)
{
    step_motor1_pos.target_pos = pos;
    if(step_motor1_pos.target_pos - step_motor1_pos.current_pos > 0)
    {
        step_motor1_pos.dir = 1;
        step_motor1_pos.active = 1;
        HAL_GPIO_WritePin(DIR1_GPIO_Port, DIR1_Pin, GPIO_PIN_SET);
    }
    else if(step_motor1_pos.target_pos - step_motor1_pos.current_pos < 0)
    {
        step_motor1_pos.dir = -1;
        step_motor1_pos.active = 1;
        HAL_GPIO_WritePin(DIR1_GPIO_Port, DIR1_Pin, GPIO_PIN_RESET);
    }
}

void setMotorPos2(int32_t pos)
{
    step_motor2_pos.target_pos = pos;
    if(step_motor2_pos.target_pos - step_motor2_pos.current_pos > 0)
    {
        step_motor2_pos.dir = 1;
        step_motor2_pos.active = 1;
        HAL_GPIO_WritePin(DIR2_GPIO_Port, DIR2_Pin, GPIO_PIN_SET);
    }
    else if(step_motor2_pos.target_pos - step_motor2_pos.current_pos < 0)
    {
        step_motor2_pos.dir = -1;
        step_motor2_pos.active = 1;
        HAL_GPIO_WritePin(DIR2_GPIO_Port, DIR2_Pin, GPIO_PIN_RESET);
    }
}

void setMotorPos3(int32_t pos)
{
    step_motor3_pos.target_pos = pos;
    if(step_motor3_pos.target_pos - step_motor3_pos.current_pos > 0)
    {
        step_motor3_pos.dir = 1;
        step_motor3_pos.active = 1;
        HAL_GPIO_WritePin(DIR3_GPIO_Port, DIR3_Pin, GPIO_PIN_SET);
    }
    else if(step_motor3_pos.target_pos - step_motor3_pos.current_pos < 0)
    {
        step_motor3_pos.dir = -1;
        step_motor3_pos.active = 1;
        HAL_GPIO_WritePin(DIR3_GPIO_Port, DIR3_Pin, GPIO_PIN_RESET);
    }
}

void setMotorPos4(int32_t pos)
{
    step_motor4_pos.target_pos = pos;
    if(step_motor4_pos.target_pos - step_motor4_pos.current_pos > 0)
    {
        step_motor4_pos.dir = 1;
        step_motor4_pos.active = 1;
        HAL_GPIO_WritePin(DIR4_GPIO_Port, DIR4_Pin, GPIO_PIN_SET);
    }
    else if(step_motor4_pos.target_pos - step_motor4_pos.current_pos < 0)
    {
        step_motor4_pos.dir = -1;
        step_motor4_pos.active = 1;
        HAL_GPIO_WritePin(DIR4_GPIO_Port, DIR4_Pin, GPIO_PIN_RESET);
    }
}


void setSteeringAngle(int8_t index, float angle)
{
    int32_t target_pos = (int32_t)(angle*PULSE_PER_REV*SCALE_FACTOR/PI);
    switch (index)
    {
        case 1:
            setMotorPos1(target_pos);
            break;
        case 2:
            setMotorPos2(target_pos);
            break;
        case 3:
            setMotorPos3(target_pos);
            break;
        case 4:
            setMotorPos4(target_pos);
            break;
        default:
            break;
     }
}

void returnOrigin1(void)
{
    step_motor1_pos.return_origin = 1;
    setMotorPos1(1<<31);
}

void returnOrigin2(void)
{
    step_motor2_pos.return_origin = 1;
    setMotorPos2(1<<31);
}

void returnOrigin3(void)
{
    step_motor3_pos.return_origin = 1;
    setMotorPos3(1<<31);
}

void returnOrigin4(void)
{
    step_motor4_pos.return_origin = 1;
    setMotorPos4(1<<31);
}

