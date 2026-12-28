unsigned long ledOffAt = 0;
unsigned long lastByteAt = 0;
bool needNewline = false;

void setup() {
  Serial.begin(115200);      // USB, debug only
  Serial1.begin(115200);     // D0 = RX, D1 = TX to STM32
  pinMode(LED_BUILTIN, OUTPUT);

  delay(100);
  while (Serial1.available() > 0) Serial1.read();  // discard startup noise
}

void loop() {
  while (Serial.available() > 0) {
    char up = toupper(Serial.read());

    Serial1.write(up);               // echo to STM32 (unchanged, no newline added)
    if (Serial) Serial.write(up);    // show on Serial Monitor

    lastByteAt = millis();
    needNewline = true;

    digitalWrite(LED_BUILTIN, HIGH);
    ledOffAt = millis() + 5;
  }

  // No byte for 20 ms -> the message has ended, so start a new line
  if (needNewline && (millis() - lastByteAt > 20)) {
    if (Serial) Serial.println();
    needNewline = false;
  }

  if (ledOffAt && millis() > ledOffAt) {
    digitalWrite(LED_BUILTIN, LOW);
    ledOffAt = 0;
  }
}
