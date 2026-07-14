#pragma once
#include <Arduino.h>
#include <TMCStepper.h>

class MotorController {
private:
    uint8_t _stepPin;
    uint8_t _dirPin;
    float _stepsPerMm;
    TMC2209Stepper* _driver;
    HardwareSerial* _serial;
    float _driverAddress;

public:
    MotorController(uint8_t stepPin, uint8_t dirPin, HardwareSerial* serial, float address, float stepsPerMm = 80.0);
    ~MotorController();
    void begin(uint16_t currentMa, uint8_t stallThreshold);
    void moveMmAsync(float distance, float speedMmSec);
    bool isMoving() const;
    void run(); // Process non-blocking steps
    uint16_t getLoad();
    void stop();

private:
    unsigned long _lastStepTime;
    unsigned long _stepIntervalUs;
    uint32_t _stepsRemaining;
    bool _currentDir;
};