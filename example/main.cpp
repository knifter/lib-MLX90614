#include <Arduino.h>
#include <Wire.h>
#include <MLX90614.h>

#define PIN_SDA     GPIO_NUM_21
#define PIN_SCL     GPIO_NUM_22

MLX90614 mlx;

void setup()
{
    Serial.begin(115200);
    Serial.println("Start setup()");

    if (!Wire.begin(PIN_SDA, PIN_SCL, 100000))
    {
        Serial.println("ERROR: Wire.begin()");
        while (1);
    };

    if (!mlx.begin())
    {
        Serial.println("ERROR: mlx.begin() failed. Check wiring and I2C address (default 0x5A).");
        while (1);
    };

    Serial.println("MLX90614 ready.");
};

void loop()
{
    float obj = mlx.readObjectTemp();
    float amb = mlx.readAmbientTemp();

    if (isnan(obj) || isnan(amb))
    {
        Serial.println("Read error!");
    } else {
        Serial.printf("Object: %0.2f C\t\tAmbient: %0.2f C\n", obj, amb);
    };

    delay(1000);
};
