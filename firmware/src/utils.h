#include <math.h>
#include "BluetoothA2DPSink.h"
#include "esp_hf_client_api.h"


static int   _bufferedPlayFrequency = 0;
static float _bufferedPlayDuration  = 0;

// frequency -> Hz
// duration  -> seconds
void playFrequency(BluetoothA2DPSink& a2dp_sink, int frequency, float duration) {
    // 1. Pause A2DP music to take over I2S
    a2dp_sink.pause();

    // 2. Settings
    const int samplingRate = 44100;
    const int totalSamples = (int)(samplingRate * duration);
    const int chunkSize = 256;  // Small fixed buffer – safe for stack (512 bytes)
    int16_t samples[chunkSize];

    float phase = 0.0;
    float phaseIncrement = 2.0 * M_PI * frequency / samplingRate;
    int samplesWritten = 0;

    // 3. Generate and write in chunks
    while (samplesWritten < totalSamples) {
        int samplesToGenerate = (totalSamples - samplesWritten);
        if (samplesToGenerate > chunkSize) samplesToGenerate = chunkSize;

        for (int i = 0; i < samplesToGenerate; i++) {
            samples[i] = (int16_t)(8000.0 * sin(phase));
            phase += phaseIncrement;
            if (phase >= 2.0 * M_PI) phase -= 2.0 * M_PI;
        }

        // Write this chunk to I2S
        size_t bytes_written;
        i2s_write(I2S_NUM_0, samples, samplesToGenerate * sizeof(int16_t), &bytes_written, portMAX_DELAY);

        samplesWritten += samplesToGenerate;
    }

    // 4. Resume music playback
    a2dp_sink.play();
}

void bufferPlayFrequency(int frequency, float duration) {
    _bufferedPlayFrequency = frequency;
    _bufferedPlayDuration = duration;
}

void executeBufferedPlay(BluetoothA2DPSink& a2dp_sink) {
    if (_bufferedPlayDuration > 0 && _bufferedPlayFrequency > 0) {
        playFrequency(a2dp_sink, _bufferedPlayFrequency, _bufferedPlayDuration);
        _bufferedPlayDuration = 0;
        _bufferedPlayFrequency = 0;
    }
}
