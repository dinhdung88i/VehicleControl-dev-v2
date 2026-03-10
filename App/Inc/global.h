#ifndef GLOBAL_H
#define GLOBAL_H
#include "cmsis_os.h"
#include "stm32f4xx_hal.h"


extern osMessageQueueId_t remoteCmdQueueHandle;
extern osMessageQueueId_t canCmdQueueHandle;
extern CAN_Cmd_t can_cmd_received;

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim6;


#endif