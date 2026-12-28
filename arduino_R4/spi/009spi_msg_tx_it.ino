#include <Arduino.h>
#include "bsp_api.h"

#define MAX_LEN          500
#define NOTIFY_PIN       8

#define SPI_CPOL         0
#define SPI_CPHA         1

#define BYTE_WAIT_US     500000UL

#define SPCR_SPE         (1U << 6)
#define SPSR_SPTEF       (1U << 5)
#define SPSR_SPRF        (1U << 7)

#define SPCMD_SPB_8BIT   0x0700U
#define SPCMD_CPHA       ((uint16_t)(SPI_CPHA) << 0)
#define SPCMD_CPOL       ((uint16_t)(SPI_CPOL) << 1)

#define SS_HIGH()        ((R_PORT1->PIDR & (1U << 3)) != 0)
#define SPRF()           ((R_SPI0->SPSR & SPSR_SPRF) != 0)

static uint8_t  userBuffer[MAX_LEN];
static uint16_t msgLen = 0;

static void spiMuxPin(uint8_t port, uint8_t pin)
{
  R_PFS->PORT[port].PIN[pin].PmnPFS = (0x06UL << 24) | (1UL << 16);
}

static void spiSlaveInit(void)
{
  R_BSP_MODULE_START(FSP_IP_SPI, 0);
  R_SPI0->SPCR = 0;

  R_PMISC->PWPR = 0x00;
  R_PMISC->PWPR = 0x40;
  R_PFS->PORT[1].PIN[3].PmnPFS = (0x06UL << 24) | (1UL << 16) | (1UL << 4);
  spiMuxPin(1, 2);
  spiMuxPin(4, 11);
  spiMuxPin(4, 10);
  R_PMISC->PWPR = 0x00;
  R_PMISC->PWPR = 0x80;

  R_SPI0->SPDCR    = R_SPI0_SPDCR_SPBYT_Msk;
  R_SPI0->SPCMD[0] = SPCMD_SPB_8BIT | SPCMD_CPOL | SPCMD_CPHA;
}

static void spiSlaveArm(uint8_t firstByte)
{
  R_SPI0->SPCR = 0;
  (void)R_SPI0->SPSR;
  R_SPI0->SPSR = 0x00;
  if (SPRF()) (void)R_SPI0->SPDR_BY;

  R_SPI0->SPDR_BY = firstByte;
  R_SPI0->SPCR    = SPCR_SPE;
}

static void spiSlaveDisarm(void)
{
  R_SPI0->SPCR = 0;
}

/* Wait purely on SPI0 clock progress without aborting on NSS level */
static bool spiWaitFlag(uint8_t mask, uint32_t timeoutUs)
{
  uint32_t t0 = micros();
  while (!(R_SPI0->SPSR & mask)) {
    if ((uint32_t)(micros() - t0) > timeoutUs) return false;
  }
  return true;
}

static bool spiSendMessage(const uint8_t* buf, uint16_t len)
{
  for (uint16_t i = 0; i < len; i++) {
    if (i + 1 < len) {
      if (!spiWaitFlag(SPSR_SPTEF, BYTE_WAIT_US)) return false;
      R_SPI0->SPDR_BY = buf[i + 1];
    }
    if (!spiWaitFlag(SPSR_SPRF, BYTE_WAIT_US)) return false;
    (void)R_SPI0->SPDR_BY;
  }
  return true;
}

static void notifyMaster(void)
{
  digitalWrite(NOTIFY_PIN, LOW);
  delayMicroseconds(50);
  digitalWrite(NOTIFY_PIN, HIGH);
}

static bool readUserMessage(void)
{
  while (Serial.available()) {
    char c = (char)Serial.read();
    userBuffer[msgLen++] = (uint8_t)c;

    if (c == '\r' || c == '\n' || msgLen == MAX_LEN) {
      userBuffer[msgLen - 1] = '\0';
      return true;
    }
  }
  return false;
}

void setup()
{
  Serial.begin(115200);
  while (!Serial && millis() < 3000);

  pinMode(NOTIFY_PIN, OUTPUT);
  digitalWrite(NOTIFY_PIN, HIGH);

  spiSlaveInit();

  Serial.println("UNO R4 WiFi hardware SPI slave ready");
  Serial.println("Type anything and send...");
}

void loop()
{
  if (!readUserMessage()) return;

  uint16_t len = msgLen;
  msgLen = 0;

  if (len <= 1) return;

  Serial.println("Your message...");
  Serial.println((char*)userBuffer);

  spiSlaveArm(userBuffer[0]);
  notifyMaster();

  Serial.print("Message sent: ");
  Serial.println(spiSendMessage(userBuffer, len) ? "OK" : "clock timeout");

  spiSlaveDisarm();
  Serial.println("Type anything and send with space in the beginning...");
}
