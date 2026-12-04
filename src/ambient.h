#pragma once
#include <Arduino.h>

// Optional ambient light sensor on an ADC pin (a photoresistor or small photovoltaic cell with a resistor divider, 0 to ~3 V).
// When enabled in Settings, the screen brightness follows the room: brightness = ambient level + offset (percentage points),
// kept between the brightness limits. The readings are averaged and smoothed and the backlight moves in small steps, so it
// does not flicker. Without a working sensor (switched off, unusable pin) the manual brightness is used as before.
// Untested on hardware.
void ambientBegin();             // call once after the config is loaded
void ambientTick();              // call every loop
bool ambientActive();            // enabled, pin usable and a reading available
int ambientRaw();                // smoothed raw ADC reading 0..4095, -1 if none
int ambientPct();                // ambient level 0..100 after calibration (dark..bright), -1 if none
int ambientTarget();             // brightness the sensor asks for in percent, -1 if none
void ambientSetBrightness(int pct);  // the user chose pct on the quick panel: store the offset that gives pct at this ambient level
