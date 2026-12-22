#pragma once
#include <Arduino.h>
#include <Wire.h>
#include "board.h"

class Keyboard {
public:
    bool begin() {
        ready = write(1, 0x00) && write(2, 0x00) && write(3, 0xff);
        return ready;
    }

    bool isPressed() const {
        return candidateState != 0;
    }

    char poll(uint32_t now) {
        if (!ready || now - lastScan < 10) return 0;
        lastScan = now;
        uint16_t pressed = 0;
        for (uint8_t row = 0; row < 4; ++row) {
            // Only the active row is an output; all other rows are high impedance.
            if (!write(3, static_cast<uint8_t>(~(1u << row)))) return 0;
            uint8_t pins;
            if (!read(0, pins)) {
                write(3, 0xff);
                return 0;
            }
            for (uint8_t col = 0; col < 4; ++col) {
                if (!(pins & (1u << (col + 4)))) pressed |= 1u << (row * 4 + col);
            }
        }
        write(3, 0xff);
        if (pressed != candidateState) {
            candidateState = pressed;
            changedAt = now;
            return 0;
        }
        if (now - changedAt < 25 || pressed == stableState) return 0;
        uint16_t newKeys = pressed & ~stableState;
        stableState = pressed;
        // Physical wiring: EXIO0 scans the 1-3 keys, EXIO2 scans the 7-9 keys.
        // Category buttons share column 4, and TOTAL is wired to column 3.
        const char keys[] = "123C456F789P0 TL";
        char detected = 0;
        for (uint8_t i = 0; i < 16; ++i) {
            if (!(newKeys & (1u << i))) continue;
            Serial.printf("TeclaFisica F%u C%u = %c\n", i / 4 + 1, i % 4 + 1,
                          keys[i] == ' ' ? '-' : keys[i]);
            if (!detected && keys[i] != ' ') detected = keys[i];
        }
        return detected;
    }

private:
    bool ready = false;
    uint16_t candidateState = 0, stableState = 0;
    uint32_t lastScan = 0, changedAt = 0;

    bool write(uint8_t reg, uint8_t value) {
        Wire.beginTransmission(Board::KeyboardAddress);
        Wire.write(reg);
        Wire.write(value);
        return Wire.endTransmission() == 0;
    }

    bool read(uint8_t reg, uint8_t &value) {
        Wire.beginTransmission(Board::KeyboardAddress);
        Wire.write(reg);
        if (Wire.endTransmission(false) != 0) return false;
        if (Wire.requestFrom(Board::KeyboardAddress, uint8_t(1)) != 1) return false;
        value = Wire.read();
        return true;
    }
};
