#include <Wire.h>

#define SLAVE_ADDR 0x68

// Static storage: the R4 Wire core keeps only the pointer
static const char msg[] = "Hello! How are you ??";
static uint8_t msg_len = sizeof(msg) - 1;   // 3

#define CMD_NONE   0
#define CMD_LENGTH 1
#define CMD_DATA   2

volatile uint8_t active_cmd = CMD_NONE;
volatile uint8_t last_cmd = CMD_NONE;
volatile bool gotCmd = false;

// Master wrote a command byte: 'l' = length, 'd' = data
void receiveEvent(int bytes) {
  char c = Wire.read();
  while (Wire.available()) Wire.read();

  if (c == 'l')      active_cmd = CMD_LENGTH;
  else if (c == 'd') active_cmd = CMD_DATA;
  else               active_cmd = CMD_NONE;

  last_cmd = active_cmd;
  gotCmd = true;
}

// Master wants to read
void requestEvent() {
  if (active_cmd == CMD_LENGTH) {
    Wire.write(&msg_len, 1);
    active_cmd = CMD_NONE;
  } else if (active_cmd == CMD_DATA) {
    Wire.write((const uint8_t*)msg, msg_len);
    active_cmd = CMD_NONE;
  }
}

void setup() {
  Serial.begin(9600);
  Wire.begin(SLAVE_ADDR);
  Wire.onReceive(receiveEvent);
  Wire.onRequest(requestEvent);
  Serial.println("Slave ready at 0x68");
}

void loop() {
  if (gotCmd) {
    gotCmd = false;
    if (last_cmd == CMD_LENGTH)    Serial.println("Command: length");
    else if (last_cmd == CMD_DATA) Serial.println("Command: data");
    else                           Serial.println("Command: unknown");
  }
}
