#include "Arduino.h"
#include <Wire.h>
#include <VL53L1X.h>
#include <WiFi.h>
#include <WebServer.h>
#include "vive510.h"
#include "driver/mcpwm.h"
#include "driver/pcnt.h"
#include <cstdio>
#include <vector>
#include <cstdarg>
// ---- controllable fakes ----
unsigned long FAKE_MS=0; unsigned long millis(){return FAKE_MS;} unsigned long micros(){return FAKE_MS*1000;}
int SYNC_CALLS=0; unsigned long SYNC_BLOCK_MS=0;
void delay(unsigned long d){FAKE_MS+=d;} void yield(){}
long map(long x,long a,long b,long c,long d){return (x-a)*(d-c)/(b-a)+c;}
void pinMode(int,int){} void digitalWrite(int,int){} int digitalRead(int){return 0;}
int LAST_SERVO=-1; bool ledcAttach(int,int,int){return true;} void ledcWrite(int,int d){LAST_SERVO=d;}
HardwareSerial Serial; void HardwareSerial::begin(long){} template<class T>void HardwareSerial::print(T){} template<class T>void HardwareSerial::println(T){} void HardwareSerial::println(){} void HardwareSerial::printf(const char*,...){}
template void HardwareSerial::print<const char*>(const char*); 
TwoWire Wire; void TwoWire::begin(){} void TwoWire::begin(int,int){} void TwoWire::beginTransmission(int){} size_t TwoWire::write(uint8_t){return 1;} uint8_t TwoWire::endTransmission(){return 0;} uint8_t TwoWire::requestFrom(int,uint8_t){return 1;} int TwoWire::read(){return 1;} void TwoWire::setClock(uint32_t){}
std::vector<int> FRONT; size_t FI=0; int LEFT=150;
void VL53L1X::setTimeout(int){} bool VL53L1X::init(){return true;} void VL53L1X::setAddress(uint8_t){} void VL53L1X::setDistanceMode(DistanceMode){} void VL53L1X::setMeasurementTimingBudget(uint32_t){} void VL53L1X::startContinuous(int){}
extern VL53L1X tofFront; uint16_t VL53L1X::read(){ if(this==&tofFront) return FRONT[std::min(FI++,FRONT.size()-1)]; return LEFT;}
WiFiClass WiFi; void WiFiClass::mode(int){} bool WiFiClass::softAP(const char*,const char*){return true;} IPAddress WiFiClass::softAPIP(){return {};} uint8_t STATIONS=1; uint8_t WiFiClass::softAPgetStationNum(){return STATIONS;}
WebServer::WebServer(int){} void WebServer::on(const char*,std::function<void()>){} void WebServer::send(int,const char*,const char*){} void WebServer::send(int,const char*,const String&){} bool WebServer::hasArg(const char*){return false;} String WebServer::arg(const char*){return String();} void WebServer::begin(){} void WebServer::handleClient(){}
int VSTAT[2]={2,2}; uint16_t VX[2]={4000,4100}, VY[2]={3000,3000}; int VIVE_IDX=0;
Vive510::Vive510(int p){ } 
extern Vive510 viveL; int idx(Vive510*v){return v==&viveL?0:1;}
uint16_t Vive510::xCoord(){return VX[idx(this)];} uint16_t Vive510::yCoord(){return VY[idx(this)];}
uint32_t Vive510::sync(int r){SYNC_CALLS++; FAKE_MS+=(r+1)*1000/120; return VSTAT[idx(this)];} int Vive510::status(){return VSTAT[idx(this)];} void Vive510::begin(){}
int mcpwm_gpio_init(mcpwm_unit_t,mcpwm_io_signals_t,int){return 0;} int mcpwm_init(mcpwm_unit_t,mcpwm_timer_t,const mcpwm_config_t*){return 0;} int mcpwm_set_duty(mcpwm_unit_t,mcpwm_timer_t,mcpwm_generator_t,float){return 0;}
int pcnt_unit_config(const pcnt_config_t*){return 0;} int pcnt_set_filter_value(pcnt_unit_t,uint16_t){return 0;} int pcnt_filter_enable(pcnt_unit_t){return 0;} int pcnt_counter_clear(pcnt_unit_t){return 0;} int pcnt_counter_resume(pcnt_unit_t){return 0;} int pcnt_get_counter_value(pcnt_unit_t,int16_t*){return 0;}
#define setup fw_setup
#define loop fw_loop
#include SRC
#undef setup
#undef loop
#define CHECK(c,msg) printf("%s %s\n",(c)?"PASS":"FAIL",msg)
int main(){
#ifdef V3
  // FIX 6
  CHECK(encDelta(5,32760)==12,"encoder up-wrap: 32760 -> 5 counts as +12");
  CHECK(encDelta(-5,-32760)==-12,"encoder down-wrap: -32760 -> -5 counts as -12");
  CHECK(encDelta(1000,991)==9,"encoder normal step");
#endif
  // FIX 4: far, then obstacle appears suddenly at 150 mm and stays
  FRONT={1000,1000,150,150,150,150}; FI=0;
  for(int i=0;i<6;i++) readSensors();
  printf("  front ToF after obstacle appears: %d mm\n",distFront);
  CHECK(distFront==150,"sudden close obstacle is accepted");
  // single spike rejected
  FRONT={300,300,120,300,300}; FI=0; for(int i=0;i<3;i++) readSensors();
  printf("  front ToF during a one-sample spike: %d mm\n",distFront);
  CHECK(distFront==300,"one-sample close spike is rejected");
  // FIX 2: both Vive lost for 1 s of loop passes
  VSTAT[0]=VSTAT[1]=1; SYNC_CALLS=0; unsigned long t0=FAKE_MS; int passes=0;
  while(FAKE_MS-t0<1000){ FAKE_MS+=1; updateVivePose(); passes++; }
  printf("  Vive lost 1 s: %d loop passes, %d sync calls\n",passes,SYNC_CALLS);
  CHECK(passes>500,"loop keeps running while Vive is lost");
  // FIX 3: pose valid, then robot moves 1500 units while signal is bad for 0.3 s
  VSTAT[0]=VSTAT[1]=2; havePose=false; VX[0]=4000;VX[1]=4100;VY[0]=VY[1]=3000;
  for(int i=0;i<5;i++){FAKE_MS+=20; updateVivePose();}
  VX[0]=5500;VX[1]=5600;
  for(int i=0;i<10;i++){FAKE_MS+=20; updateVivePose();}
  printf("  pose after 1500-unit move: x=%.0f valid=%d\n",vivePosX,vivePoseValid);
  CHECK(vivePoseValid && fabs(vivePosX-5550)<1,"pose recovers after a real large move");
#ifdef V3
  // FIX 5
  unsigned long a0=FAKE_MS; attack(); CHECK(FAKE_MS==a0,"attack() returns immediately");
  while(attackStep>=0){FAKE_MS+=20; updateAttack();}
  printf("  attack sequence took %lu ms\n",FAKE_MS-a0);
  CHECK(FAKE_MS-a0>=4100 && FAKE_MS-a0<4200,"attack keeps v2 timing (~4.1 s)");
#endif
  // FIX 1 watchdog
  VSTAT[0]=VSTAT[1]=2; FRONT={1000}; FI=0;
  controlMode=MODE_WEB; TARGET_SPEED=400; webTurn=50; STATIONS=0;
  for(int i=0;i<20;i++){FAKE_MS+=25; fw_loop();}
  printf("  WEB mode, laptop disconnected: speed=%d turn=%d\n",TARGET_SPEED,webTurn);
  CHECK(TARGET_SPEED==0 && webTurn==0,"WEB mode stops when no Wi-Fi client");
  controlMode=MODE_WALLFOLLOW; TARGET_SPEED=400;
  for(int i=0;i<20;i++){FAKE_MS+=25; fw_loop();}
  CHECK(controlMode==MODE_WALLFOLLOW && TARGET_SPEED==400,"autonomous WALL mode keeps running");
}
