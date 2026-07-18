#include "../include/StateMachine.h"

void StateMachine::begin() {
  _timbangan.begin();
  _keypad.begin();
  _rfid.begin();
  _api.begin();

  gotoState(STATE_STANDBY);
}

void StateMachine::update() {
  _keypad.update();

  // tombol batal berlaku global di semua state aktif (bukan standby/success)
  if (_state != STATE_STANDBY && _keypad.isCancelPressed()) {
    Serial.println("[LOG] Transaksi dibatalkan oleh operator/nasabah");
    resetLog();
    gotoState(STATE_STANDBY);
    return;
  }

  switch (_state) {
    case STATE_STANDBY:          handleStandby();        break;
    case STATE_INPUT_WASTE_CODE: handleInputWasteCode(); break;
    case STATE_WEIGHING:         handleWeighing();       break;
    case STATE_WAIT_RFID:        handleWaitRfid();       break;
    case STATE_SENDING:          handleSending();        break;
    case STATE_SUCCESS:          handleSuccess();        break;
    case STATE_FAILED_AUTH:      handleFailedAuth();     break;
  }
}

void StateMachine::gotoState(SystemState newState) {
  _state = newState;
  _stateEnteredAt = millis();
  logStatus(newState);
}

void StateMachine::resetLog() {
  _wasteCode = "";
  _weightGram = 0.0f;
  _rfidUID = "";
  _lastMessage = "";
  _keypad.resetBuffer();
}

void StateMachine::logStatus(SystemState state) {
  // Tidak ada pin GPIO fisik tersisa untuk LED di Wemos D1 mini (semua terpakai
  // I2C + SPI + HX711). Status transaksi ditampilkan via Serial Monitor.
  // Kalau butuh tampilan fisik: pasang LCD I2C (alamat lain, mis. 0x27) di bus
  // I2C yang sama (D1/D2) dan panggil lcd.print(...) di sini.
  switch (state) {
    case STATE_STANDBY:          Serial.println("[STATUS] STANDBY");            break;
    case STATE_INPUT_WASTE_CODE: Serial.println("[STATUS] INPUT KODE SAMPAH");  break;
    case STATE_WEIGHING:         Serial.println("[STATUS] MENIMBANG");          break;
    case STATE_WAIT_RFID:        Serial.println("[STATUS] MENUNGGU TAP KARTU"); break;
    case STATE_SENDING:          Serial.println("[STATUS] MENGIRIM KE SERVER"); break;
    case STATE_SUCCESS:          Serial.println("[STATUS] SUKSES");             break;
    case STATE_FAILED_AUTH:      Serial.println("[STATUS] GAGAL AUTENTIKASI");  break;
  }
}

// ------------------- STANDBY -------------------
void StateMachine::handleStandby() {
  // begitu ada digit pertama diketik, langsung masuk mode input kode
  if (_keypad.getInputBuffer().length() > 0) {
    gotoState(STATE_INPUT_WASTE_CODE);
  }
}

// ------------------- INPUT KODE JENIS SAMPAH -------------------
void StateMachine::handleInputWasteCode() {
  if (_keypad.isEnterPressed()) {
    String kode = _keypad.getInputBuffer();
    if (kode.length() == 0) {
      Serial.println("[LOG] Kode sampah kosong, abaikan ENTER");
      return;
    }
    _wasteCode = kode;
    Serial.println("[LOG] Kode jenis sampah: " + _wasteCode);
    gotoState(STATE_WEIGHING);
  }
}

// ------------------- TIMBANG -------------------
void StateMachine::handleWeighing() {
  if (!_timbangan.isReady()) {
    return; // tunggu sensor siap
  }

  _weightGram = _timbangan.readWeightGram();
  Serial.println("[LOG] Berat terbaca: " + String(_weightGram) + " gram");

  if (_weightGram < HX711_MIN_VALID_WEIGHT) {
    Serial.println("[LOG] Berat terlalu kecil, ulangi timbang");
    return; // tetap di state ini, tunggu sampah diletakkan / user bisa CANCEL
  }

  gotoState(STATE_WAIT_RFID);
}

// ------------------- TUNGGU RFID -------------------
void StateMachine::handleWaitRfid() {
  if (_rfid.isCardPresent()) {
    _rfidUID = _rfid.readUID();
    Serial.println("[LOG] Kartu terbaca UID: " + _rfidUID);
    gotoState(STATE_SENDING);
  }
  // (opsional) tambahkan timeout otomatis kembali ke standby jika perlu:
  // if (millis() - _stateEnteredAt > RFID_AUTH_TIMEOUT_MS) { resetLog(); gotoState(STATE_STANDBY); }
}

// ------------------- KIRIM KE SERVER -------------------
void StateMachine::handleSending() {
  ApiResult res = _api.kirimTransaksi(_wasteCode, _weightGram, _rfidUID);

  if (!res.requestSent) {
    Serial.println("[LOG] Gagal kirim: " + res.message);
    _lastMessage = "Koneksi server gagal";
    gotoState(STATE_WAIT_RFID); // coba tap ulang / server dicoba lagi
    return;
  }

  if (res.httpCode == 200 && res.success) {
    _lastMessage = res.message.length() ? res.message : "Transaksi berhasil";
    gotoState(STATE_SUCCESS);
    return;
  }

  if (res.authInvalid) {
    _lastMessage = res.message.length() ? res.message : "Kartu tidak terdaftar";
    Serial.println("[LOG] Autentikasi gagal: " + _lastMessage);
    gotoState(STATE_FAILED_AUTH);
    return;
  }

  // gagal karena sebab lain (server error dsb)
  _lastMessage = res.message.length() ? res.message : "Transaksi gagal";
  gotoState(STATE_FAILED_AUTH);
}

// ------------------- SUKSES -------------------
void StateMachine::handleSuccess() {
  Serial.println("[LOG] SUKSES: " + _lastMessage);
  delay(2000); // tampilkan status sukses sebentar di LCD/LED
  resetLog();
  gotoState(STATE_STANDBY);
}

// ------------------- GAGAL AUTENTIKASI -------------------
void StateMachine::handleFailedAuth() {
  Serial.println("[LOG] GAGAL: " + _lastMessage + " - silakan tap ulang kartu atau tekan BATAL");
  delay(1500); // tampilkan pesan gagal sebentar
  // minta autentikasi ulang tanpa mengulang input kode & timbang
  gotoState(STATE_WAIT_RFID);
}