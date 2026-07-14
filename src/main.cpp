#include <Arduino.h>
#include <WiFi.h>
#include "ConfigManager.h"
#include "MotorController.h"
#include "SensorInterface.h"
#include "FilamentManager.h"
#include "FAC_WebServer.h"

// Hardware Configuration Pin mappings (ESP32-C3 Zero specific)
#define CHANGER_STEP_PIN  0
#define CHANGER_DIR_PIN   1
#define LOADER_STEP_PIN   3
#define LOADER_DIR_PIN    4
#define FILAMENT_SW_PIN   10

// System Interfaces
ConfigManager configMgr;
HardwareSerial TMC_Serial(1); // Pin 20 and 21 on ESP32-C3-Zero

MotorController changer(CHANGER_STEP_PIN, CHANGER_DIR_PIN, &TMC_Serial, 0.0);
MotorController loader(LOADER_STEP_PIN, LOADER_DIR_PIN, &TMC_Serial, 1.0);
SensorInterface presenceSensor(FILAMENT_SW_PIN);

FilamentManager manager(changer, loader, presenceSensor, configMgr);
FAC_WebServer webUI(configMgr, manager);

void setup() {
    Serial.begin(115200);
    TMC_Serial.begin(115200, SERIAL_8N1, 20, 21); // Initialize dedicated driver serial

    if (!configMgr.begin()) {
        Serial.println("[Main] Critical system configuration initialization failed!");
    }

    SystemConfig& cfg = configMgr.get();

    // Initialize Motor units
    changer.begin(cfg.current_ma, cfg.stall_threshold);
    loader.begin(cfg.current_ma, cfg.stall_threshold);
    presenceSensor.begin();
    manager.begin();

    // Set up local Wifi Host Point
    WiFi.softAP(cfg.wifi_ssid.c_str(), cfg.wifi_pass.c_str());
    Serial.print("[Wifi] AP Broadcaster active. Control Dashboard IP: ");
    Serial.println(WiFi.softAPIP());

    webUI.begin();
}

void loop() {
    // Continuously check web clients and system processes in loop.
    // Highly efficient asynchronous updates preserve CPU performance.
    webUI.handle();
    manager.update();
}