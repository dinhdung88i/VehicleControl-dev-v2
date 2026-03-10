#include "remote_control.h"
#include "iBus.h"
#include "cmsis_os.h"
#include "main.h"
#include "config.h"
#include "global.h"
#include "stdlib.h"
#include "string.h"



osThreadId_t remoteControlTaskHandle;
IBus_FSM_t ibus_state;
uint8_t byte;

osSemaphoreId_t remoteControlSemaphoreHandle;
osSemaphoreAttr_t remoteControlSemaphore_attributes = {
  .name = "remoteControlSemaphore"
};

RC_Cmd_t rc_cmd;

osMessageQueueId_t remoteCmdQueueHandle;
const osMessageQueueAttr_t remoteCmdQueue_attributes = {
  .name = "remoteCmdQueue"
};

void RemoteControl_Init(UART_HandleTypeDef *huart)
{
    ibus_state.state = STATE_WAIT_HEADER_1;
    HAL_UART_Receive_DMA(huart, &byte, 1);
    const osThreadAttr_t remoteControlTask_attributes = {
        .name = "remoteControlTask",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal,
    };
    remoteControlTaskHandle = osThreadNew(RemoteControlTask, NULL, &remoteControlTask_attributes);
    remoteControlSemaphoreHandle = osSemaphoreNew(1, 0, &remoteControlSemaphore_attributes);
    remoteCmdQueueHandle = osMessageQueueNew(1, sizeof(RC_Cmd_t), &remoteCmdQueue_attributes);
}

void RemoteControlTask(void *argument)
{
    /* Infinite loop */
    for(;;)
    {
        if(osSemaphoreAcquire(remoteControlSemaphoreHandle, osWaitForever) == osOK)
        {
            memcpy(rc_cmd.channels, ibus_state.data.channels, sizeof(ibus_state.data.channels));
            switch(rc_cmd.channels[5])
            {
                case 1000:
                    rc_cmd.control_mode = STANDBY_MODE;
                    break;
                case 1500:
                    rc_cmd.control_mode = REMOTE_CONTROL_MODE;
                    break;
                case 2000:
                    rc_cmd.control_mode = CAN_CONTROL_MODE;
                    break;
                default:
                    rc_cmd.control_mode = STANDBY_MODE;
                    break;
            }
            switch (rc_cmd.channels[6])
            {
                case 1000:
                    rc_cmd.motion_mode = ACKERMAN_MODE;
                    if(abs(rc_cmd.channels[SPEED_CHANNEL] - CENTER_VALUE) < DEAD_ZONE)
                    {
                        rc_cmd.linear_velocity = 0.0f;
                    } 
                    else
                    {
                        if(rc_cmd.channels[SPEED_CHANNEL] - CENTER_VALUE > 0)
                        {
                            rc_cmd.linear_velocity = (float)(rc_cmd.channels[SPEED_CHANNEL] - CENTER_VALUE - DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_SPEED;
                        }
                        else
                        {
                            rc_cmd.linear_velocity = (float)(rc_cmd.channels[SPEED_CHANNEL] - CENTER_VALUE + DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_SPEED;
                        }
                    }
                    if(abs(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE) < DEAD_ZONE)
                    {
                        rc_cmd.steering_angle = 0.0f;
                    }
                    else
                    {
                        if(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE > 0)
                        {
                            rc_cmd.steering_angle = -(float)(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE - DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_STEERING_ANGLE_ACKERMAN;
                        }
                        else
                        {
                            rc_cmd.steering_angle = -(float)(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE + DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_STEERING_ANGLE_ACKERMAN;
                        }
                    }
                    rc_cmd.angular_velocity = 0.0f;
                    break;
                case 1500:
                    rc_cmd.motion_mode = OBLIQUE_MODE;
                    if(abs(rc_cmd.channels[SPEED_CHANNEL] - CENTER_VALUE) < DEAD_ZONE)
                    {
                        rc_cmd.linear_velocity = 0.0f;
                    } 
                    else
                    {
                        if(rc_cmd.channels[SPEED_CHANNEL] - CENTER_VALUE > 0)
                        {
                            rc_cmd.linear_velocity = (float)(rc_cmd.channels[SPEED_CHANNEL] - CENTER_VALUE - DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_SPEED;
                        }
                        else
                        {
                            rc_cmd.linear_velocity = (float)(rc_cmd.channels[SPEED_CHANNEL] - CENTER_VALUE + DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_SPEED;
                        }
                    }
                    if(abs(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE) < DEAD_ZONE)
                    {
                        rc_cmd.steering_angle = 0.0f;
                    }
                    else
                    {
                        if(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE > 0)
                        {
                            rc_cmd.steering_angle = -(float)(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE - DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_STEERING_ANGLE_ACKERMAN;
                        }
                        else
                        {
                            rc_cmd.steering_angle = -(float)(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE + DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_STEERING_ANGLE_ACKERMAN;
                        }
                    }
                    rc_cmd.angular_velocity = 0.0f;
                    break;
                case 2000:
                    rc_cmd.motion_mode = SPIN_MODE;
                    if(abs(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE) < DEAD_ZONE)
                    {
                        rc_cmd.angular_velocity = 0.0f;
                    }
                    else
                    {
                        if(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE > 0)
                        {
                            rc_cmd.angular_velocity = -(float)(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE - DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_ANGULAR_VELOCITY;
                        }
                        else
                        {
                            rc_cmd.angular_velocity = -(float)(rc_cmd.channels[STEERING_CHANNEL] - CENTER_VALUE + DEAD_ZONE) / (MAX_RANGE - DEAD_ZONE) * MAX_ANGULAR_VELOCITY;
                        }
                    }
                    rc_cmd.linear_velocity = 0.0f;
                    rc_cmd.steering_angle = 0.0f;
                    break;
                default:
                    rc_cmd.motion_mode = ACKERMAN_MODE;
                    break;
            }

            osMessageQueuePut(remoteCmdQueueHandle, &rc_cmd, 0, 100);
            // mPrintf("Control Mode: %d | Motion Mode: %d | Linear Velocity: %.2f | Steering Angle: %.2f | Angular Velocity: %.2f\r\n", rc_cmd.control_mode, rc_cmd.motion_mode, rc_cmd.linear_velocity, rc_cmd.steering_angle, rc_cmd.angular_velocity);
            // mPrintf("Steering Angle: %.2f \r\n", rc_cmd.steering_angle);
            // mPrintf("CH1: %d | CH2: %d | CH3: %d | CH4: %d | CH5: %d | CH6: %d | CH7: %d | CH8: %d | CH9: %d \r\n", ibus_state.data.channels[0], ibus_state.data.channels[1], ibus_state.data.channels[2], ibus_state.data.channels[3], ibus_state.data.channels[4], ibus_state.data.channels[5], ibus_state.data.channels[6], ibus_state.data.channels[7], ibus_state.data.channels[8]);
        }
        // osDelay(50);
    }
}

void RemoteControlCallback(UART_HandleTypeDef *huart)
{
    if(iBus_FSM_Parse(&ibus_state, byte))
    {
        osSemaphoreRelease(remoteControlSemaphoreHandle);
    }
    HAL_UART_Receive_DMA(huart, &byte, 1);
}