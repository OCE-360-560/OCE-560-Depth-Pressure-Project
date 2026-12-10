# Secchi Depth Reading Project
Logs time, pressure (hpa), depth(m), lux, and temperature(c)
Pressure Sensor Data.csv once a second.

This project runs on Rasberry Pi Pico 2.

## Hardware and wiring
| Part                               |Part Pin             | Pico 2 pin                 |
|------------------------------------|---------------------|----------------------------|
|I2C                                 |VIN, GND, SD, SLC    | 3V3, GND, GP16, 17         |
|SD Card                             |VIN GND SCK TX RX CS | 3V3, GND, GP18, 19, 20, 21 |
|light sensor                        |VIN GND SD, SCL      | 5V, GND, GP16, 17          |
|pressure                            |VIN GND SD, SCL      | 5V, GND, GP16, 17          |
|LCD                                 |VIN GND SDA SCL      | 3V3, GND, GP16, 17         |
|push button                         |sig_pin              | GP27                       |
|bit shifter                         |sig_pin              | GP27                       |
|L7805                               |In Out GND           | 12V 5V GND                 |




## Build and run
1. Instal VS code and Rabserryy Pi Pico 2. extenison insid VS code
CLone this repo. Trust the code when prompted
3. Command Palette---> **Rasberry Pi Pico: Import Pico Project
4. Run the code 
## Files
1. Output will log readings in "Pressure Sensor Data run [i].csv"
2. Pushing the button will cause the current run to stop and a new run to start with the name: "Pressure Data run [i].csv" where 'i' is the run number
## Third-party code
-bno08x: BNO080/BNO085 IMU driver for the Pico SDK
A small polled I2C driver for the BNO08x family (BNO080, BNO085, BNO086) on the Raspberry Pi Pico SDK, written for OCE360/560. The chip runs its own sensor fusion and sends reports; this driver turns on the reports you ask for and keeps the newest value of each. Plain C11, no dynamic memory, about 650 lines with comments

-lib/pico_fatfs (FatFs R0.15 ([http://elm-chan.org/fsw/ff/00index_e.html]))
License: MIT
## Known issues
No known issues

