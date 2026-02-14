#include "MPU6500_I2C.h"

MPU6500_I2C::MPU6500_I2C(TwoWire &wirePort, uint8_t address) {
    _wire = &wirePort;
    _address = address;
}

bool MPU6500_I2C::begin(uint8_t sda, uint8_t scl, uint32_t frequency) {
    _wire->begin(sda, scl);
    _wire->setClock(frequency);

    writeRegister(MPU6500_PWR_MGMT_1, 0x00);
    delay(100);

    return testConnection();
}

bool MPU6500_I2C::testConnection() {
    return (readRegister(MPU6500_WHO_AM_I) == 0x70);
}

void MPU6500_I2C::writeRegister(uint8_t reg, uint8_t value) {
    _wire->beginTransmission(_address);
    _wire->write(reg);
    _wire->write(value);
    _wire->endTransmission();
}

uint8_t MPU6500_I2C::readRegister(uint8_t reg) {
    _wire->beginTransmission(_address);
    _wire->write(reg);
    _wire->endTransmission(false);
    _wire->requestFrom(_address, (uint8_t)1);

    if (_wire->available()) {
        return _wire->read();
    }
    return 0;
}

void MPU6500_I2C::readBytes(uint8_t reg, uint8_t count, uint8_t *dest) {
    _wire->beginTransmission(_address);
    _wire->write(reg);
    _wire->endTransmission(false);
    _wire->requestFrom(_address, count);

    for (uint8_t i = 0; i < count && _wire->available(); i++) {
        dest[i] = _wire->read();
    }
}

void MPU6500_I2C::readAccelRaw(int16_t &x, int16_t &y, int16_t &z) {
    uint8_t buffer[6];
    readBytes(MPU6500_ACCEL_XOUT_H, 6, buffer);

    x = (buffer[0] << 8) | buffer[1];
    y = (buffer[2] << 8) | buffer[3];
    z = (buffer[4] << 8) | buffer[5];
}

void MPU6500_I2C::readGyroRaw(int16_t &x, int16_t &y, int16_t &z) {
    uint8_t buffer[6];
    readBytes(MPU6500_GYRO_XOUT_H, 6, buffer);

    x = (buffer[0] << 8) | buffer[1];
    y = (buffer[2] << 8) | buffer[3];
    z = (buffer[4] << 8) | buffer[5];
}

int16_t MPU6500_I2C::readTempRaw() {
    uint8_t buffer[2];
    readBytes(MPU6500_TEMP_OUT_H, 2, buffer);

    return (buffer[0] << 8) | buffer[1];
}

float MPU6500_I2C::readTempC() {
    int16_t raw = readTempRaw();
    return (raw / 333.87) + 21.0;
}

