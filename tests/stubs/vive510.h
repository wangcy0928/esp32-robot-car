#pragma once
#include "Arduino.h"
#define VIVE_NO_SIGNAL 0
#define VIVE_SYNC_ONLY 1
#define VIVE_RECEIVING 2
struct Vive510{Vive510(int); uint16_t xCoord(); uint16_t yCoord(); uint32_t sync(int); int status(); void begin();};
