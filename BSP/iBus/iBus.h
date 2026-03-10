#ifndef __IBUS_H
#define __IBUS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdio.h>
#include "cmsis_os.h"

#define NUM_SENSORS 14

#define USE_HAL_USE_HAL_UART_REGISTER_CALLBACKS 1U

#define IBUS_HEADER_1 		0x20
#define IBUS_HEADER_2 		0x40
#define IBUS_BUFFER_SIZE 	0x20

typedef enum {
    STATE_WAIT_HEADER_1, // Chờ byte 0x20
    STATE_WAIT_HEADER_2, // Chờ byte 0x40
    STATE_RECEIVING,     // Đang nhận dữ liệu kênh
    STATE_CHECKSUM_1,    // Chờ byte Checksum thấp
    STATE_CHECKSUM_2     // Chờ byte Checksum cao
} IBus_State_t;


typedef struct IbusDataStruct {
	uint8_t  header1;
	uint8_t  header2;
	uint16_t channels[14];
	uint16_t checksum;
} IBus_Data_t;

typedef struct IbusFSMStruct{
	IBus_State_t state;
	IBus_Data_t data;
	uint8_t buffer[32];
	uint8_t byte_idx;
	uint16_t check_sum;
} IBus_FSM_t;

int8_t iBus_FSM_Parse(IBus_FSM_t * ibus, uint8_t byte);

extern uint8_t tx_online;

#ifdef __cplusplus
}
#endif
#endif /* __IBUS_H */