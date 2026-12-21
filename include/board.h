#pragma once
#include <Arduino.h>

namespace Board {
constexpr int LcdDc = 6, LcdCs = 7, LcdClock = 5, LcdMosi = 4;
constexpr int LcdReset = 14, LcdBacklight = 15;
constexpr uint8_t LcdRotation = 3;
constexpr bool LcdInverted = true; // The panel requires inversion for accurate colors.
constexpr int Sda = 18, Scl = 8;
constexpr int AudioBclk = 21, AudioLrc = 22, AudioDin = 23;
constexpr uint8_t TouchAddress = 0x15;
constexpr uint8_t KeyboardAddress = 0x20; // TCA9554 with A0/A1/A2 grounded.
constexpr bool AudioEnabled = true;
constexpr uint32_t ScreenOffDelayMs = 60 * 1000;
constexpr uint32_t SuspendDelayMs = 3 * 60 * 1000;
constexpr uint64_t SuspendPollUs = 20 * 1000;
static_assert(SuspendDelayMs > ScreenOffDelayMs, "Suspend must follow screen off");
}
