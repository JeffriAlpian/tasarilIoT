#include "StateMachine.h"

StateMachine mesin;

void setup() {
  Serial.begin(115200);
  mesin.begin();
  Serial.println("[SYSTEM] Alat penimbang sampah otomatis siap - STANDBY");
}

void loop() {
  mesin.update();
}
