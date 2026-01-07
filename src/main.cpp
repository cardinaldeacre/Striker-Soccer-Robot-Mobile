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

// variabel global
unsigned long lastSeenTime = 0; // waktu terakhir bola terlihat
String inputString = "";        // string input dari serial
bool stringComplete = false;    // apakah string sudah lengkap
int ballX = -1;                 // posisi X bola

void setup()
{
  Serial.begin(115200);

  motorkanan.begin();
  motorkiri.begin();

  // test drive
  motorkanan.drive(100);
  motorkiri.drive(100);
  delay(500);
  motorkanan.drive(0);
  motorkiri.drive(0);

  Serial.println("Engine On!");
}

void chaseBall(int x)
{
  int error = x - TARGET_X;

  if (abs(error) <= TOLERANCE)
  {
    // maju lurus
    motorkanan.drive(BASE_SPEED);
    motorkiri.drive(BASE_SPEED);
  }
  else if (error > 0)
  {
    // belok kanan
    int speedAdjustment = map(error, TOLERANCE, 160, 0, TURN_SPEED);
    int leftSpeed = constrain(BASE_SPEED + speedAdjustment, 0, MAX_SPEED);
    motorkanan.drive(BASE_SPEED);
    motorkiri.drive(leftSpeed);
  }
  else
  {
    // belok kiri
    int speedAdjustment = map(-error, TOLERANCE, 160, 0, TURN_SPEED);
    int rightSpeed = constrain(BASE_SPEED + speedAdjustment, 0, MAX_SPEED);
    motorkanan.drive(rightSpeed);
    motorkiri.drive(BASE_SPEED);
  }
}

void searchBall()
{
  // putar di tempat
  motorkanan.drive(TURN_SPEED);
  motorkiri.drive(-TURN_SPEED);
}

void loop()
{
  // baca data serial
  while (Serial.available())
  {
    char inChar = (char)Serial.read();
    if (inChar == '\n')
    {
      stringComplete = true;
    }
    else
    {
      inputString += inChar;
    }
  }

  // proses data jika stringe lengkap
  if (stringComplete)
  {
    if (inputString.startsWith("X:"))
    {
      String valStr = inputString.substring(2); // ambil angak seetlah X
      ballX = valStr.toInt();
      lastSeenTime = millis(); // reset timer
    }

    // reset string
    inputString = "";
    stringComplete = false;
  }

  // cek timeout
  if (millis() - lastSeenTime > TIMOUT_MS)
  {
    searchBall();
  }
  else
  {
    if (ballX >= 0)
    {
      chaseBall(ballX);
    }
  }
}