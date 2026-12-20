#pragma once
#include "Arduino.h"
#define WIFI_AP 2
struct WiFiClass{void mode(int); bool softAP(const char*,const char*); IPAddress softAPIP(); uint8_t softAPgetStationNum();};
extern WiFiClass WiFi;
