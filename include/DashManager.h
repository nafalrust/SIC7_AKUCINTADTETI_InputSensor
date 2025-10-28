/*
 * DashManager.h
 * Class untuk mengatur tampilan dashboard di Serial Monitor
 * - Format output dengan timestamp
 * - Kategorisasi status sensor (Normal/High/Low, lighting conditions)
 * - Logic untuk menentukan kondisi lingkungan
 */

#ifndef DASHMANAGER_H
#define DASHMANAGER_H

#include <Arduino.h>
#include "Sensor.h"

// Enum untuk kategori lighting
enum LightingCondition {
    VERY_DARK,
    DARK,
    DIM,
    MODERATE,
    BRIGHT,
    VERY_BRIGHT
};

// Enum untuk kategori temperature
enum TemperatureCondition {
    VERY_COLD,
    COLD,
    COOL,
    NORMAL_TEMP,
    WARM,
    HOT,
    VERY_HOT
};

// Enum untuk kategori humidity
enum HumidityCondition {
    VERY_DRY,
    DRY,
    NORMAL_HUMIDITY,
    HUMID,
    VERY_HUMID
};

class DashManager {
private:
    Sensor* sensor;
    unsigned long startTime;
    bool headerPrinted;
    
    // Private methods untuk kategorisasi
    LightingCondition categorizeLighting(float lightPercentage);
    TemperatureCondition categorizeTemperature(float temperature);
    HumidityCondition categorizeHumidity(float humidity);
    
    // Helper methods
    String getLightingString(LightingCondition condition);
    String getTemperatureString(TemperatureCondition condition);
    String getHumidityString(HumidityCondition condition);
    String getTimestamp();
    
public:
    // Constructor
    DashManager(Sensor* sensor);
    
    // Initialization
    void begin();
    
    // Display dashboard
    void displayDashboard();
    
    // Display header (dipanggil sekali di awal)
    void displayHeader();
};

// Implementation

DashManager::DashManager(Sensor* sensor) 
    : sensor(sensor), startTime(0), headerPrinted(false) {
}

void DashManager::begin() {
    startTime = millis();
}

String DashManager::getTimestamp() {
    unsigned long elapsedTime = millis() - startTime;
    unsigned long seconds = (elapsedTime / 1000) % 60;
    unsigned long minutes = (elapsedTime / (1000 * 60)) % 60;
    unsigned long hours = (elapsedTime / (1000 * 60 * 60)) % 24;
    
    char timestamp[9];
    sprintf(timestamp, "%02lu:%02lu:%02lu", hours, minutes, seconds);
    return String(timestamp);
}

LightingCondition DashManager::categorizeLighting(float lightPercentage) {
    if (lightPercentage >= 90) return VERY_BRIGHT;
    else if (lightPercentage >= 70) return BRIGHT;
    else if (lightPercentage >= 50) return MODERATE;
    else if (lightPercentage >= 30) return DIM;
    else if (lightPercentage >= 10) return DARK;
    else return VERY_DARK;
}

TemperatureCondition DashManager::categorizeTemperature(float temperature) {
    if (temperature < 10) return VERY_COLD;
    else if (temperature < 18) return COLD;
    else if (temperature < 22) return COOL;
    else if (temperature < 28) return NORMAL_TEMP;
    else if (temperature < 32) return WARM;
    else if (temperature < 36) return HOT;
    else return VERY_HOT;
}

HumidityCondition DashManager::categorizeHumidity(float humidity) {
    if (humidity < 30) return VERY_DRY;
    else if (humidity < 40) return DRY;
    else if (humidity < 60) return NORMAL_HUMIDITY;
    else if (humidity < 70) return HUMID;
    else return VERY_HUMID;
}

String DashManager::getLightingString(LightingCondition condition) {
    switch (condition) {
        case VERY_BRIGHT: return "Very Bright";
        case BRIGHT: return "Bright";
        case MODERATE: return "Moderate Lighting";
        case DIM: return "Dim Lighting";
        case DARK: return "Dark";
        case VERY_DARK: return "Very Dark";
        default: return "Unknown";
    }
}

String DashManager::getTemperatureString(TemperatureCondition condition) {
    switch (condition) {
        case VERY_COLD: return "Very Cold";
        case COLD: return "Cold";
        case COOL: return "Cool";
        case NORMAL_TEMP: return "Normal";
        case WARM: return "Warm";
        case HOT: return "Hot";
        case VERY_HOT: return "Very Hot";
        default: return "Unknown";
    }
}

String DashManager::getHumidityString(HumidityCondition condition) {
    switch (condition) {
        case VERY_DRY: return "Very Dry";
        case DRY: return "Dry";
        case NORMAL_HUMIDITY: return "Normal";
        case HUMID: return "Humid";
        case VERY_HUMID: return "Very Humid";
        default: return "Unknown";
    }
}

void DashManager::displayHeader() {
    if (!headerPrinted) {
        Serial.println("\n=== Multi-Sensor Dashboard ===\n");
        headerPrinted = true;
    }
}

void DashManager::displayDashboard() {
    // Ambil data dari sensor
    SensorData data = sensor->getData();
    
    // Display header jika belum
    if (!headerPrinted) {
        displayHeader();
    }
    
    // Timestamp
    String timestamp = getTimestamp();
    Serial.println("[" + timestamp + "] Environmental Status");
    
    // Light status
    LightingCondition lightCond = categorizeLighting(data.lightPercentage);
    String lightCondStr = getLightingString(lightCond);
    Serial.printf("Light: %.0f%% (%s)\n", data.lightPercentage, lightCondStr.c_str());
    
    // Motion status
    int motionValue = data.motionDetected ? 1 : 0;
    String motionStr = data.motionDetected ? "Motion Detected" : "No Motion";
    Serial.printf("Motion: %d (%s)\n", motionValue, motionStr.c_str());
    
    // Temperature status
    if (data.dhtValid) {
        TemperatureCondition tempCond = categorizeTemperature(data.temperature);
        String tempCondStr = getTemperatureString(tempCond);
        Serial.printf("Temp: %.1f°C (%s)\n", data.temperature, tempCondStr.c_str());
        
        // Humidity status
        HumidityCondition humCond = categorizeHumidity(data.humidity);
        String humCondStr = getHumidityString(humCond);
        Serial.printf("Humidity: %.1f%% (%s)\n", data.humidity, humCondStr.c_str());
    } else {
        Serial.println("Temp: N/A (Sensor Error)");
        Serial.println("Humidity: N/A (Sensor Error)");
    }
    
    Serial.println("\n---\n");
}

#endif // DASHMANAGER_H
