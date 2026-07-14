#include "MotorController.h"

#define R_SENSE 0.11f

MotorController::MotorController(uint8_t stepPin, uint8_t dirPin, HardwareSerial* serial, float address, float stepsPerMm)
    : _stepPin(stepPin), _dirPin(dirPin), _stepsPerMm(stepsPerMm), _serial(serial), _driverAddress(address),
      _stepsRemaining(0), _lastStepTime(0), _stepIntervalUs(0), _currentDir(true) {
    _driver = new TMC2209Stepper(serial, R_SENSE, address);
}

MotorController::~MotorController() {
    delete _driver;
}

void MotorController::begin(uint16_t currentMa, uint8_t stallThreshold) {
    pinMode(_stepPin, OUTPUT);
    pinMode(_dirPin, OUTPUT);
    digitalWrite(_stepPin, LOW);

    _driver->begin();
    _driver->toff(4);
    _driver->blank_time(24);
    _driver->rms_current(currentMa);
    _driver->microsteps(16);
    _driver->TCOOLTHRS(0xFFFFF); // Enable StallGuard
    _driver->SGTHRS(stallThreshold);
}

void MotorController::moveMmAsync(float distance, float speedMmSec) {
    _currentDir = (distance >= 0);
    digitalWrite(_dirPin, _currentDir);

    _stepsRemaining = abs(distance) * _stepsPerMm;
    if (_stepsRemaining > 0) {
        _stepIntervalUs = (1000000.0 / (speedMmSec * _stepsPerMm)) / 2;
        _lastStepTime = micros();
    }
}

bool MotorController::isMoving() const {
    return _stepsRemaining > 0;
}

void MotorController::run() {
    if (_stepsRemaining == 0) return;

    unsigned long currentMicros = micros();
    if (currentMicros - _lastStepTime >= _stepIntervalUs) {
        _lastStepTime = currentMicros;
        digitalWrite(_stepPin, !digitalRead(_stepPin));
        
        if (digitalRead(_stepPin) == LOW) {
            _stepsRemaining--;
        }
    }
}

uint16_t MotorController::getLoad() {
    return _driver->SG_RESULT();
}

void MotorController::stop() {
    _stepsRemaining = 0;
    digitalWrite(_stepPin, LOW);
}