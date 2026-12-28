#include <Wire.h>

#define SLAVE_ADDR 0x68

void setup() {
  Serial.begin(9600);
  Wire.begin();              // no address = master
  Wire.setClock(100000);     // 100 kHz standard mode
  Serial.println("Master ready. Send any key to read.");
}

bool sendCommand(char cmd) {
  Wire.beginTransmission(SLAVE_ADDR);
  Wire.write(cmd);
  if (Wire.endTransmission() != 0) {
    Serial.println("Error: slave did not ACK");
    return false;
  }
  return true;
}

void loop() {
  if (!Serial.available()) return;
  delay(10);
  while (Serial.available()) Serial.read();

  // 1. get the length
  if (!sendCommand('l')) return;
  if (Wire.requestFrom(SLAVE_ADDR, 1) != 1) return;
  uint8_t len = Wire.read();
  Serial.print("Length: ");
  Serial.println(len);

  if (len > 32) return;      // keep within the Wire buffer

  // 2. get the data
  if (!sendCommand('d')) return;
  Wire.requestFrom(SLAVE_ADDR, (int)len);

  Serial.print("Data: ");
  while (Wire.available()) Serial.print((char)Wire.read());
  Serial.println();
}
