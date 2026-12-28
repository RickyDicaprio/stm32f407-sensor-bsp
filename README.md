# STM32F407 Sensor [BSP](https://en.wikipedia.org/wiki/Board_support_package)(Board Support Package)

This is a Bare-Metal, register level Board Support Package for the **STM32F407G-DISC1** (STM32F407VGT6, Cortex-M4)

**End Goal** - Sensing foundation of an [HVAC](https://en.wikipedia.org/wiki/Heating,_ventilation,_and_air_conditioning)-style controller by reading the temperature and humidity from the sensor via [I2C](https://en.wikipedia.org/wiki/I2C) or [SPI](https://en.wikipedia.org/wiki/Serial_Peripheral_Interface) and stream the readings over [UART](https://en.wikipedia.org/wiki/Universal_asynchronous_receiver-transmitter)

## Status

- [x] GPIO Driver
- [x] SPI Driver
- [x] USART Driver
- [x] I2C Driver
- [ ] BME280 sensor layer
- [ ] CI pipeline


## Hardware

| Item | Purpose |
|---|---|
| STM32F407G-DISC1 | Target board |
| Arduino UNO R4 WiFi | Other device for UART, SPI and I2C tests |
| Logic level shifter | 3.3 V to 5 V signals |
| BME280 breakout | Temperature and humidity sensor |



## Design approach
- Register level programming, without HAL.
- One driver for each peripheral
- Each driver is tested on board.

```mermaid
flowchart TD
    A["Application<br/>and Tests"] --> B["BME280<br/>Layer"]
    B --> C["I2C / SPI<br/>drivers"]
    A --> D["GPIO / USART<br/>drivers"]
    C --> E["STM32F407<br/>registers"]
    D --> E
```

## Projet Structure
```text
.
├── Drivers/
│   ├── Inc/     # Driver and device header files
│   └── Src/     # Driver source files
├── Src/         # main.c and syscalls.c
├── Startup/     # Startup assembly code
├── Tests/       # Test programs for the drivers
├── STM32F407VGTX_FLASH.ld
└── STM32F407VGTX_RAM.ld
```

## Tests

| File | What it tests |
|---|---|
| 001toggle_led.c | LED toggle |
| 002button_led.c | Button controls LED |
| 003button_it.c | Button interrupt |
| 004uart_tx.c | UART transmit |
| 005uart_rx_it.c | UART receive with interrupt |
| 006spi_tx.c, 007spi_tx.c | SPI transmit |
| 008spi_cmd_handling.c | SPI command handling |
| 009spi_msg_rcv_it.c | SPI receive with interrupt |
| 010i2c_msg_tx.c | I2C master transmit |
| 011i2c_msg_rcv.c | I2C master receive |
| 012i2c_msg_rcv_it.c | I2C receive with interrupt |
| 013i2c_slave_tx.c | I2C slave transmit |


## Build and Flashing Instructions

1. Clone the repository.
2. In STM32CubeIDE, choose **File > Import > Existing Projects into Workspace**.
3. Include only one file with `main()` in the build. Exclude the others.
4. Build with **Project > Build Project**.
5. Connect the board by USB and click **Run** to flash it.
6. For UART tests, connect the Arduino R4 and open its Serial Monitor.


## References Section

- RM0090: STM32F407 Reference Manual
- PM0214: STM32 Cortex-M4 Programming Manual
- STM32F407VG Datasheet
- UM1472: STM32F4 Discovery Board User Manual
- MB997: STM32F407G-DISC1 Board Schematic
- Bosch BME280 Datasheet

