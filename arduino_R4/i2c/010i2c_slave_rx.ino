#include <Wire.h>

#define MY_ADDR 0x68

char buf[32];
volatile uint8_t len = 0;
volatile bool ready = false;

void onReceive(int n) {
  len = 0;
  while (Wire.available()) {
    char c = Wire.read();
    if (len < sizeof(buf) - 1) buf[len++] = c;
  }
  buf[len] = '\0';
  ready = true;
}

void setup() {
  Serial.begin(9600);
  Wire.begin(MY_ADDR);
  Wire.onReceive(onReceive);
  Serial.println("Slave ready at 0x68");
}

void loop() {
  if (ready) {
    ready = false;
    Serial.print("Received: ");
    Serial.println(buf);
  }
}
