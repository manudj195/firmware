#pragma once

#include "SinglePortModule.h"

class LedControlModule : public SinglePortModule {
 public:
  LedControlModule();

 protected:
  virtual ProcessMessage handleReceived(const meshtastic_MeshPacket &mp) override;

 public:
  void update();  // da chiamare nel loop principale

 private:
  uint32_t led1OffTime = 0;
  uint32_t led2OffTime = 0;
  static const uint32_t LED_ON_TIME_MS = 2000;

  void turnOnLed(int ledNumber);
  void turnOffLed(int ledNumber);
  void sendResponse(const meshtastic_MeshPacket &request, const String &message);
};

extern LedControlModule *ledControlModule;