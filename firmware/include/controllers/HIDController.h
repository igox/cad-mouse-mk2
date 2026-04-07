#pragma once

#include <Adafruit_TinyUSB.h>
#include <Arduino.h>

class HIDController {
 public:
  void begin();
  void task();
  bool sendReports(const float motion[6], uint32_t buttonBits);

 private:
  struct __attribute__((packed)) ReportTranslation {
    int16_t x, y, z;
  };

  struct __attribute__((packed)) ReportRotation {
    int16_t rx, ry, rz;
  };

  struct __attribute__((packed)) ReportButtons {
    uint32_t bits;
  };

  static ReportTranslation makeTranslationReport(const float motion[6]);
  static ReportRotation    makeRotationReport(const float motion[6]);

  bool translationChanged(const ReportTranslation& t) const;
  bool rotationChanged(const ReportRotation& r) const;

  Adafruit_USBD_HID usbHid_;
  uint32_t          buttonBitsSent_ = 0;
  ReportTranslation lastSentTranslation_{};
  ReportRotation    lastSentRotation_{};
};