#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <Arduino.h>
#include "config.h"
#include "HX711Module.h"
#include "KeypadModule.h"
#include "RFIDModule.h"
#include "APIClient.h"

enum SystemState {
  STATE_STANDBY,            // menunggu input kode jenis sampah
  STATE_INPUT_WASTE_CODE,   // sedang mengetik kode via keypad
  STATE_WEIGHING,           // membaca berat dari HX711
  STATE_WAIT_RFID,          // menunggu tap kartu RFID/KTP
  STATE_SENDING,            // mengirim data ke server Laravel
  STATE_SUCCESS,            // transaksi berhasil, tampil sebentar lalu standby
  STATE_FAILED_AUTH         // kartu tidak terdaftar, minta tap ulang
};

class StateMachine {
  public:
    void begin();
    void update();   // panggil di loop() utama

  private:
    HX711Module   _timbangan;
    KeypadModule  _keypad;
    RFIDModule    _rfid;
    APIClient     _api;

    SystemState _state = STATE_STANDBY;

    String _wasteCode = "";
    float  _weightGram = 0.0f;
    String _rfidUID = "";
    String _lastMessage = "";

    unsigned long _stateEnteredAt = 0;

    void gotoState(SystemState newState);
    void resetLog();          // bersihkan semua data transaksi berjalan
    void handleStandby();
    void handleInputWasteCode();
    void handleWeighing();
    void handleWaitRfid();
    void handleSending();
    void handleSuccess();
    void handleFailedAuth();

    void logStatus(SystemState state); // tampilkan status via Serial (tidak ada LED fisik tersisa di board ini)
};

#endif