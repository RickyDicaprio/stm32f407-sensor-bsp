#include <Arduino.h>
#include "bsp_api.h"

#define ACK  0xF5
#define NACK 0xA5

#define COMMAND_LED_CTRL      0x50
#define COMMAND_SENSOR_READ   0x51
#define COMMAND_LED_READ      0x52
#define COMMAND_PRINT         0x53
#define COMMAND_ID_READ       0x54

#define SPI_CPHA  1      // must match the master (SPI_CPHA_HIGH); CPOL = 0
#define ID_LEN    10     // the master reads exactly 10 bytes

const byte led = 9;
uint8_t dataBuff[255];
const char board_id[] = "ARDUINOR4WIFI";

// R4 WiFi SPI0: D10=P103 SSLA0, D11=P411 MOSIA, D12=P410 MISOA, D13=P102 RSPCKA
static void muxSpiPin(uint8_t port, uint8_t pin)
{
  R_PFS->PORT[port].PIN[pin].PmnPFS = (0x06UL << 24) | (1UL << 16);  // PSEL = SPI, PMR = 1
}

// Fast register reads (no function-call overhead inside the polling loops)
#define SS_HIGH()  (R_PFS->PORT[1].PIN[3].PmnPFS & (1U << 1))  // P103 PIDR
#define SPTEF()    (R_SPI0->SPSR & (1U << 5))
#define SPRF()     (R_SPI0->SPSR & (1U << 7))

static void SPI_SlaveInit(void)
{
  R_BSP_MODULE_START(FSP_IP_SPI, 0);
  R_SPI0->SPCR = 0;

  R_PMISC->PWPR = 0x00;
  R_PMISC->PWPR = 0x40;
  muxSpiPin(1, 3);    // SSLA0
  muxSpiPin(1, 2);    // RSPCKA
  muxSpiPin(4, 11);   // MOSIA
  muxSpiPin(4, 10);   // MISOA
  R_PMISC->PWPR = 0x00;
  R_PMISC->PWPR = 0x80;

  R_SPI0->SPDCR    = R_SPI0_SPDCR_SPBYT_Msk;
  R_SPI0->SPCMD[0] = 0x0700 | SPI_CPHA;      // 8-bit, MSB first, CPOL=0
  R_SPI0->SPCR     = (1U << 6);              // SPE, slave
}

static uint8_t rx(void)
{
  while (!SPRF()) if (SS_HIGH()) return 0xFF;
  return R_SPI0->SPDR_BY;
}

// Load tx for the NEXT frame, then complete that frame and return what was received.
static uint8_t xfer(uint8_t tx)
{
  while (!SPTEF()) if (SS_HIGH()) return 0xFF;
  R_SPI0->SPDR_BY = tx;
  return rx();
}

// Keep a byte queued so the first frame of the next command has something to send
static inline void preloadTx(void)
{
  if (SPTEF()) R_SPI0->SPDR_BY = 0xFF;
}

static void handleCommand(void)
{
  const char* msg = nullptr;

  uint8_t cmd = rx();                          // frame 1
  if (SS_HIGH()) return;                       // master closed the session

  uint8_t resp = (cmd >= COMMAND_LED_CTRL && cmd <= COMMAND_ID_READ) ? ACK : NACK;
  xfer(resp);                                  // frame 2: master clocks the ACK out

  if (resp == ACK)
  {
    switch (cmd)
    {
      case COMMAND_LED_CTRL: {
        uint8_t pin = xfer(0xFF);
        uint8_t value = xfer(0xFF);
        if (!SS_HIGH()) {
          pinMode(pin, OUTPUT);
          digitalWrite(pin, value ? HIGH : LOW);
          msg = "RCVD:COMMAND_LED_CTRL";
        }
        break;
      }
      case COMMAND_SENSOR_READ: {
        uint8_t idx = xfer(0xFF);
        uint8_t val = map(analogRead(A0 + (idx % 6)), 0, 1023, 0, 255);
        xfer(val);                             // master waits before clocking this out
        msg = "RCVD:COMMAND_SENSOR_READ";
        break;
      }
      case COMMAND_LED_READ: {
        uint8_t pin = xfer(0xFF);
        xfer(digitalRead(pin));
        msg = "RCVD:COMMAND_LED_READ";
        break;
      }
      case COMMAND_PRINT: {
        uint8_t len = xfer(0xFF), n = 0;
        for (uint8_t i = 0; i < len; i++) {
          uint8_t b = xfer(0xFF);
          if (n < sizeof(dataBuff) - 1) dataBuff[n++] = b;
        }
        dataBuff[n] = '\0';
        msg = "RCVD:COMMAND_PRINT";
        break;
      }
      case COMMAND_ID_READ: {
        for (uint8_t i = 0; i < ID_LEN; i++) xfer(board_id[i]);
        msg = "RCVD:COMMAND_ID_READ";
        break;
      }
    }
  }

  preloadTx();                                 // before any slow Serial printing
  if (cmd == COMMAND_PRINT && msg) Serial.println((char*)dataBuff);
  if (msg) Serial.println(msg);
}

void setup()
{
  Serial.begin(115200);
  while (!Serial && millis() < 3000);
  pinMode(led, OUTPUT);
  digitalWrite(led, LOW);
  SPI_SlaveInit();
  Serial.println("R4 WiFi SPI slave ready");
}

void loop()
{
  if (SPRF()) (void)R_SPI0->SPDR_BY;           // drop a stale byte
  preloadTx();
  while (SS_HIGH());                           // idle until the master enables SPE
  while (!SS_HIGH()) handleCommand();          // NSS stays low for ALL five commands
}
