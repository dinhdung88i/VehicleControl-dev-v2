#ifndef REMOTE_CONTROL_H
#define REMOTE_CONTROL_H
#include "iBus.h"
#include "app_typedef.h"



void RemoteControlTask(void *argument);
void RemoteControl_Init(UART_HandleTypeDef *huart);
void RemoteControlCallback(UART_HandleTypeDef *huart);



#endif