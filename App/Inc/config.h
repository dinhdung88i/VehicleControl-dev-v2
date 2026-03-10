#ifndef CONFIG_H
#define CONFIG_H

#define CONTROL_MODE_CHANNEL 5
#define MOTION_MODE_CHANNEL 6
#define SPEED_CHANNEL 1
#define STEERING_CHANNEL 0
#define CENTER_VALUE 1500
#define HIGH_VALUE 2000
#define LOW_VALUE 1000
#define DEAD_ZONE 20
#define MAX_RANGE ((HIGH_VALUE - LOW_VALUE)/2)

#define MAX_SPEED 1.0f // Maximum speed in m/s
#define MAX_ANGULAR_VELOCITY 1.0f // Maximum angular velocity in rad/s

#define MAX_STEERING_ANGLE_OBLIBQUE (90.0f * 3.1416f / 180.0f) // Maximum steering angle in radians
#define MAX_STEERING_ANGLE_ACKERMAN (40.0f * 3.1416f / 180.0f) // Maximum steering angle in radians

#define L 1.5f // Distance between front and rear axles in meters
#define D 1.0f // Distance between left and right wheels in meters




#endif