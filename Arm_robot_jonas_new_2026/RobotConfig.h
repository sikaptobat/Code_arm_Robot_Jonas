#pragma once
#define MAX_PRESET 10
#include <Arduino.h>


// ======================================================
// Robot Configuration
// ======================================================

constexpr uint8_t JOINT_COUNT = 6;

// ======================================================
// Motor
// 

constexpr float MOTOR_PULSE_REV = 400.0f;
//======================================================
// ======================================================
// Pin Configuration
// ======================================================

constexpr uint8_t STEP_PIN[JOINT_COUNT] =
{
    32,     // J1 stepper 8
    26,      // J2 stepper 7
    19,      // J3 syepper 6
    16,    // J4 stepper 5
    18,      // J5 stepper 4
    13       // J6 stepper 2
};

constexpr uint8_t DIR_PIN[JOINT_COUNT] =
{
    25,     // J1
    27,
    23,
    17,
    15,
    4    
    
    
};

constexpr uint8_t TCA_CHANNEL[JOINT_COUNT] =
{
    0,
    1,
    2,
    3,
    4,
    5
};

// ======================================================
// Gear Ratio
// ======================================================

constexpr float GEAR_RATIO[JOINT_COUNT] =
{
    50.0f,     // J1
    100.0f,     // J2
    40.0f,     // J3
    30.0f,     // J4
    15.0f,     // J5
    10.0f      // J6
};

// ======================================================
// Joint Limit (Degree)
// ======================================================

constexpr float JOINT_MIN[JOINT_COUNT] =
{
      0.0f,
    -120.0f,
    -90.0f,
   -180.0f,
   -180.0f,
   -180.0f
};

constexpr float JOINT_MAX[JOINT_COUNT] =
{
    230.0f,
    130.0f,
     90.0f,
    180.0f,
    180.0f,
    180.0f
};

// ======================================================
// Default Motion
// ======================================================

constexpr float DEFAULT_SPEED = 8000.0f;
constexpr float DEFAULT_ACCEL = 2000.0f;
constexpr float DEFAULT_TOLERANCE = 0.5f;

// ======================================================
// Per Joint Motion
// ======================================================

constexpr float JOINT_SPEED[JOINT_COUNT] =
{
    3000,
    3000,
    3000,
    3000,
    3000,
    3000
};

constexpr float JOINT_ACCEL[JOINT_COUNT] =
{
    10000,
    10000,
    10000,
    10000,
    10000,
    10000
};

// ======================================================
// Closed Loop
// ======================================================

constexpr long DEFAULT_MIN_STEP = 10;
constexpr long DEFAULT_MAX_STEP = 500;  