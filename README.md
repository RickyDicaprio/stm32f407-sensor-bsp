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

## Project Structure
```text
.
├── Drivers/
│   ├── Inc/              # Driver and device header files
│   └── Src/              # Driver source files
├── Src/                  # main.c and syscalls.c
├── Startup/              # Startup assembly code
├── Tests/
│   ├── stm32/
│   │   ├── gpio/         # Tests 001–003
│   │   ├── uart/         # Tests 004–005
│   │   ├── spi/          # Tests 006–009
│   │   └── i2c/          # Tests 010–013
│   └── arduino_r4/       # Matching Arduino UNO R4 WiFi sketches (004–013)
├── docs/
│   └── schematics/
│       ├── uart_test/    # KiCad project + uart_test.svg
│       ├── spi_test/     # KiCad project + spi_test.svg
│       ├── i2c_test/     # KiCad project + i2c_test.svg
│       └── gpio_test/    # KiCad project + gpio_test.svg
├── STM32F407VGTX_FLASH.ld
└── STM32F407VGTX_RAM.ld
```

## Tests

| STM32 File | Arduino R4 Sketch | Pins (STM32) | What it tests |
| :--- | :--- | :--- | :--- |
| `001toggle_led.c` | — | — | LED toggle |
| `002button_led.c` | — | — | Button controls LED |
| `003button_it.c` | — | — | Button interrupt |
| `004uart_tx.c` | `004uart_rx.ino` | `PA2` (TX), `PA3` (RX), `PA0` (Btn), `PD12` (LED) | UART2 transmit (115200 8N1) |
| `005uart_rx_it.c` | `005uart_echo_toupper.ino` | `PB6` (TX), `PB7` (RX), `PB4` (Btn), `PB5` (LED) | UART1 TX + interrupt RX (115200 8N1) |
| `006spi_txonly_loop.c` | — | `PB12` (NSS), `PB13` (SCLK), `PB15` (MOSI) | SPI2 continuous TX loop |
| `007spi_txonly_arduino_r4.c` | `007spi_rxonly_R4.ino` | `PB12` (NSS), `PB13` (SCLK), `PB15` (MOSI), `PA0` (Btn), `PD12` (LED) | SPI2 button-triggered TX to Arduino R4 |
| `008spi_cmd_handling.c` | `008spi_cmd_slave.ino` | `PB12–PB15`, `PA0` (Btn), `PD12` (LED) | SPI2 full-duplex command/ACK (`0x50`–`0x54`) |
| `009spi_msg_rcv_it.c` | `009spi_msg_tx_it.ino` | `PB12–PB15`, `PD6` (EXTI6 from R4 `D8`) | SPI2 interrupt RX from Arduino R4 |
| `010i2c_msg_tx.c` | `010i2c_slave_rx.ino` | `PB6` (SCL), `PB7` (SDA), `PD9` (Btn) | I2C1 master transmit to `0x68` |
| `011i2c_msg_rcv.c` | `011i2c_slave_tx_polling.ino` | `PB6` (SCL), `PB7` (SDA), `PD9` (Btn) | I2C1 master polling receive from `0x68` |
| `012i2c_msg_rcv_it.c` | `012i2c_slave_tx_it.ino` | `PB8` (SCL), `PB9` (SDA), `PD9` (Btn) | I2C1 master interrupt receive from `0x68` |
| `013i2c_slave_tx.c` | `013i2c_master_rx.ino` | `PB6` (SCL), `PB7` (SDA), `PD9` (Btn) | I2C1 slave transmit (`0x68`) to Arduino R4 |

## Wiring Schematics

- **UART (Tests 004, 005):** `docs/schematics/uart_test/uart_test.svg` — STM32F407 (`PA2`/`PA3`, `PB6`/`PB7`) ↔ Level Shifter ↔ Arduino UNO R4 WiFi (`D0`/`D1`). *(pending)*
- **SPI (Tests 006–009):** `docs/schematics/spi_test/spi_test.svg` — *(pending)*
- **I2C (Tests 010–013):** `docs/schematics/i2c_test/i2c_test.svg` — *(pending)*
- **GPIO (Tests 001–003):** `docs/schematics/gpio_test/gpio_test.svg` — *(pending)*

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

