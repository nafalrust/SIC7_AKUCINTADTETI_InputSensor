#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>
#include <DHT.h>

struct SensorData {
    float temperature;
    float humidity;
    bool motionDetected;
    int lightRaw;
    float lightVoltage;
    float ldrResistance;
    float lightPercentage;
    bool dhtValid;
};

class Sensor {
private:
    const uint8_t dhtPin;
    const uint8_t pirPin;
    const uint8_t ldrPin;
    
    DHT* dht;
    unsigned long lastDHTRead;
    const unsigned long DHT_READ_INTERVAL = 2000;
    
    bool pirCalibrated;
    const unsigned long PIR_CALIBRATION_TIME = 30000;
    
    const float seriesResistor;
    const float vccVoltage;
    
    SensorData currentData;
    
    void readDHT();
    void readPIR();
    void readLDR();
    
public:
    Sensor(uint8_t dhtPin, uint8_t pirPin, uint8_t ldrPin, 
           float seriesResistor = 10000.0, float vccVoltage = 3.3);
    ~Sensor();
    
    void begin();
    void calibratePIR();
    void update();
    
    SensorData getData() const;
    float getTemperature() const { return currentData.temperature; }
    float getHumidity() const { return currentData.humidity; }
    bool isMotionDetected() const { return currentData.motionDetected; }
    float getLightPercentage() const { return currentData.lightPercentage; }
    int getLightRaw() const { return currentData.lightRaw; }
    float getLDRResistance() const { return currentData.ldrResistance; }
    bool isDHTValid() const { return currentData.dhtValid; }
    bool isPIRCalibrated() const { return pirCalibrated; }
};

Sensor::Sensor(uint8_t dhtPin, uint8_t pirPin, uint8_t ldrPin, 
               float seriesResistor, float vccVoltage)
    : dhtPin(dhtPin), pirPin(pirPin), ldrPin(ldrPin),
      seriesResistor(seriesResistor), vccVoltage(vccVoltage),
      lastDHTRead(0), pirCalibrated(false) {
    
    dht = new DHT(dhtPin, DHT11);
    
    currentData.temperature = 0;
    currentData.humidity = 0;
    currentData.motionDetected = false;
    currentData.lightRaw = 0;
    currentData.lightVoltage = 0;
    currentData.ldrResistance = 0;
    currentData.lightPercentage = 0;
    currentData.dhtValid = false;
}

Sensor::~Sensor() {
    delete dht;
}

void Sensor::begin() {
    dht->begin();
    pinMode(pirPin, INPUT);
    pinMode(ldrPin, INPUT);
    analogSetAttenuation(ADC_11db);
}

void Sensor::calibratePIR() {
    unsigned long startTime = millis();
    
    while (millis() - startTime < PIR_CALIBRATION_TIME) {
        delay(1000);
    }
    
    pirCalibrated = true;
}

void Sensor::readDHT() {
    unsigned long currentTime = millis();
    
    if (currentTime - lastDHTRead >= DHT_READ_INTERVAL) {
        float temp = dht->readTemperature();
        float hum = dht->readHumidity();
        
        if (isnan(temp) || isnan(hum)) {
            currentData.dhtValid = false;
        } else {
            currentData.temperature = temp;
            currentData.humidity = hum;
            currentData.dhtValid = true;
        }
        
        lastDHTRead = currentTime;
    }
}

void Sensor::readPIR() {
    currentData.motionDetected = digitalRead(pirPin) == HIGH;
}

void Sensor::readLDR() {
    currentData.lightRaw = analogRead(ldrPin);
    currentData.lightVoltage = (currentData.lightRaw / 4095.0) * vccVoltage;
    
    if (currentData.lightVoltage > 0.01) {
        currentData.ldrResistance = seriesResistor * (vccVoltage - currentData.lightVoltage) / currentData.lightVoltage;
    } else {
        currentData.ldrResistance = 0;
    }
    
    if (currentData.ldrResistance > 0) {
        currentData.lightPercentage = 100.0 - ((log10(currentData.ldrResistance) - 3.0) / (5.0 - 3.0) * 100.0);
        currentData.lightPercentage = constrain(currentData.lightPercentage, 0, 100);
    } else {
        currentData.lightPercentage = 0;
    }
}

void Sensor::update() {
    readDHT();
    readPIR();
    readLDR();
}

SensorData Sensor::getData() const {
    return currentData;
}

#endif
