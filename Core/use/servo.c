#include "servo.h"
#include "tim.h"

#define SERVO_MIN_PULSE_MIN 500
#define SERVO_MAX_PULSE_MAX 2500
#define SERVO_PULSE_RANGE   (SERVO_MAX_PULSE_MAX - SERVO_MIN_PULSE_MIN)

void Servo_SetAngle(float deg)
{
    if (deg < 0.0f)   deg = 0.0f;
    if (deg > 180.0f) deg = 180.0f;

    uint32_t cmp = (uint32_t)(SERVO_MIN_PULSE_MIN + deg * ((float)SERVO_PULSE_RANGE / 180.0f) + 0.5f);
    Servo_Pulse((uint16_t)cmp);
}

void servo_Init(void)
{
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    Servo_SetAngle(0.0f);
}

void Servo_Pulse(uint16_t us) // 限制脉宽在 500~2500us
{
    if (us < SERVO_MIN_PULSE_MIN)
    {
        us = SERVO_MIN_PULSE_MIN;
    }
    else if (us > SERVO_MAX_PULSE_MAX)
    {
        us = SERVO_MIN_PULSE_MIN;
    }
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, (uint32_t)us);
}
