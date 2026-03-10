#include "bldcMotor.h"
#include <stdlib.h>
#include "main.h"

TIM_HandleTypeDef *bldc_motor_timer;
int32_t throttle_pos = 0;

void BLDC_Motor_Init(TIM_HandleTypeDef *htim)
{
    // Initialization code for BLDC motor (if any)
    bldc_motor_timer = htim;
    HAL_TIM_PWM_Start(bldc_motor_timer, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(bldc_motor_timer, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(bldc_motor_timer, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(bldc_motor_timer, TIM_CHANNEL_4);
    
}

void setBLDCMotorDutyCycle(uint32_t channel, int8_t dutyCycle) 
{
    if(dutyCycle < -100) {
        dutyCycle = -100;
    } else if(dutyCycle > 100)
    {
        dutyCycle = 100;
    }
    uint32_t arr = bldc_motor_timer->Instance->ARR;
    uint32_t ccrValue = (arr + 1) * (uint32_t)(abs(dutyCycle)) / 100;
    __HAL_TIM_SET_COMPARE(bldc_motor_timer, channel, ccrValue);
    if(dutyCycle >= 0) 
    {
        // Set direction pin high for forward direction
        switch(channel) 
        {
            case TIM_CHANNEL_1:
                HAL_GPIO_WritePin(MOTOR_DIR1_GPIO_Port, MOTOR_DIR1_Pin, GPIO_PIN_SET);
                break;
            case TIM_CHANNEL_2:
                HAL_GPIO_WritePin(MOTOR_DIR2_GPIO_Port, MOTOR_DIR2_Pin, GPIO_PIN_SET);
                break;
            case TIM_CHANNEL_3:
                HAL_GPIO_WritePin(MOTOR_DIR3_GPIO_Port, MOTOR_DIR3_Pin, GPIO_PIN_SET);
                break;
            case TIM_CHANNEL_4:
                HAL_GPIO_WritePin(MOTOR_DIR4_GPIO_Port, MOTOR_DIR4_Pin, GPIO_PIN_SET);
                break;
            default:
                break;
        }
    } 
    else 
    {
        // Set direction pin low for reverse direction
        switch(channel) 
        {
            case TIM_CHANNEL_1:
                HAL_GPIO_WritePin(MOTOR_DIR1_GPIO_Port, MOTOR_DIR1_Pin, GPIO_PIN_RESET);
                break;
            case TIM_CHANNEL_2:
                HAL_GPIO_WritePin(MOTOR_DIR2_GPIO_Port, MOTOR_DIR2_Pin, GPIO_PIN_RESET);
                break;
            case TIM_CHANNEL_3:
                HAL_GPIO_WritePin(MOTOR_DIR3_GPIO_Port, MOTOR_DIR3_Pin, GPIO_PIN_RESET);
                break;
            case TIM_CHANNEL_4:
                HAL_GPIO_WritePin(MOTOR_DIR4_GPIO_Port, MOTOR_DIR4_Pin, GPIO_PIN_RESET);
                break;
            default:
                break;
        }
    }
}
