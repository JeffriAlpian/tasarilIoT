#include "RFIDModule.h"

void RFIDModule::begin() {
  SPI.begin();
  _reader = new MFRC522(PIN_RFID_SS, PIN_RFID_RST);
  _reader->PCD_Init();
}

bool RFIDModule::isCardPresent() {
  return _reader->PICC_IsNewCardPresent() && _reader->PICC_ReadCardSerial();
}

String RFIDModule::readUID() {
  String uid = uidToString(_reader->uid);
  haltRead();
  return uid;
}

void RFIDModule::haltRead() {
  _reader->PICC_HaltA();
  _reader->PCD_StopCrypto1();
}

String RFIDModule::uidToString(MFRC522::Uid uid) {
  String result = "";
  for (byte i = 0; i < uid.size; i++) {
    if (uid.uidByte[i] < 0x10) result += "0";
    result += String(uid.uidByte[i], HEX);
  }
  result.toUpperCase();
  return result;
}
