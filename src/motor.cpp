#include "motor.h"

void motorInit() {
    pinMode(MOTOR_A_PWM, OUTPUT);
    pinMode(MOTOR_A_DIR, OUTPUT);
    pinMode(MOTOR_B_PWM, OUTPUT);
    pinMode(MOTOR_B_DIR, OUTPUT);
    motorStop();
}

void motorSetA(bool forward, int speed) {
    digitalWrite(MOTOR_A_DIR, forward ? LOW : HIGH);
    analogWrite(MOTOR_A_PWM, speed);
}

void motorSetB(bool forward, int speed) {
    digitalWrite(MOTOR_B_DIR, forward ? HIGH : LOW);
    analogWrite(MOTOR_B_PWM, speed);
}

void motorForward(int speed) {
    motorSetA(true, speed);
    motorSetB(true, speed);
}

void motorBackward(int speed) {
    motorSetA(false, speed);
    motorSetB(false, speed);
}

void motorLeft(int speed) {
    motorSetA(true, speed);
    motorSetB(false, speed);
}

void motorRight(int speed) {
    motorSetA(false, speed);
    motorSetB(true, speed);
}

void motorStop() {
    analogWrite(MOTOR_A_PWM, 0);
    analogWrite(MOTOR_B_PWM, 0);
}
