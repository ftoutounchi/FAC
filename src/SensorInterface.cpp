#include "SensorInterface.h"

SensorInterface::SensorInterface(uint8_t pin) 
    : _pin(pin), _lastState(HIGH), _debouncedState(HIGH), _lastDebounceTime(0) {}

void SensorInterface::begin() {
    pinMode(_pin, INPUT_PULLUP);
    _debouncedState = digitalRead(_pin);
    _lastState = _debouncedState;
}

void SensorInterface::update() {
    bool reading = digitalRead(_pin);
    if (reading != _lastState) {
        _lastDebounceTime = millis();
    }

    if ((millis() - _lastDebounceTime) > _debounceDelayMs) {
        if (reading != _debouncedState) {
            _debouncedState = reading;
        }
    }
    _lastState = reading;
}

bool SensorInterface::isFilamentPresent() const {
    return _debouncedState == LOW; // Low-level state indicates connection closed to ground
}