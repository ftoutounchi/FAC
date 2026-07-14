#include "ConfigManager.h"
#include <LittleFS.h>

ConfigManager::ConfigManager(const char* filePath) 
    : _filePath(filePath), _isInitialized(false) {}

bool ConfigManager::begin() {
    if (!LittleFS.begin(true)) {
        Serial.println("[Config] Error: LittleFS mount failed.");
        return false;
    }
    _isInitialized = true;
    return load();
}

bool ConfigManager::load() {
    if (!_isInitialized) return false;
    if (!LittleFS.exists(_filePath)) {
        Serial.println("[Config] Configuration file missing. Creating default profile.");
        _config = {"FAC_Local", "12345678", 1200.0, 1500.0, 800.0, 150.0, 450.0, 60, 800};
        return save();
    }

    File file = LittleFS.open(_filePath, "r");
    if (!file) return false;

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, file);
    file.close();

    if (error) {
        Serial.println("[Config] Error: Critical JSON parsing failure.");
        return false;
    }

    _config.wifi_ssid = doc["wifi_ssid"] | "FAC_Local";
    _config.wifi_pass = doc["wifi_pass"] | "12345678";
    _config.load_speed = doc["load_speed"] | 1200.0;
    _config.unload_speed = doc["unload_speed"] | 1500.0;
    _config.change_speed = doc["change_speed"] | 800.0;
    _config.distance_switcher_to_switch = doc["distance_switcher_to_switch"] | 150.0;
    _config.distance_switch_to_extruder = doc["distance_switch_to_extruder"] | 450.0;
    _config.stall_threshold = doc["stall_threshold"] | 60;
    _config.current_ma = doc["current_ma"] | 800;

    return true;
}

bool ConfigManager::save() {
    if (!_isInitialized) return false;
    File file = LittleFS.open(_filePath, "w");
    if (!file) return false;

    JsonDocument doc;
    doc["wifi_ssid"] = _config.wifi_ssid;
    doc["wifi_pass"] = _config.wifi_pass;
    doc["load_speed"] = _config.load_speed;
    doc["unload_speed"] = _config.unload_speed;
    doc["change_speed"] = _config.change_speed;
    doc["distance_switcher_to_switch"] = _config.distance_switcher_to_switch;
    doc["distance_switch_to_extruder"] = _config.distance_switch_to_extruder;
    doc["stall_threshold"] = _config.stall_threshold;
    doc["current_ma"] = _config.current_ma;

    serializeJson(doc, file);
    file.close();
    return true;
}

SystemConfig& ConfigManager::getConfig() {
    return _config;
}

void ConfigManager::updateConfig(const JsonDocument& doc) {
    if (doc.containsKey("load_speed")) _config.load_speed = doc["load_speed"];
    if (doc.containsKey("unload_speed")) _config.unload_speed = doc["unload_speed"];
    if (doc.containsKey("change_speed")) _config.change_speed = doc["change_speed"];
    if (doc.containsKey("distance_switcher_to_switch")) _config.distance_switcher_to_switch = doc["distance_switcher_to_switch"];
    if (doc.containsKey("distance_switch_to_extruder")) _config.distance_switch_to_extruder = doc["distance_switch_to_extruder"];
    if (doc.containsKey("stall_threshold")) _config.stall_threshold = doc["stall_threshold"];
    if (doc.containsKey("current_ma")) _config.current_ma = doc["current_ma"];
    save();
}