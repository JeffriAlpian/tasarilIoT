#ifndef KEYPAD_MODULE_H
#define KEYPAD_MODULE_H

#include <Wire.h>
#include <Keypad.h>
#include <Keypad_I2C.h>   // library: Keypad_I2C (Joe Young) - pakai bareng PCF8574
#include "config.h"
#include <Arduino.h>

class KeypadModule {
  public:
    void begin();
    void update();                 // panggil tiap loop untuk scan tombol
    bool isEnterPressed();          // true satu kali saat user tekan '#'
    bool isCancelPressed();         // true satu kali saat user tekan '*'
    String getInputBuffer();        // kode sampah yang sudah diketik
    void resetBuffer();

  private:
    char _keys[KEYPAD_ROWS][KEYPAD_COLS] = {
      {'1','2','3','A'},
      {'4','5','6','B'},
      {'7','8','9','C'},
      {'*','0','#','D'}
    };
    Keypad_I2C* _keypad;
    String _buffer = "";
    bool _enterFlag = false;
    bool _cancelFlag = false;
};

#endif