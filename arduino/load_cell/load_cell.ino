#include "serial.h"
#include "constants.h"


int offsetMassGrams{0};
int actualMassGrams{0};
int voltsmV{0};
int offsetDU{0};
int adcVal{0};
int freeMem{0};
int calibrationFactor{0};
int startupTimeMs{0};
int currentTimeMs{0};


bool zeroButtonPressed{0};
bool calibrationButtonPressed{0};
bool firstRun{0};
bool finishedRecording{0};


void serialMonitor(int period);
void serialPlotter(int period);
void zeroWeightISR();
void calibrationISR();

void serialMonitor(int period){
  int tMs = millis() - startupTimeMs;
  Serial.print(ANSI_PURPLE);
  Serial.print("[ READING ]  ");
  Serial.print(ANSI_RESET);

  printReading("Voltage", voltsmV, "mV");
  Serial.print(", ");

  printReading("ADC", adcVal, "");
  Serial.print(", ");

  printReading("Weight", offsetMassGrams, "g");
  Serial.println();

  while (tMs < PLOT_TPER_MS){
    tMs = millis() - startupTimeMs;
  }
}

void serialPlotter(int period){
  int tMs = millis() - startupTimeMs;
  
  Serial.print(offsetMassGrams);
  Serial.println();

  // more precise delay
  while (tMs < PLOT_TPER_MS){
    tMs = millis() - startupTimeMs;
  }
}


void zeroWeightISR(){
  offsetDU = -adcVal;
  zeroButtonPressed = true;
  delay(debounceMs);
}

void calibrationISR(){
  gPerDU = (float)CALIBRATION_WEIGHT/(adcVal+offsetDU);
  calibrationButtonPressed = true;
  delay(debounceMs);
}


void setup() {
  Serial.begin(BAUD_RATE);
  pinMode(zeroPin, INPUT_PULLUP);
  pinMode(calibrationPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(zeroPin), zeroWeightISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(calibrationPin), calibrationISR, FALLING);
  startupTimeMs = millis();
  firstRun = true;
}



void loop() {
  currentTimeMs = millis() - startupTimeMs;
  if (currentTimeMs < START_DELAY_MS){
    //printInfo("Recording data in ", round((START_DELAY_MS - currentTimeMs)/1000), " s");
  }
  else if (currentTimeMs < (START_DELAY_MS + RUN_TIME_MS))
  {
    if (firstRun){

      //printInfo("Data recording started");
      firstRun = false;
    }

    if (zeroButtonPressed){ 
      zeroButtonPressed = false;
      printButtonPressed("Zero"); 
    }

    else if (calibrationButtonPressed){ 
      printButtonPressed("Calibration");
      calibrationButtonPressed = false; 

      printInfo( "Calibrating - Reference weight: ", CALIBRATION_WEIGHT, "g"); }
    
    adcVal    = analogRead(adcPin);
    offsetMassGrams = round(gPerDU  * (adcVal + offsetDU));
    actualMassGrams = round(gPerDU * adcVal);
    voltsmV   = round(mVPerDU *  adcVal);

    if (actualMassGrams > weightLimitGrams)
      printError("Weight exceeds the limit!");
    else{
      PLOT ? serialPlotter(PLOT_TPER_MS) : serialMonitor(MONITOR_TPER_MS);
    }
  }
  else if (!finishedRecording){
    finishedRecording = true;
    //Serial.println();
    //printInfo("Finished recording data");
  }
  
}
