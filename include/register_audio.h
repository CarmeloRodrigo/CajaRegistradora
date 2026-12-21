#pragma once

#include <Arduino.h>
#include <driver/i2s_std.h>

class RegisterAudio {
public:
    bool begin();
    void play(uint16_t track);
    void stop();
    void volume(uint8_t level);
    void poll();

private:
    i2s_chan_handle_t channel = nullptr;
    const uint8_t *next = nullptr;
    size_t remaining = 0;
    uint8_t level = 8;
    bool active = false;
    uint32_t drainUntil = 0;
};
