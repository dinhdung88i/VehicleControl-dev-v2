#ifndef __APP_TYPEDEF_H__
#define __APP_TYPEDEF_H__

#include<stdint.h>

typedef enum{
    STANDBY_MODE,
    REMOTE_CONTROL_MODE,
    CAN_CONTROL_MODE
} ControlMode_t;

typedef enum {
    ACKERMAN_MODE,
    OBLIQUE_MODE,
    SPIN_MODE,
    PRE_TRANSITION_MODE,
    IN_TRANSITION_MODE,
    CALIBRATION_MODE
} MotionMode_t;

typedef struct RemoteControlStruct
{
    ControlMode_t control_mode;
    MotionMode_t motion_mode;
    uint16_t channels[14];
    float linear_velocity; // in m/s
    float steering_angle; // in radians
    float angular_velocity; // in rad/s
} RC_Cmd_t;

typedef struct CANControlStruct
{
    ControlMode_t control_mode;
    MotionMode_t motion_mode;
    float linear_velocity; // in m/s
    float steering_angle; // in radians
    float angular_velocity; // in rad/s
} CAN_Cmd_t;

typedef struct VehicleStateStruct
{
    float linear_velocity; // in m/s
    float steering_angle; // in radians
    float angular_velocity; // in rad/s
} VehicleState_t;



#endif