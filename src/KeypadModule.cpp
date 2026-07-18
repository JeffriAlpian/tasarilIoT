#include "../include/KeypadModule.h"

void KeypadModule::begin() {
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  _keypad = new Keypad_I2C(
    makeKeymap(_keys),
    const_cast<uint8_t*>(KEYPAD_ROW_PINS),
    const_cast<uint8_t*>(KEYPAD_COL_PINS),
    KEYPAD_ROWS, KEYPAD_COLS,
    PCF8574_KEYPAD_ADDR
  );
  _keypad->begin();

  resetBuffer();
}

void KeypadModule::update() {
  char key = _keypad->getKey();
  if (!key) return;

  if (key == KEY_ENTER) {
    _enterFlag = true;
    return;
  }

  if (key == KEY_CANCEL) {
    _cancelFlag = true;
    return;
  }

  // hanya terima digit angka untuk kode jenis sampah
  if (isDigit(key) && _buffer.length() < MAX_WASTE_CODE_DIGIT) {
    _buffer += key;
  }
}

bool KeypadModule::isEnterPressed() {
  if (_enterFlag) {
    _enterFlag = false;
    return true;
  }
  return false;
}

bool KeypadModule::isCancelPressed() {
  if (_cancelFlag) {
    _cancelFlag = false;
    return true;
  }
  return false;
}

String KeypadModule::getInputBuffer() {
  return _buffer;
}

void KeypadModule::resetBuffer() {
  _buffer = "";
  _enterFlag = false;
  _cancelFlag = false;
}