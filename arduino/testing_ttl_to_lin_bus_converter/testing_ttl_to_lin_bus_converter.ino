#include <LINBus_stack.h>

LINBus_stack lin;
const int LED_PIN = LED_BUILTIN;

uint8_t last[8];
size_t lastLen = 0;
unsigned long lastBlink = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  lin.begin(19200);                // try 10400 if your car uses that

	// blink 5 times to show it's updated
	for (int i = 0; i < 5; i++) {
		digitalWrite(LED_PIN, HIGH);
		delay(200);
		digitalWrite(LED_PIN, LOW);
		delay(200);
	}

}

void loop() {
  uint8_t buf[8];
  size_t len = 0;

  if (lin.read(buf, sizeof(buf), &len)) {
    bool changed = (len != lastLen);
    if (!changed) {
      for (size_t i = 0; i < len; i++) {
        if (buf[i] != last[i]) { changed = true; break; }
      }
    }

    if (changed) {
      digitalWrite(LED_PIN, HIGH);         // saw button/state change
      lastBlink = millis();
      lastLen = len;
      for (size_t i = 0; i < len; i++) last[i] = buf[i];
    }
  }

  // keep LED on long enough to see it
  if (millis() - lastBlink > 150) {
    digitalWrite(LED_PIN, LOW);
  }
}
