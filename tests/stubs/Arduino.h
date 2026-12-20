#pragma once
#include <cstdint>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <string>
#include <algorithm>
#define PI 3.14159265358979f
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define CHANGE 3
#define IRAM_ATTR
using std::abs;
template<class T,class L,class H> auto constrain(T x,L l,H h)->T{return x<l?(T)l:(x>h?(T)h:x);}
long map(long,long,long,long,long);
unsigned long millis(); unsigned long micros(); void delay(unsigned long); void yield();
void pinMode(int,int); void digitalWrite(int,int); int digitalRead(int);
bool ledcAttach(int,int,int); void ledcWrite(int,int);
struct String{std::string s;String(){} String(const char*c):s(c){} String(int v):s(std::to_string(v)){} String(unsigned v):s(std::to_string(v)){} String(long v):s(std::to_string(v)){} String(float v,int d=2):s(std::to_string(v)){} String(double v,int d=2):s(std::to_string(v)){}
 String& operator+=(const String&o){s+=o.s;return *this;} int toInt()const{return atoi(s.c_str());} float toFloat()const{return atof(s.c_str());} const char*c_str()const{return s.c_str();}};
inline String operator+(const String&a,const String&b){String r=a;r.s+=b.s;return r;}
inline String operator+(const char*a,const String&b){return String(a)+b;}
struct IPAddress{};
struct HardwareSerial{void begin(long); template<class T>void print(T); template<class T>void println(T); void println(); void printf(const char*,...);};
extern HardwareSerial Serial;
