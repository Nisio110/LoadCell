#ifndef CONSTANTS_H
#define CONSTANTS_H
#include <Arduino.h>

constexpr bool PLOT = true;

constexpr int CALIBRATION_WEIGHT = 501;
constexpr int RUN_TIME_MS = 5000;
constexpr int START_DELAY_MS = 2000;

// baud rate is b/s, t_per is in ms, hence * 1000
constexpr double MONITOR_TPER_MS = 2000;
constexpr unsigned long BAUD_RATE = 2e6; // equivalent to bits/s in this case
const double PLOT_TPER_MS = round(1000/(BAUD_RATE));

float gPerDU = 1.063849; 
// default value, adjustable via calibration

constexpr int adcPin = A1;
constexpr int zeroPin = 2;
constexpr int calibrationPin = 3;

constexpr float mVPerDU = 4.888; // mV/DU
constexpr int weightLimitGrams = 974;
constexpr int debounceMs = 50; // button debounce time

#endif
