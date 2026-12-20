#pragma once
#include "Arduino.h"
struct VL53L1X{enum DistanceMode{Short,Medium,Long}; void setTimeout(int); bool init(); void setAddress(uint8_t); void setDistanceMode(DistanceMode); void setMeasurementTimingBudget(uint32_t); void startContinuous(int); uint16_t read();};
