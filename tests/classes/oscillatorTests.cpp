#include <gtest/gtest.h>
#include "osynth/oscillator.h"
#include "osynth/config.h"
#include "FrequencyEstimator.h"
using namespace OSynth::Core;

int countZeroCrossings(float *buffer, int n)
{
    int zero_crossings = 0;
    for (int i = 1; i < n; ++i)
    {
        if ((buffer[i - 1] >= 0 && buffer[i] < 0) || (buffer[i - 1] < 0 && buffer[i] >= 0))
        {
            ++zero_crossings;
        }
    }
    return zero_crossings;
}

TEST(OscillatorTest, testRenderSampleWithSemitones)
{
    Oscillator osc = Oscillator(WaveShapes::Sine);
    osc.setFrequency(440);
    osc.setSemitones(12);
    osc.setCents(50);
    float sample = osc.generateSample();
    ASSERT_NE(sample, 0);
}

static const int sample_rate = 44100;
TEST(OscillatorTest, TestConsistentFrequency){
    // Render constant frequency over one second and check if the measured frequency is one percent
    const float freq = 1000;

    int buf_size = sample_rate;
    float buf[buf_size];
    

    auto estimator = OSynth::Core::Support::FrequencyEstimator(44100);
    auto osc = Oscillator();

    osc.setFrequency(freq);
    osc.writeSamplesToBuffer(buf, buf_size);

    estimator.ingest_samples(buf, buf_size);

    ASSERT_NEAR(freq, estimator.get_frequency(), freq * 1e-3);
}

