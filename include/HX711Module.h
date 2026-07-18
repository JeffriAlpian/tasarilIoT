#ifndef HX711_MODULE_H
#define HX711_MODULE_H

#include <HX711.h>   // library: bogde/HX711
#include "config.h"

class HX711Module {
  public:
    void begin();
    void tare();
    float readWeightGram();     // baca berat rata-rata (gram), sudah dikali kalibrasi
    bool isReady();

  private:
    HX711 _scale;
};

#endif
