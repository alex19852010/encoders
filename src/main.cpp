#include <Arduino.h>

#define ENC_A 32
#define ENC_B 33

volatile int encoderPos = 0;
volatile uint8_t lastState = 0;

void IRAM_ATTR onEncoder() {
  uint8_t a = digitalRead(ENC_A);
  uint8_t b = digitalRead(ENC_B);
  uint8_t state = (a << 1) | b;

  uint8_t transition = (lastState << 2) | state;

  // Таблица переходов
  if (
    transition == 0b0001 ||
    transition == 0b0111 ||
    transition == 0b1110 ||
    transition == 0b1000
  ) {
    encoderPos++; // вправо
  }
  else if (
    transition == 0b0010 ||
    transition == 0b0100 ||
    transition == 0b1101 ||
    transition == 0b1011
  ) {
    encoderPos--; // влево
  }

  lastState = state;
}

void setup() {
  Serial.begin(115200);

  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);

  lastState = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);

  attachInterrupt(digitalPinToInterrupt(ENC_A), onEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B), onEncoder, CHANGE);

  Serial.println("Encoder stable mode ready");
}

void loop() {
  static int lastPos = 0;

  if (encoderPos != lastPos) {
    lastPos = encoderPos;
    Serial.println(encoderPos);
  }
}