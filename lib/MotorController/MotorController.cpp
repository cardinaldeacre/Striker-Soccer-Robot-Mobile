#include "MotorController.h"

Motor::Motor(int in1, int in2, int pwm, int channel)
{
    pinIN1 = in1;
    pinIN2 = in2;
    pinPWM = pwm;
    pwmChannel = channel;
}

void Motor::begin()
{
    pinMode(pinIN1, OUTPUT);
    pinMode(pinIN2, OUTPUT);
    pinMode(pinPWM, OUTPUT);

    // Setup PWM untuk ESP32 (Menggunakan LEDC)
    ledcSetup(pwmChannel, 5000, 8); // Freq 5000Hz, Resolusi 8-bit
    ledcAttachPin(pinPWM, pwmChannel);
}

void Motor::drive(int speed)
{
    // Batasi kecepatan antara -255 dan 255
    if (speed > 255)
        speed = 255;
    if (speed < -255)
        speed = -255;

    if (speed > 0)
    {
        // Maju
        digitalWrite(pinIN1, HIGH);
        digitalWrite(pinIN2, LOW);
        ledcWrite(pwmChannel, speed);
    }
    else if (speed < 0)
    {
        // Mundur
        digitalWrite(pinIN1, LOW);
        digitalWrite(pinIN2, HIGH);
        ledcWrite(pwmChannel, -speed); // PWM harus positif
    }
    else
    {
        // Stop
        digitalWrite(pinIN1, LOW);
        digitalWrite(pinIN2, LOW);
        ledcWrite(pwmChannel, 0);
    }
}