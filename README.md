# lib-MLX90614
Melexis MLX90614 non-contact IR thermometer ESP32/Arduino library

This library uses the TwoWireDevice base class present in lib-TwoWireDevice.
Targets the M5Stack NCIR module (MLX90614ESF-BAA).

# Datasheet
MLX90614-datasheet-melexis.pdf (included)

# Sensor specs
* Supply: 3.3V (2.6V..3.6V — not 5V tolerant)
* I2C address: 0x5A (default, reprogrammable via EEPROM)
* I2C / SMBus @ up to 100 kHz
* Resolution: 0.02 °C
* Ambient temperature range: -40 °C .. 125 °C, accuracy ±0.5 °C
* Object temperature range: -70 °C .. 382.2 °C, accuracy ±0.5 °C (0–50 °C)
* Field of view: 90° (ESF-BAA), 35° (ESF-DCI), 
* **Sensor reports the average temperature of its field-of-view**

# PEC (SMBus CRC)
If `MLX90614_CHECK_PEC` is defined in `MLX90614.h`, enabling SMBus
Packet Error Code verification on every read (CRC-8, polynomial 0x07).
Comment out the define to use a simpler 2-byte read without CRC checking.

## Author
This software is written by [Tijs van Roon](https://github.com/knifter). It is free to use under the [MIT License](LICENSE).
