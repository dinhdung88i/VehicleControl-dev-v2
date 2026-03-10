#ifndef BLDCMOTOR_H__
#define BLDCMOTOR_H__
#include "stm32f4xx_hal.h"

void BLDC_Motor_Init(TIM_HandleTypeDef *htim);
void setBLDCMotorDutyCycle(uint32_t channel, int8_t dutyCycle);

#endif /* BLDCMOTOR_H_ */