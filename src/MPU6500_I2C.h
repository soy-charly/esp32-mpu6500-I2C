#ifndef MPU6500_I2C_H
#define MPU6500_I2C_H

#include <Arduino.h>
#include <Wire.h>

#define MPU6500_DEFAULT_ADDRESS 0x68
#define MPU6500_WHO_AM_I 0x75
#define MPU6500_PWR_MGMT_1 0x6B

#define MPU6500_ACCEL_XOUT_H 0x3B
#define MPU6500_GYRO_XOUT_H  0x43
#define MPU6500_TEMP_OUT_H   0x41

class MPU6500_I2C {
public:
    MPU6500_I2C(TwoWire &wirePort = Wire, uint8_t address = MPU6500_DEFAULT_ADDRESS);

    bool begin(uint8_t sda = 21, uint8_t scl = 22, uint32_t frequency = 400000);

    bool testConnection();

    void readAccelRaw(int16_t &x, int16_t &y, int16_t &z);
    void readGyroRaw(int16_t &x, int16_t &y, int16_t &z);
    int16_t readTempRaw();

    float readTempC();

private:
    TwoWire *_wire;
    uint8_t _address;

    void writeRegister(uint8_t reg, uint8_t value);
    uint8_t readRegister(uint8_t reg);
    void readBytes(uint8_t reg, uint8_t count, uint8_t *dest);
};

#endif

