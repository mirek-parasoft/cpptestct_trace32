#include <stdint.h>
#include <stdlib.h>  
#include <string.h>  
#include <errno.h>
#include <limits.h>

volatile uint16_t SENSOR_DATA = 0;
volatile uint16_t MOTOR_SPEED = 0;

volatile uint16_t SENSOR_HIGH_THRESHOLD = 500;
volatile uint16_t SENSOR_LOW_THRESHOLD = 100;
volatile uint16_t DEFAULT_VALUE = 10;
volatile uint16_t MULTIPLIER = 3;


uint16_t readSensor()
{
    return SENSOR_DATA; 
}

void setMotorSpeed(const uint16_t speed)
{
    MOTOR_SPEED = speed;
}

bool canStartMotor(const bool startRequested, const bool guardClosed, const bool faultActive)
{
    if (startRequested && guardClosed && !faultActive) {
        return true;
    }
    return false;
}

int computeControl(const int sensor, const int divisor)
{
    int value = 0;
    if (sensor > SENSOR_HIGH_THRESHOLD) {
        value = (divisor != 0) ? sensor / divisor : DEFAULT_VALUE;
    } else if (sensor > SENSOR_LOW_THRESHOLD) {
        value = sensor * MULTIPLIER;
    } else {
        value = DEFAULT_VALUE;
    }
    return value;
}

int processCommand(const char* const cmd, const char* const arg)
{
    if (strcmp(cmd, "SET") == 0) {
        char* end = nullptr;
        errno = 0;
        const long parsed = strtol(arg, &end, 10);
        if ((errno == ERANGE) || (end == arg) || (*end != '\0') || // parasoft-cov-suppress MCDC "ARM long/int ranges match: parsed < INT_MIN and parsed > INT_MAX are unreachable; ERANGE and invalid-input outcomes are tested."
            (parsed < INT_MIN) || (parsed > INT_MAX)) {
            return -1;
        }
        const int val = static_cast<int>(parsed);
        setMotorSpeed((uint16_t)val);
        return val;
    }

    if (strcmp(cmd, "READ") == 0) {
        return readSensor();
    }
    return -1; 
}

int processor(const char* const cmd, const char* const arg)
{
    const uint16_t sensor = readSensor();
    const int control = computeControl(sensor, 0);
    return processCommand(cmd, arg) + control;
}

uint16_t computeStartupSpeed(const bool usePreset, const uint16_t presetSpeed)
{
    uint16_t startupSpeed = 0;
    if (usePreset) {
        startupSpeed = presetSpeed;
    }
    return startupSpeed;
}
