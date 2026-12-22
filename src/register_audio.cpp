#include "register_audio.h"
#include "audio_tracks.h"
#include "board.h"

extern const uint8_t tracksStart[] asm("_binary_audio_tracks_bin_start");
extern const uint8_t tracksEnd[] asm("_binary_audio_tracks_bin_end");

namespace {
constexpr size_t SamplesPerBuffer = 256;
constexpr size_t DmaBuffers = 4;
constexpr uint32_t DrainTimeMs = DmaBuffers * SamplesPerBuffer * 1000 / AudioSampleRate + 10;

// Convert a G.711 mu-law byte to a signed 16-bit PCM sample.
int16_t decodeSample(uint8_t encoded) {
    uint8_t value = ~encoded;
    int sample = ((value & 0x0f) << 3) + 0x84;
    sample <<= (value >> 4) & 7;
    return (value & 0x80) ? 0x84 - sample : sample - 0x84;
}
}

bool RegisterAudio::begin() {
    i2s_chan_config_t channelConfig = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    channelConfig.dma_desc_num = DmaBuffers;
    channelConfig.dma_frame_num = SamplesPerBuffer;
    channelConfig.auto_clear = true;
    if (i2s_new_channel(&channelConfig, &channel, nullptr) != ESP_OK) return false;

    i2s_std_config_t config = {};
    config.clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(AudioSampleRate);
    config.slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
    config.gpio_cfg.mclk = I2S_GPIO_UNUSED;
    config.gpio_cfg.bclk = static_cast<gpio_num_t>(Board::AudioBclk);
    config.gpio_cfg.ws = static_cast<gpio_num_t>(Board::AudioLrc);
    config.gpio_cfg.dout = static_cast<gpio_num_t>(Board::AudioDin);
    config.gpio_cfg.din = I2S_GPIO_UNUSED;
    if (i2s_channel_init_std_mode(channel, &config) != ESP_OK) {
        i2s_del_channel(channel);
        channel = nullptr;
        return false;
    }
    return true;
}

void RegisterAudio::play(uint16_t number) {
    playSequence(&number, 1);
}

bool RegisterAudio::playSequence(const uint16_t *numbers, size_t count) {
    if (!channel || !count || count > MaxSequence) return false;
    stop();
    for (size_t i = 0; i < count; ++i) sequence[i] = numbers[i];
    sequenceCount = count;
    if (!loadNextTrack() || i2s_channel_enable(channel) != ESP_OK) {
        stop();
        return false;
    }
    active = true;
    poll();
    return active;
}

bool RegisterAudio::loadNextTrack() {
    if (sequenceIndex >= sequenceCount) return false;
    uint16_t number = sequence[sequenceIndex++];
    for (const auto &track : AudioTracks) {
        if (track.number != number) continue;
        if (track.offset + track.length > static_cast<size_t>(tracksEnd - tracksStart)) return false;
        next = tracksStart + track.offset;
        remaining = track.length;
        Serial.printf("Audio pista=%u\n", number);
        return true;
    }
    Serial.printf("Audio: pista %u no encontrada\n", number);
    return false;
}

void RegisterAudio::stop() {
    if (active) i2s_channel_disable(channel);
    active = false;
    remaining = 0;
    drainUntil = 0;
    sequenceCount = sequenceIndex = 0;
}

void RegisterAudio::volume(uint8_t value) {
    level = min(value, static_cast<uint8_t>(15));
}

void RegisterAudio::poll() {
    if (!active) return;
    if (!remaining) {
        if (sequenceIndex < sequenceCount) {
            if (!loadNextTrack()) {
                stop();
                return;
            }
        } else {
            if (static_cast<int32_t>(millis() - drainUntil) >= 0) stop();
            return;
        }
    }

    int16_t pcm[SamplesPerBuffer * 2];
    size_t count = min(remaining, SamplesPerBuffer);
    for (size_t i = 0; i < count; ++i) {
        int16_t sample = static_cast<int32_t>(decodeSample(next[i])) * level / 15;
        pcm[i * 2] = pcm[i * 2 + 1] = sample;
    }
    size_t written = 0;
    // Never block the touch, keyboard or animation loop waiting for DMA.
    esp_err_t result = i2s_channel_write(channel, pcm, count * 2 * sizeof(int16_t), &written, 0);
    if (result != ESP_OK && result != ESP_ERR_TIMEOUT) {
        Serial.printf("Audio I2S error: %s\n", esp_err_to_name(result));
        stop();
        return;
    }
    size_t consumed = written / (2 * sizeof(int16_t));
    remaining -= consumed;
    next += consumed;
    if (!remaining && sequenceIndex == sequenceCount) drainUntil = millis() + DrainTimeMs;
}
