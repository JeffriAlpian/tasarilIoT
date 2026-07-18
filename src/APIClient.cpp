#include "../include/APIClient.h"

void APIClient::begin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_TIMEOUT_MS) {
    delay(300);
  }
}

bool APIClient::isWifiConnected() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
  }
  return WiFi.status() == WL_CONNECTED;
}

// Kontrak endpoint Laravel (contoh):
// POST /api/transaksi
// Header: X-API-KEY: <API_KEY>, Content-Type: application/json
// Body  : { "kode_jenis_sampah": "01", "berat_gram": 1234.5, "rfid_uid": "AB12CD34" }
// Response 200 : { "success": true,  "message": "Transaksi berhasil" }
// Response 401/404: { "success": false, "message": "Nasabah tidak terdaftar" }
ApiResult APIClient::kirimTransaksi(const String& wasteCode, float weightGram, const String& rfidUID) {
  ApiResult result = {false, 0, false, false, ""};

  if (!isWifiConnected()) {
    result.message = "WiFi tidak terhubung";
    return result;
  }

  WiFiClient client;
  HTTPClient http;
  http.begin(client, API_TRANSAKSI_URL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-API-KEY", API_KEY);
  http.setTimeout(HTTP_TIMEOUT_MS);

  StaticJsonDocument<256> payload;
  payload["kode_jenis_sampah"] = wasteCode;
  payload["berat_gram"] = weightGram;
  payload["rfid_uid"] = rfidUID;

  String body;
  serializeJson(payload, body);

  int httpCode = http.POST(body);
  result.requestSent = (httpCode > 0);
  result.httpCode = httpCode;

  if (result.requestSent) {
    String response = http.getString();

    StaticJsonDocument<256> resDoc;
    DeserializationError err = deserializeJson(resDoc, response);

    if (!err) {
      result.success = resDoc["success"] | false;
      result.message = String((const char*)(resDoc["message"] | ""));
    }

    if (httpCode == 200 && result.success) {
      result.success = true;
    } else if (httpCode == 401 || httpCode == 404) {
      // nasabah/RFID tidak terdaftar di server
      result.authInvalid = true;
      result.success = false;
    } else {
      result.success = false;
    }
  } else {
    result.message = "Gagal terhubung ke server";
  }

  http.end();
  return result;
}