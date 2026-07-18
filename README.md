# Smart Trash Scale — Wemos D1 Mini (ESP8266)

## Struktur
- `SmartTrashScale.ino` — entry point
- `config.h` — WiFi, endpoint, pin, kalibrasi
- `HX711Module.*` — baca berat load cell
- `KeypadModule.*` — input kode jenis sampah (via I2C expander PCF8574)
- `RFIDModule.*` — autentikasi kartu RFID/KTP
- `APIClient.*` — POST JSON ke Laravel
- `StateMachine.*` — orkestrasi seluruh alur

## Kenapa keypad lewat I2C?
Wemos D1 mini hanya punya ~9 GPIO. Keypad 4x4 langsung butuh 8 pin —
tidak muat bareng HX711 (2 pin) + RC522 (5 pin). Solusinya keypad
dipasang lewat modul backpack **PCF8574** di bus I2C (D1/D2), jadi cuma
pakai 2 pin dan sisa pin cukup untuk HX711 + RFID.

## Pin mapping (Wemos D1 mini)
| Fungsi              | Pin      |
|---------------------|----------|
| I2C SDA (keypad)     | D2 (GPIO4)  |
| I2C SCL (keypad)     | D1 (GPIO5)  |
| HX711 DT             | D3 (GPIO0)  |
| HX711 SCK            | D4 (GPIO2)  |
| RC522 SCK            | D5 (GPIO14) |
| RC522 MISO           | D6 (GPIO12) |
| RC522 MOSI           | D7 (GPIO13) |
| RC522 SS             | D8 (GPIO15) |
| RC522 RST            | D0 (GPIO16) |

⚠️ D3, D4, D8 adalah pin boot-strapping ESP8266 (menentukan mode boot).
Hindari beban eksternal yang menahan level pin ini berlawanan saat
board baru menyala/reset — dalam praktiknya sensor pasif (HX711/RC522
idle) umumnya aman, tapi kalau board susah upload/boot loop, coba
lepas dulu modul HX711/RC522 saat flashing firmware.

Tidak ada pin tersisa untuk LED indikator fisik — status transaksi
ditampilkan via Serial Monitor. Kalau mau tampilan fisik, tambahkan
LCD I2C (alamat berbeda, mis. `0x27`) di bus I2C yang sama, tanpa
pin tambahan.

## Library Arduino yang dibutuhkan
- HX711 (bogde/HX711)
- Keypad (Mark Stanley & Alexander Brevig)
- Keypad_I2C (Joe Young) — untuk keypad lewat PCF8574
- MFRC522 (GithubCommunity)
- ArduinoJson (v6/v7)
- ESP8266WiFi + ESP8266HTTPClient (bawaan core ESP8266 Arduino)
- **Board manager**: install "esp8266" by ESP8266 Community di Board Manager,
  pilih board "LOLIN(WEMOS) D1 R2 & mini"

## Alur sistem
STANDBY → ketik kode jenis sampah → `#` (ENTER) → timbang otomatis →
tap RFID → kirim ke Laravel:
- **200 + success** → SUCCESS → kembali STANDBY
- **401/404 (tidak terdaftar)** → FAILED_AUTH → minta tap ulang
- Tombol `*` (BATAL) kapan pun sebelum sukses → reset semua log → STANDBY

## Kontrak API Laravel (contoh)
```
POST /api/transaksi
Headers: X-API-KEY: <API_KEY>, Content-Type: application/json
Body:
{
  "kode_jenis_sampah": "01",
  "berat_gram": 1234.5,
  "rfid_uid": "AB12CD34"
}

200 OK -> { "success": true, "message": "Transaksi berhasil" }
401/404 -> { "success": false, "message": "Nasabah tidak terdaftar" }
```

## Yang perlu disesuaikan
- `WIFI_SSID`, `WIFI_PASSWORD`, `API_BASE_URL`, `API_KEY` di `config.h`
- `HX711_CALIBRATION_FACTOR` hasil kalibrasi timbangan fisik
- `PCF8574_KEYPAD_ADDR` sesuai jumper address modul I2C backpack