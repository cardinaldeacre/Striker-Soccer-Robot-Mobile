#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>

class Motor
{
private:
    int pinIN1;
    int pinIN2;
    int pinPWM;
    int pwmChannel;

public:
    // Constructor: Menyiapkan pin saat motor dibuat
    Motor(int in1, int in2, int pwm, int channel);

    // Fungsi setup (wajib dipanggil di setup() arduino)
    void begin();

    // Fungsi untuk menggerakkan motor (-255 sampai 255)
    void drive(int speed);
};

#endif