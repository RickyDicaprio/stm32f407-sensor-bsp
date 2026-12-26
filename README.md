# STM32F407 Sensor [BSP](https://en.wikipedia.org/wiki/Board_support_package)(Board Support Package)

This is a Bare-Metal, register level Board Support Package for the **STM32F407G-DISC1** (STM32F407VGT6, Cortex-M4)

**End Goal** - Sensing foundation of an [HVAC](https://en.wikipedia.org/wiki/Heating,_ventilation,_and_air_conditioning)-style controller by reading the temperature and humidity from the sensor via [I2C](https://en.wikipedia.org/wiki/I2C) or [SPI](https://en.wikipedia.org/wiki/Serial_Peripheral_Interface) and stream the readings over [UART](https://en.wikipedia.org/wiki/Universal_asynchronous_receiver-transmitter)

## Status

- [x] GPIO Driver
- [x] SPI Drivers
- [x] USART Driver
- [x] I2C Driver
- [ ] BME280 sensor layer
- [ ] CI pipeline


## Hardware

| Item | Purpose |
|---|---|
| STM32F407G-DISC1 | Target board |
| BME280 breakout | Temperature / humidity sensor
| USB-to-TTL adapter | UART output on PC 
| TXB0108 Logic Level Coverter |  Low to High transmission safety






## Subsections to add
- Design approach
- Projet structure
- Build and Flashing Instructions
- References Section

