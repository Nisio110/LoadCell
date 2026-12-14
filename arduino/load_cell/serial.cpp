#include "serial.h"

void printReading(String name, int value, String unit = ""){
  Serial.print(name);
  Serial.print(": ");
  Serial.print(value);
  Serial.print(unit);
}

void printButtonPressed(String name){
  Serial.print("[ INTERRUPT ] ");
  Serial.print(name);
  Serial.print(" button pressed");
  Serial.println();
}

void printError(String description){
  Serial.print("[ ERROR ] ");
  Serial.print(description);
  Serial.println();
}

void printInfo(String info){
    Serial.print("[ INFO ] ");
    Serial.print(info);
    Serial.println();
}

void printInfo(String info, int data, String unit){
    Serial.print("[ INFO ] ");
    Serial.print(info);
    Serial.print(data);
    Serial.print(unit);
    Serial.println();
}
