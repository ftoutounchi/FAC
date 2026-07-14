#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>

struct SystemConfig {
    String wifi_ssid;
    String wifi_pass;
    float load_speed;
    float unload_speed;
    float change_speed;
    float distance_switcher_to_switch;
    float distance_switch_to_extruder;
    uint8_t stall_threshold;
    uint16_t current_ma;
};

class ConfigManager {
private:
    SystemConfig _config;
    const char* _filePath;
    bool _isInitialized;

public:
    ConfigManager(const char* filePath = "/config.json");
    bool begin();
    bool load();
    bool save();
    SystemConfig& getConfig();
    void updateConfig(const JsonDocument& doc);
};