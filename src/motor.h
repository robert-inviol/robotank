#pragma once

#include <Arduino.h>

// DoIt ESP-12E Motor Shield pin mapping (L293DD direct GPIO)
#define MOTOR_A_PWM  D1  // GPIO5 - Motor A speed
#define MOTOR_A_DIR  D3  // GPIO0 - Motor A direction
#define MOTOR_B_PWM  D2  // GPIO4 - Motor B speed
#define MOTOR_B_DIR  D4  // GPIO2 - Motor B direction

void motorInit();
void motorSetA(bool forward, int speed);
void motorSetB(bool forward, int speed);
void motorForward(int speed);
void motorBackward(int speed);
void motorLeft(int speed);
void motorRight(int speed);
void motorStop();
