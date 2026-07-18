#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"

// Struktur hasil respons server, dipakai StateMachine untuk memutuskan alur
struct ApiResult {
  bool requestSent;     // false jika gagal koneksi/wifi/timeout
  int httpCode;         // kode HTTP (200, 401, 404, dst)
  bool success;         // true jika httpCode == 200 dan server bilang sukses
  bool authInvalid;     // true jika server menolak karena RFID tidak terdaftar
  String message;        // pesan dari server (untuk ditampilkan)
};

class APIClient {
  public:
    void begin();                     // konek WiFi
    bool isWifiConnected();
    ApiResult kirimTransaksi(const String& wasteCode, float weightGram, const String& rfidUID);
};

#endif