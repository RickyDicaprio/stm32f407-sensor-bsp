void setup() {
  Serial.begin(115200);
  while (!Serial); // Wait for Serial Monitor connection

  // Allow USB-CDC bridge to stabilize and flush leftover bootloader bytes
  delay(100);
  while (Serial.available() > 0) {
    Serial.read(); // Discard noise bytes
  }

  // Hardware UART to STM32
  Serial1.begin(115200);
  pinMode(13, OUTPUT);

  Serial.println("Arduino UART Receiver Initialized");
  Serial.println("---------------------------------");
}

void loop() {
  // Check if bytes arrived from STM32 PA2 into Arduino Pin 0
  if (Serial1.available() > 0) { 
    digitalWrite(13, HIGH);
    char in_read = Serial1.read();
    Serial.print(in_read);
    delay(5);
    digitalWrite(13, LOW);
  }
}
