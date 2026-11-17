#ifndef CONSTANTS_H
#define CONSTANTS_H
#include <Arduino.h>

constexpr bool PLOT = true;

constexpr int CALIBRATION_WEIGHT = 496;
constexpr int RUN_TIME_MS = 10000;
constexpr int START_DELAY_MS = 5000;


float gPerDU = 1.063849; 
// default value, adjustable via calibration

constexpr int adcPin = A1;
constexpr int zeroPin = 2;
constexpr int calibrationPin = 3;

constexpr float mVPerDU = 4.888; // mV/DU
constexpr int weightLimitGrams = 974;
constexpr int debounceMs = 50; // button debounce time

#endif
