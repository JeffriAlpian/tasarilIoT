#ifndef CONFIG_H
#define CONFIG_H

// Board target: WEMOS D1 MINI (ESP8266)
// Catatan pin boot-strap ESP8266, jangan diabaikan:
//  - D3 (GPIO0) & D4 (GPIO2) harus HIGH saat power-on/reset
//  - D8 (GPIO15) harus LOW saat power-on/reset
// Pin-pin ini tetap dipakai di bawah tapi hindari beban eksternal yang
// memaksa level berlawanan tepat saat board baru menyala.

// ================= WIFI =================
#define WIFI_SSID       "NAMA_WIFI"
#define WIFI_PASSWORD   "PASSWORD_WIFI"
#define WIFI_TIMEOUT_MS 15000

// ================= SERVER (LARAVEL) =================
#define API_BASE_URL      "http://192.168.1.100:8000/api"
#define API_TRANSAKSI_URL API_BASE_URL "/transaksi"   // endpoint POST transaksi sampah
#define API_KEY           "GANTI_DENGAN_API_KEY_DEVICE" // dikirim via header X-API-KEY
#define HTTP_TIMEOUT_MS   8000

// ================= PIN HX711 (LOAD CELL) =================
#define PIN_HX711_DT   D3   // GPIO0
#define PIN_HX711_SCK  D4   // GPIO2 (satu jalur dengan LED onboard, LED akan berkedip mengikuti clock)
#define HX711_CALIBRATION_FACTOR  -2280.0f   // sesuaikan hasil kalibrasi timbangan
#define HX711_MIN_VALID_WEIGHT    5.0f       // gram, berat minimum dianggap valid

// ================= KEYPAD 4x4 VIA I2C EXPANDER (PCF8574) =================
// GPIO Wemos D1 mini tidak cukup untuk keypad 8 pin langsung,
// jadi keypad dipasang lewat modul I2C backpack PCF8574.
#define I2C_SDA_PIN   D2   // GPIO4
#define I2C_SCL_PIN   D1   // GPIO5
#define PCF8574_KEYPAD_ADDR  0x20   // sesuaikan dgn address modul (cek jumper A0-A2)

#define KEYPAD_ROWS 4
#define KEYPAD_COLS 4
// urutan pin P0-P7 pada PCF8574: 4 baris lalu 4 kolom (sesuaikan wiring modul)
static const uint8_t KEYPAD_ROW_PINS[KEYPAD_ROWS] = {0, 1, 2, 3};
static const uint8_t KEYPAD_COL_PINS[KEYPAD_COLS] = {4, 5, 6, 7};
#define KEY_ENTER '#'   // konfirmasi / lanjut ke autentikasi RFID
#define KEY_CANCEL '*'  // batalkan seluruh log transaksi, kembali ke standby

// ================= PIN RFID (RC522 - SPI HW) =================
// SPI hardware ESP8266: SCK=D5(GPIO14), MISO=D6(GPIO12), MOSI=D7(GPIO13)
#define PIN_RFID_SS   D8   // GPIO15 (SS)
#define PIN_RFID_RST  D0   // GPIO16

// ================= INDIKATOR =================
// Semua GPIO fisik sudah terpakai (I2C + SPI + HX711), jadi indikator LED
// terpisah TIDAK dipakai di board ini. Status ditampilkan lewat Serial Monitor.
// Kalau butuh tampilan fisik, gunakan LCD I2C (alamat lain, mis. 0x27) di bus
// I2C yang sama (D1/D2) — tidak perlu pin tambahan.
#define PIN_BUZZER  -1   // -1 = tidak dipakai

// ================= LAIN-LAIN =================
#define MAX_WASTE_CODE_DIGIT 2      // panjang maksimal kode jenis sampah (misal 01-99)
#define RFID_AUTH_TIMEOUT_MS 20000  // batas waktu menunggu tap kartu

#endif