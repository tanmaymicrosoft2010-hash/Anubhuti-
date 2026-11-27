#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include <VL53L1X.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// Pin Definitions (ESP32-S3)
constexpr uint8_t PIN_I2C_SDA = 8;
constexpr uint8_t PIN_I2C_SCL = 9;
constexpr uint8_t PIN_US_TRIG = 10;
constexpr uint8_t PIN_US_ECHO = 11;
constexpr uint8_t PIN_MOTOR_UPPER = 12;
constexpr uint8_t PIN_MOTOR_LOWER = 13;
constexpr uint8_t PIN_BUZZER = 14;
constexpr uint8_t PIN_SOS_BTN = 15;
constexpr uint8_t PIN_BAT_ADC = 4;

// PWM Channels
constexpr uint8_t CH_UPPER = 0;
constexpr uint8_t CH_LOWER = 1;
constexpr uint8_t CH_BUZZER = 2;

// WebBLE UUIDs
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHAR_TELEMETRY_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define CHAR_CONTROL_UUID   "6e400002-b5a3-f393-e0a9-e50e24dcca9e"

struct CaneSettings {
      uint16_t maxRangeCm = 160;
        uint16_t criticalRangeCm = 55;
          float fallImpactG = 2.35f;
            float fallTiltDeg = 65.0f;
              uint8_t hapticStrength = 210;
                bool audioMuted = false;
};

struct TelemetryFrame {
      uint16_t tofDistCm;
        uint16_t usDistCm;
          uint16_t fusedDistCm;
            float pitchDeg;
              float accelMagG;
                uint8_t batteryPct;
                  bool fallAlert;
                    bool sosPressed;
};

CaneSettings settings;
TelemetryFrame currentFrame{};

VL53L1X tofSensor;
Adafruit_MPU6050 mpu;
BLECharacteristic* telemetryChar = nullptr;

bool tofReady = false;
bool imuReady = false;
bool clientConnected = false;

bool impactSeen = false;
unsigned long impactTimestamp = 0;
unsigned long tiltHoldStart = 0;
bool fallLatched = false;

unsigned long lastToggleMs = 0;
bool pulseState = false;
unsigned long lastSensorPollMs = 0;
unsigned long lastBlePushMs = 0;
unsigned long sosHoldStartMs = 0;

void clearFallLatch() {
      fallLatched = false;
        impactSeen = false;
          tiltHoldStart = 0;
}

class ServerCallbacks : public BLEServerCallbacks {
      void onConnect(BLEServer* srv) override {
            clientConnected = true;
      }
        void onDisconnect(BLEServer* srv) override {
                clientConnected = false;
                    srv->getAdvertising()->start();
        }
    };

    class ControlCallbacks : public BLECharacteristicCallbacks {
          void onWrite(BLECharacteristic* chr) override {
                std::string rx = chr->getValue();
                    if (rx.empty()) return;

                        String cmd = String(rx.c_str());
                            if (cmd.startsWith("RANGE:")) {
                                      settings.maxRangeCm = constrain(cmd.substring(6).toInt(), 60, 280);
                            } else if (cmd.startsWith("HAPTIC:")) {
                                      settings.hapticStrength = constrain(cmd.substring(7).toInt(), 80, 255);
                            } else if (cmd.star= 0)
                            }
      }
}