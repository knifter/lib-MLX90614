#include "MLX90614.h"
#include <tools-log.h>

enum : uint8_t
{
    REG_TA      = 0x06,     // Ambient temperature
    REG_TOBJ1   = 0x07,     // Object temperature channel 1
    REG_TOBJ2   = 0x08      // Object temperature channel 2
};

bool MLX90614::begin()
{
    if (!TwoWireDevice::begin())
    {
        WARNING("MLX90614.begin(): Wire.begin() failed");
        return false;
    };
    float t = readAmbientTemp();
    if (isnan(t) || last_error() != 0)
    {
        WARNING("MLX90614.begin(): readAmbientTemp() returned NAN (I2C error: %s)", last_error_text());
        return false;
    };
    return true;
};

// CRC-8 / SMBus: poly = 0x07, init = 0x00, no reflection
uint8_t crc8_byte(uint8_t crc, uint8_t data)
{
    crc ^= data;
    for(int i = 0; i < 8; i++)
        crc = (crc & 0x80) ? (crc << 1) ^ 0x07 : (crc << 1);
    return crc;
};

float MLX90614::readTemp(uint8_t reg)
{
#ifdef MLX90614_CHECK_PEC
    uint8_t buf[3];
    readreg(reg, buf, 3);
    Serial.printf("Read[%02x] = %02x %02x %02x\n", reg, buf[0], buf[1], buf[2]);

    if (last_error())
        return NAN;

    uint8_t crc = 0;
    crc = crc8_byte(crc, (_i2caddr << 1) | 0);  // write address
    crc = crc8_byte(crc, reg);
    crc = crc8_byte(crc, (_i2caddr << 1) | 1);  // read address (repeated start)
    crc = crc8_byte(crc, buf[0]);
    crc = crc8_byte(crc, buf[1]);
    if (crc != buf[2])
    {
        ERROR("CRC Failed while reading temp.");
        return NAN;
    };

    uint16_t raw = buf[0] | ((uint16_t)buf[1] << 8);
#else
    uint16_t raw = readreg16_LM(reg);
    if (last_error())
        return NAN;
#endif

    // Raw 16-bit word to degrees Celsius.
    // MLX90614 encodes temperature as: T_kelvin = raw * 0.02
    // Bit 15 is an error flag.
    if (raw & 0x8000)   // error flag in bit 15
        return NAN;
    return raw * 0.02f - 273.15f;
};

float MLX90614::readObjectTemp()
{
    return readTemp(REG_TOBJ1);
};

float MLX90614::readAmbientTemp()
{
    return readTemp(REG_TA);
};
