// UNO R4 WiFi: SPI0 slave via direct registers.
// D10=P103 (SSLA0), D11=P411 (MOSIA), D12=P410 (MISOA), D13=P102 (RSPCKA)

#include "bsp_api.h"

#define RX_BUF_SIZE 128
static uint8_t rxBuf[RX_BUF_SIZE];

static void setPinToSPI(volatile uint32_t *pfs) {
  *pfs = (6u << 24) | (1u << 16);   // PSEL = 6 (SPI0), PMR = 1 (Peripheral mode)
}

static void spiSlaveBegin() {
  // 1. Enable module clock for SPI0
  R_BSP_MODULE_START(FSP_IP_SPI, 0);

  // 2. Unlock PFS registers
  R_PMISC->PWPR = 0x00;
  R_PMISC->PWPR = 0x40;

  // 3. Configure physical header pins to SPI0
  setPinToSPI(&R_PFS->PORT[1].PIN[2].PmnPFS);   // D13 RSPCKA (SCLK)
  setPinToSPI(&R_PFS->PORT[1].PIN[3].PmnPFS);   // D10 SSLA0  (NSS)
  setPinToSPI(&R_PFS->PORT[4].PIN[11].PmnPFS);  // D11 MOSIA  (MOSI)
  setPinToSPI(&R_PFS->PORT[4].PIN[10].PmnPFS);  // D12 MISOA  (MISO)

  // 4. Lock PFS registers
  R_PMISC->PWPR = 0x00;
  R_PMISC->PWPR = 0x80;

  // 5. Configure SPI0 registers
  R_SPI0->SPCR     = 0x00;           // Disable during setup
  R_SPI0->SPPCR    = 0x00;           // Normal mode
  R_SPI0->SPDCR    = 0x40;           // Byte-wide data access
  R_SPI0->SPCMD[0] = (7u << 8);      // 8-bit frame, CPOL=0, CPHA=0, MSB first
  R_SPI0->SSLP     = 0x00;           // SSL0 active-low
  R_SPI0->SPSR     = 0x00;           // Clear status flags
  R_SPI0->SPCR     = (1u << 6);      // SPE=1, Slave mode (MSTR=0, SPMS=0)

  // 6. Prime transmit buffer (Required on RA4M1 to enable receiver clocking)
  R_SPI0->SPDR_BY  = 0x00;
}

static bool readByte(uint8_t &b, uint32_t timeout_us) {
  // Clear overrun if prior transaction overflowed
  if (R_SPI0->SPSR & 0x20) {
    R_SPI0->SPSR &= ~0x20;
  }

  uint32_t t = micros();
  // Wait for SPRF (bit 7)
  while (!(R_SPI0->SPSR & 0x80)) {
    if (timeout_us && (micros() - t) > timeout_us) {
      return false;
    }
  }

  b = R_SPI0->SPDR_BY;
  R_SPI0->SPDR_BY = 0x00; // Keep TX buffer primed
  return true;
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 2500);

  spiSlaveBegin();
  Serial.println("\n--- HW SPI Slave Ready ---");
}

void loop() {

  static uint32_t lastTick = 0;
  if (millis() - lastTick > 2000) {
    lastTick = millis();
    Serial.println("Arduino alive, waiting for SPI...");
  }
  uint8_t dataLen = 0;

  // Wait with a 50 ms timeout for the length byte from STM32
  if (readByte(dataLen, 50000)) {
      // Serial.println(dataLen);
    if (dataLen == 0 || dataLen >= RX_BUF_SIZE) {
      return;
    }

    // Read all payload bytes rapidly into the buffer without printing
    uint8_t bytesRead = 0;
    for (uint8_t i = 0; i < dataLen; i++) {
      if (readByte(rxBuf[i], 10000)) { // 10 ms timeout per byte
        bytesRead++;
      } else {
        break;
      }
    }
    rxBuf[bytesRead] = '\0';

    // Print only AFTER the whole packet is captured
    Serial.println(dataLen);
    Serial.println((char*)rxBuf);
  }
}
