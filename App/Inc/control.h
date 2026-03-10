#ifndef CONTROL_H
#define CONTROL_H
#include "stm32f4xx_hal.h"

void ControlTask(void *argument);
void Control_Init(void);
void ControlCallback(TIM_HandleTypeDef *htim);

#endif