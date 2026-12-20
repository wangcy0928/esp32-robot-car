#pragma once
#include "Arduino.h"
#include <functional>
struct WebServer{WebServer(int); void on(const char*,std::function<void()>); void send(int,const char*,const char*); void send(int,const char*,const String&); bool hasArg(const char*); String arg(const char*); void begin(); void handleClient();};
