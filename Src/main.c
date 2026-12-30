
#include "bme_280.h"

GPIO_Handle_t gpio;
I2Cx_Handle_t i2c;


void EXTI9_5_IRQHandler(void) {
	GPIO_ISRHandling(GPIO_PIN_9);
	BME_ReadData(&i2c);
}

int main() {
	BME_I2CConnectionInit(&i2c);
	setvbuf(stdout, NULL, _IONBF, 0);

	if(!BME_SensorConfirmation(&i2c)) printf("Sensor addressis wrong\n");
	else printf("Sensor is BME280\n");

	BME_StoreCaliberationValues(&i2c);
	while(1);
}
