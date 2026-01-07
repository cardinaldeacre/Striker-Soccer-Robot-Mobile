#include <Arduino.h>
#include "MotorController.h"
// motor kiri
#define L_IN1 26
#define L_IN2 27
#define L_PWM 14
#define L_CHANNEL 0
// motor kanna
#define R_IN1 25
#define R_IN2 33
#define R_PWM 32
#define R_CHANNEL 1

// turning
const int TARGET_X = 160;   // titik tengahh
const int TOLERANCE = 40;   // toleransi erro
const int BASE_SPEED = 150; // kecepatan dasar motor
const int MAX_SPEED = 200;  // kecepatan maksimum motor
const int TURN_SPEED = 120; // kecepatan tambahan saat berbelok
const int TIMOUT_MS = 2000; // waktu timeout untuk pencarian bola

// motor objects
Motor motorkiri(L_IN1, L_IN2, L_PWM, L_CHANNEL);
Motor motorkanan(R_IN1, R_IN2, R_PWM, R_CHANNEL);
