#include <DigiKeyboard.h>

#define IR_PIN 2
#define LED_PIN 1

#define KEY_EQUAL 46
#define KEY_MINUS 45

unsigned long waitForLevel(int level, unsigned long timeout) {
  unsigned long start = micros();
  while (digitalRead(IR_PIN) == level) {
    if (micros() - start > timeout)
      return 0;
  }
  return micros() - start;
}

unsigned long readNEC() {

  if (digitalRead(IR_PIN) == HIGH)
    return 0;

  unsigned long lowTime = waitForLevel(LOW, 12000);
  if (lowTime < 8500 || lowTime > 9500)
    return 0;

  unsigned long highTime = waitForLevel(HIGH, 6000);

  if (highTime > 2000 && highTime < 2500)
    return 0;

  if (highTime < 4000 || highTime > 5000)
    return 0;

  unsigned long data = 0;

  for (int i = 0; i < 32; i++) {

    lowTime = waitForLevel(LOW, 1000);
    if (lowTime < 400 || lowTime > 700)
      return 0;

    highTime = waitForLevel(HIGH, 2000);

    if (highTime > 1000)
      data |= (1UL << i);
  }

  return data;
}

void volumeUp() {
  DigiKeyboard.sendKeyStroke(KEY_EQUAL, MOD_ALT_LEFT | MOD_SHIFT_LEFT);
}

void volumeDown() {
  DigiKeyboard.sendKeyStroke(KEY_MINUS, MOD_ALT_LEFT | MOD_SHIFT_LEFT);
}

void nextTrack() {
  DigiKeyboard.sendKeyStroke(0x4F, MOD_CONTROL_LEFT | MOD_ALT_LEFT);
}

void prevTrack() {
  DigiKeyboard.sendKeyStroke(0x50, MOD_CONTROL_LEFT | MOD_ALT_LEFT);
}

void sleepMode() {
  DigiKeyboard.sendKeyStroke(15, MOD_GUI_LEFT);  // Super + L
}

void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {

  DigiKeyboard.update();

  unsigned long code = readNEC();

  if (code != 0) {

    byte command = (code >> 16) & 0xFF;

    digitalWrite(LED_PIN, HIGH);
    delay(50);
    digitalWrite(LED_PIN, LOW);

    switch (command) {

      case 0x15:
        volumeUp();
        break;

      case 0x07:
        volumeDown();
        break;

      case 0x40:
        nextTrack();
        break;

      case 0x44:
        prevTrack();
        break;

      case 0x47:   // B847FF00
        sleepMode();
        break;
    }

    DigiKeyboard.delay(250);
  }
}
