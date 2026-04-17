#ifndef __MLX90614_H
#define __MLX90614_H

#include <Arduino.h>
#include <TwoWireDevice.h>

// Define MLX90614_CHECK_PEC to verify the SMBus CRC on every read.
// Undefine (default) to skip PEC and do a simple 2-byte read.
#define MLX90614_CHECK_PEC

#define MLX90614_ADDRESS_DEFAULT    (0x5A)

class MLX90614 : public TwoWireDevice
{
    public:
        MLX90614(TwoWire& wire, const uint8_t addr = MLX90614_ADDRESS_DEFAULT) : TwoWireDevice(wire, addr) {};
        MLX90614(const uint8_t addr = MLX90614_ADDRESS_DEFAULT) : TwoWireDevice(addr) {};
        ~MLX90614() {};

        bool begin();

        float readObjectTemp();   // Object (IR) temperature in °C
        float readAmbientTemp();  // Ambient (die) temperature in °C

        uint32_t max_clock() const override { return 100000; };

    protected:
        float readTemp(uint8_t reg);

    private:
#ifdef MLX90614_CHECK_PEC
        uint16_t _readreg_pec(uint8_t reg);
#endif
};

#endif // __MLX90614_H
