# A4 SD Logger
Logs time, pressure (hpa), depth(m), lux,  and temperature(c)
Pressure Sensor Data.csv once a second.

This project runs on RAsberry Pi Pico 2.

## Hardware and wiring
| Part                               | Pico 2 pin                 |
|------------------------------------|----------------------------|
| SD CLK, DI, DO, CS                 | GP18, 19, 20, 21           |
| VIN GND SDA SCL INT RST (IMU)      | 3V3, GND, GP02, 03, 12, 13 |
| VIN GND Tx Rx (GPS)                | 3V3, GND, GP07, 06         |
| VIN GND signal pin (servo)         | 5V, GND, GP16              |
| VIN GND sig_pin dir_1 dir_2 (motor)| 3V3, GND, GP26 GP27 GP28   |
| VIN GND SDA SCL INT RST (INA)      | 3V3, GND, GP02, 03, 12, 13 |



## Build and run
1. Instal VS code and Rabserryy Pi Pico 2. extenison insid VS code
CLone this repo. Trust the code when prompted
3. Command Palette---> **Rasberry Pi Pico: Import Pico Project
4. Run the code 
## Files
1. Output will log readings in a6_serial.csv.
## Third-party code
-bno08x: BNO080/BNO085 IMU driver for the Pico SDK
A small polled I2C driver for the BNO08x family (BNO080, BNO085, BNO086) on the Raspberry Pi Pico SDK, written for OCE360/560. The chip runs its own sensor fusion and sends reports; this driver turns on the reports you ask for and keeps the newest value of each. Plain C11, no dynamic memory, about 650 lines with comments
-lib/pico_fatfs (FatFs R0.15 ([http://elm-chan.org/fsw/ff/00index_e.html]))
-air530: https://github.com/OCE-360-560/air530
This is a function built to assist with the GPS UART data taking in the data and assisting with processing and exporting the data to be saved
License: MIT
## Known issues
No known issues

