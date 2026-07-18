#include "HX711Module.h"

void HX711Module::begin() {
  _scale.begin(PIN_HX711_DT, PIN_HX711_SCK);
  _scale.set_scale(HX711_CALIBRATION_FACTOR);
  _scale.tare();
}

void HX711Module::tare() {
  if (_scale.is_ready()) {
    _scale.tare();
  }
}

bool HX711Module::isReady() {
  return _scale.is_ready();
}

float HX711Module::readWeightGram() {
  if (!_scale.is_ready()) return 0.0f;
  float w = _scale.get_units(10); // rata-rata 10 sampel
  if (w < 0) w = 0.0f;
  return w;
}
