#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>

void servo_Init(void);
void Servo_Pulse(uint16_t us);
void Servo_SetAngle(float deg);

#endif // SERVO_H
