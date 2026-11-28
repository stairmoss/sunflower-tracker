#include <Servo.h>
#include "config.h"

Servo trackerServo;
int currentAngle = SERVO_START_POS;

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);

  pinMode(LDR_LEFT_PIN, INPUT);
  pinMode(LDR_RIGHT_PIN, INPUT);

  trackerServo.attach(SERVO_PIN);
  trackerServo.write(currentAngle);
  delay(500);

  Serial.println(F("Smart Solar Tracker initialized"));
  Serial.println(F("LDR 1 (Left): D3 | LDR 2 (Right): D4 | Servo: D5"));
}

void loop() {
  bool leftLit  = (digitalRead(LDR_LEFT_PIN) == LDR_LIGHT_DETECTED);
  bool rightLit = (digitalRead(LDR_RIGHT_PIN) == LDR_LIGHT_DETECTED);

  int delta = 0;
  if (leftLit && !rightLit) {
    delta = -STEP_ANGLE * DIRECTION_SIGN;
  } else if (rightLit && !leftLit) {
    delta = STEP_ANGLE * DIRECTION_SIGN;
  }

  if (delta != 0) {
    int nextAngle = constrain(currentAngle + delta, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
    if (nextAngle != currentAngle) {
      currentAngle = nextAngle;
      trackerServo.write(currentAngle);
    }
  }

  Serial.print(F("LDR1(D3): "));
  Serial.print(leftLit ? F("LIGHT") : F("DARK "));
  Serial.print(F(" | LDR2(D4): "));
  Serial.print(rightLit ? F("LIGHT") : F("DARK "));
  Serial.print(F(" | Servo(D5): "));
  Serial.print(currentAngle);
  Serial.println(F(" deg"));

  delay(LOOP_DELAY_MS);
}
