#pragma once
#include "Arduino.h"
struct TwoWire{void begin(); void begin(int,int); void beginTransmission(int); size_t write(uint8_t); uint8_t endTransmission(); uint8_t requestFrom(int,uint8_t); int read(); void setClock(uint32_t);};
extern TwoWire Wire;
