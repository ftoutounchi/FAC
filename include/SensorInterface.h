#pragma once
#include <Arduino.h>

class SensorInterface {
private:
    uint8_t _pin;
    bool _lastState;
    bool _debouncedState;
    unsigned long _lastDebounceTime;
    const unsigned long _debounceDelayMs = 20;

public:
    SensorInterface(uint8_t pin);
    void begin();
    void update(); // Evaluates and debounces physical logic
    bool isFilamentPresent() const;
};