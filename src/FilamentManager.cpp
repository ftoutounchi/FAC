#include "FilamentManager.h"

FilamentManager::FilamentManager(MotorController& changer, MotorController& loader, SensorInterface& sensor, ConfigManager& config)
    : _changer(changer), _loader(loader), _sensor(sensor), _configMgr(config),
      _state(FACState::IDLE), _currentChannel(1), _trackedDistance(0.0), _recoveryTimer(0), _retryAttempts(0) {}

void FilamentManager::begin() {
    _state = FACState::IDLE;
}

FACState FilamentManager::getState() const { return _state; }
uint8_t FilamentManager::getChannel() const { return _currentChannel; }

bool FilamentManager::selectChannel(uint8_t channel) {
    if (_state != FACState::IDLE || channel < 1 || channel > 4) return false;
    
    _state = FACState::CHANGING_CHANNEL;
    float stepDelta = (channel - _currentChannel) * 20.0; // Distance logic for mechanical switcher ports
    _changer.moveMmAsync(stepDelta, _configMgr.getConfig().change_speed);
    _currentChannel = channel;
    return true;
}

bool FilamentManager::startLoad() {
    if (_state != FACState::IDLE) return false;
    _state = FACState::LOADING_TO_SWITCH;
    _trackedDistance = 0.0;
    _retryAttempts = 0;
    return true;
}

bool FilamentManager::startUnload() {
    if (_state != FACState::IDLE) return false;
    _state = FACState::UNLOADING;
    SystemConfig& cfg = _configMgr.getConfig();
    float pullDistance = cfg.distance_switch_to_extruder + cfg.distance_switcher_to_switch + 30.0;
    _loader.moveMmAsync(-pullDistance, cfg.unload_speed);
    return true;
}

void FilamentManager::update() {
    _sensor.update();
    _changer.run();
    _loader.run();

    switch (_state) {
        case FACState::CHANGING_CHANNEL:
            if (!_changer.isMoving()) {
                _state = FACState::IDLE;
            }
            break;

        case FACState::LOADING_TO_SWITCH: {
            SystemConfig& cfg = _configMgr.getConfig();
            if (!_loader.isMoving()) {
                if (_sensor.isFilamentPresent()) {
                    _state = FACState::LOADING_TO_EXTRUDER;
                    _loader.moveMmAsync(cfg.distance_switch_to_extruder, cfg.load_speed);
                } else {
                    _loader.moveMmAsync(2.0, cfg.load_speed);
                    _trackedDistance += 2.0;

                    if (_trackedDistance >= cfg.distance_switcher_to_switch) {
                        Serial.println("[FAC] Switch timeout: Filament missed.");
                        _state = FACState::FATAL_STALL;
                    }
                }
            }

            // Real-time dynamic block validation
            if (_loader.getLoad() < 25) { 
                Serial.println("[FAC] Obstruction localized on pre-switch path!");
                _loader.stop();
                _state = FACState::ERROR_RECOVERY;
                _loader.moveMmAsync(-40.0, cfg.unload_speed); // Auto retract path clearing
            }
            break;
        }

        case FACState::LOADING_TO_EXTRUDER:
            if (!_loader.isMoving()) {
                _state = FACState::IDLE;
                Serial.println("[FAC] Filament fully loaded to hotend.");
            }
            break;

        case FACState::UNLOADING:
            if (!_loader.isMoving()) {
                _state = FACState::IDLE;
                Serial.println("[FAC] Filament clean pull complete.");
            }
            break;

        case FACState::ERROR_RECOVERY:
            if (!_loader.isMoving()) {
                if (_retryAttempts < 1) {
                    _retryAttempts++;
                    _trackedDistance = 0.0;
                    _state = FACState::LOADING_TO_SWITCH; // Try loading again
                } else {
                    _state = FACState::FATAL_STALL;
                }
            }
            break;

        case FACState::IDLE:
        case FACState::FATAL_STALL:
        default:
            break;
    }
}