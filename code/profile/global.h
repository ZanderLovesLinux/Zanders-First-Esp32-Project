#pragma once
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <array>

extern Adafruit_SSD1306 display;

void meAndProgram();
void calculator();  

void proccessText(String text,int y);
// constexpr means that it'll be known at compile time, like rn rn, and not the start of runtime.
constexpr int lButtonPin = 18;
constexpr int rButtonPin = 19;
constexpr int confButtonPin = 21;

constexpr int led1Pin = 27;
constexpr int led2Pin = 32;
constexpr int led3Pin = 23;
constexpr int led4Pin = 22;
constexpr int led5Pin = 33;

// used in the overflow for the calculator or when sm goes wrong and is red
constexpr int dangerLedPin = 4;


constexpr std::array<int,5> leds {led1Pin,led2Pin,led3Pin,led4Pin,led5Pin};