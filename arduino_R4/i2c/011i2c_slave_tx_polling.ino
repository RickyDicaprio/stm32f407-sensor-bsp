#include <Wire.h>

#define SLAVE_ADDR 0x68

// Static storage: the R4 Wire core keeps only the pointer to the data
static const char name_msg[] = "Hello World\n";
static uint8_t msg_len = sizeof(name_msg) - 1;   // 23

#define CMD_NONE   0
#define CMD_LENGTH 1
#define CMD_DATA   2

volatile uint8_t active_cmd = CMD_NONE;
volatile uint8_t last_cmd = CMD_NONE;
volatile bool gotCmd = false;

// Master wrote a command. Only parse it here, never call Serial.
void receiveEvent(int bytes) {
  char cmd[16];
  uint8_t n = 0;
  while (Wire.available()) {
    char c = Wire.read();
    if (n < sizeof(cmd) - 1) cmd[n++] = c;
  }
  cmd[n] = '\0';

  if (strcmp(cmd, "l") == 0)    active_cmd = CMD_LENGTH;
  else if (strcmp(cmd, "d") == 0) active_cmd = CMD_DATA;
  else                               active_cmd = CMD_NONE;

  last_cmd = active_cmd;
  gotCmd = true;
}

// Master wants to read. Reply according to the last command.
void requestEvent() {
  if (active_cmd == CMD_LENGTH) {
    Wire.write(&msg_len, 1);
    active_cmd = CMD_NONE;
  } else if (active_cmd == CMD_DATA) {
    Wire.write((const uint8_t*)name_msg, msg_len);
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
