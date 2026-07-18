#ifndef RFID_MODULE_H
#define RFID_MODULE_H

#include <SPI.h>
#include <MFRC522.h>   // library: MFRC522 by GithubCommunity
#include "config.h"
#include <Arduino.h>

class RFIDModule {
  public:
    void begin();
    bool isCardPresent();       // true jika ada kartu baru terbaca
    String readUID();           // ambil UID kartu dalam bentuk hex string
    void haltRead();            // hentikan sesi baca kartu saat ini

  private:
    MFRC522* _reader;
    String uidToString(MFRC522::Uid uid);
};

#endif
