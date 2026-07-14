#pragma once
#include "MotorController.h"
#include "SensorInterface.h"
#include "ConfigManager.h"

enum class FACState {
    IDLE,
    CHANGING_CHANNEL,
    LOADING_TO_SWITCH,
    LOADING_TO_EXTRUDER,
    UNLOADING,
    ERROR_RECOVERY,
    FATAL_STALL
};

class FilamentManager {
private:
    MotorController& _changer;
    MotorController& _loader;
    SensorInterface& _sensor;
    ConfigManager& _configMgr;
    
    FACState _state;
    uint8_t _currentChannel;
    float _trackedDistance;
    unsigned long _recoveryTimer;
    uint8_t _retryAttempts;

public:
    FilamentManager(MotorController& changer, MotorController& loader, SensorInterface& sensor, ConfigManager& config);
    
    void begin();
    void update(); // Must be ran continuously in the main thread loop
    
    // Asynchronous Execution APIs
    bool selectChannel(uint8_t channel);
    bool startLoad();
    bool startUnload();
    
    FACState getState() const;
    uint8_t getChannel() const;
};