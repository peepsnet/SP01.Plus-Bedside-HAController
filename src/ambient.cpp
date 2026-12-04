#include "ambient.h"
#include "config.h"
#include "ui.h"

static bool active = false;
static bool first = true;
static float ema = -1;          // smoothed raw reading
static uint32_t lastSample = 0, lastAdjust = 0;

void ambientBegin() {
  active = false;
  first = true;
  ema = -1;
  if (!cfg.ambientOn) return;
  if (digitalPinToAnalogChannel(cfg.ambientPin) < 0) {
    Serial.printf("[ambient] GPIO %d is not an ADC pin: using the manual brightness\n", cfg.ambientPin);
    return;
  }
  pinMode(cfg.ambientPin, INPUT);
  analogReadResolution(12);
  analogSetPinAttenuation(cfg.ambientPin, ADC_11db);  // about 0 to 3.1 V
  active = true;
  Serial.printf("[ambient] sensor on GPIO %d, offset %d%%\n", cfg.ambientPin, cfg.ambientOffset);
}

bool ambientActive() { return active && ema >= 0; }
int ambientRaw() { return ema < 0 ? -1 : (int)lroundf(ema); }

int ambientPct() {
  if (ema < 0) return -1;
  float span = (float)cfg.ambientBright - (float)cfg.ambientDark;
  if (fabsf(span) < 20) return -1;  // calibration points too close together: not usable
  float p = (ema - cfg.ambientDark) / span * 100.0f;  // dark > bright simply inverts (photoresistor dividers)
  return constrain((int)lroundf(p), 0, 100);
}

int ambientTarget() {
  int p = ambientPct();
  if (p < 0) return -1;
  return constrain(p + cfg.ambientOffset, cfg.brightMinPct, cfg.brightMaxPct);
}

void ambientSetBrightness(int pct) {
  int p = ambientPct();
  if (p < 0) return;
  cfg.ambientOffset = constrain(pct - p, -50, 100);
  configSave();
}

void ambientTick() {
  if (!active) return;
  uint32_t now = millis();
  if (now - lastSample < 50) return;
  lastSample = now;
  int sum = 0;
  for (int i = 0; i < 4; i++) sum += analogRead(cfg.ambientPin);
  float raw = sum / 4.0f;
  ema = ema < 0 ? raw : ema + (raw - ema) * 0.05f;  // time constant about 1 s
  if (uiBacklightLocked()) return;                   // quick panel or camera view is in charge right now
  if (!first && now - lastAdjust < 250) return;
  lastAdjust = now;
  int target = ambientTarget();
  if (target < 0) return;
  if (first) {  // jump to the right level at start
    first = false;
    uiApplyBacklight(target);
    return;
  }
  int cur = uiBacklightPct(), diff = target - cur;
  if (abs(diff) < 2) return;  // dead band: no flicker around a level
  int step = max(1, abs(diff) / 4);
  uiApplyBacklight(cur + (diff > 0 ? step : -step));
}
