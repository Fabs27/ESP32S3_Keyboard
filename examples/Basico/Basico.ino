#include <Keyboard.h>

void setup() {
  Keyboard.begin();
  delay(2000);

  Keyboard.print("Ola do ESP32-S3!");
  Keyboard.write(KEY_RETURN);

  // Atalho: Ctrl+A
  Keyboard.press(KEY_CTRL);
  Keyboard.write(KEY_A);
  Keyboard.release(KEY_CTRL);
}

void loop() {}
