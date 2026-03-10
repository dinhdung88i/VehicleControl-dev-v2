#ifndef __STEPMOTOR_H__
#define __STEPMOTOR_H__
#include "stm32f4xx_hal.h"

void stepMotorInit(TIM_HandleTypeDef *htim);
void setRPM(TIM_HandleTypeDef *htim, uint32_t rpm);
void posCallback(TIM_HandleTypeDef *htim);
void setSteeringAngle(int8_t index, float angle);
void returnOrigin1(void);
void returnOrigin2(void);
void returnOrigin3(void);
void returnOrigin4(void);




#endif /* __STEPMOTOR_H__ */
