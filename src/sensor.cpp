#include "sensor.h"

Adafruit_BME280 bme;
TwoWire sensorWire = TwoWire(0);

bool initSensor() {
    pinMode(SENSOR_PWR, OUTPUT);
    digitalWrite(SENSOR_PWR, HIGH);
    delay(10);

    sensorWire.begin(I2C_SDA, I2C_SCL);

    bool status = bme.begin(0x76, &sensorWire);
    return status;
}

float readTemperature() {
    return bme.readTemperature();
}

float readHumidity() {
    return bme.readHumidity();
}

void shutdownSensor() {
    digitalWrite(SENSOR_PWR, LOW);
}