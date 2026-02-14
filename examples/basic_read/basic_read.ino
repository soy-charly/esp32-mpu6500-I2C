#include <MPU6500_I2C.h>

MPU6500_I2C mpu;

void setup() {
    Serial.begin(115200);

    if (!mpu.begin(21, 22)) {
        Serial.println("MPU6500 no detectado");
        while (1);
    }

    Serial.println("MPU6500 listo");
}

void loop() {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;

    mpu.readAccelRaw(ax, ay, az);
    mpu.readGyroRaw(gx, gy, gz);

    Serial.print("Accel: ");
    Serial.print(ax); Serial.print(" ");
    Serial.print(ay); Serial.print(" ");
    Serial.println(az);

    Serial.print("Gyro: ");
    Serial.print(gx); Serial.print(" ");
    Serial.print(gy); Serial.print(" ");
    Serial.println(gz);

    Serial.print("Temp: ");
    Serial.println(mpu.readTempC());

    delay(500);
}

