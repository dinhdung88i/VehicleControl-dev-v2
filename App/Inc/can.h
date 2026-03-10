#ifndef CAN_H
#define CAN_H 

#include "main.h"         // Để nhận diện CAN_HandleTypeDef
#include "control.h"
#include "cmsis_os.h"
#include "app_typedef.h"
#include "global.h"
#include "bldcMotor.h"
#include "stepMotor.h"
#include "math.h"
#include "config.h"


// KHAI BÁO MACRO ID CAN
#define CAN_ID_SYSTEM_STATUS        0x000
#define CAN_ID_CMD_FROM_PC          0x111
#define CAN_ID_MOTION_MODE_CMD      0x141
#define CAN_ID_MOTION_FEEDBACK      0x221
#define CAN_ID_MOTION_MODE_FEEDBACK 0x291
#define CAN_ID_CONTROL_MODE_CMD     0x421

// KHAI BÁO BIẾN TOÀN CỤC (Dùng chung cho cả CAN và Tay cầm)
extern osMessageQueueId_t canCmdQueueHandle;
extern CAN_Cmd_t can_cmd_received;

extern volatile uint8_t system_control_mode; 
extern volatile uint8_t system_motion_mode;
// Khởi tạo và Task
void CAN_Init(void);
void cantask(void *argument);

// Các hàm gửi và phản hồi qua CAN
void CAN_Send_Data(uint32_t ID, uint8_t *data, uint8_t length);
void CAN_Send_SystemStatus(uint8_t system_status, uint8_t current_control_mode, float current_battery_voltage);
void CAN_Send_MotionFeedback(float actual_linear_velocity_m_s, float actual_steering_angle_deg);
void CAN_Send_MotionModeFeedback(uint8_t current_motion_mode, uint8_t is_transitioning);

// Hàm ngắt
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);

#endif /* CAN_H */