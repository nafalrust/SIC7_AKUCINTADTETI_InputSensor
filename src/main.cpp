#include <Arduino.h>
#include "Sensor.h"
#include "DashManager.h"

#define DHT_PIN 4
#define PIR_PIN 25
#define LDR_PIN 34
#define SERIES_RESISTOR 10000.0
#define VCC_VOLTAGE 3.3

Sensor* sensor;
DashManager* dashboard;

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    sensor = new Sensor(DHT_PIN, PIR_PIN, LDR_PIN, SERIES_RESISTOR, VCC_VOLTAGE);
    sensor->begin();
    sensor->calibratePIR();
    
    dashboard = new DashManager(sensor);
    dashboard->begin();
}

void loop() {
    sensor->update();
    dashboard->displayDashboard();
    delay(2000);
}
