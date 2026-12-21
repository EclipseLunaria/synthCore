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
TEST(OscillatorTest, testRenderSampleToBuffer)
{
    // variables
    const int buffer_size = 1000;
    float buffer[buffer_size];

    Oscillator osc = Oscillator(WaveShapes::Sine);
    osc.setFrequency(440);
    osc.writeSamplesToBuffer(buffer, buffer_size);

    // Count zero crossings in the buffer
    int zero_crossings = countZeroCrossings(buffer, buffer_size);
    ASSERT_EQ(zero_crossings, 20);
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

TEST(OscillatorTest, testCountZeroCrossingsWithSemitoneShift)
{
    int sample_rate = 44100;
    const int n = 1000;
    float buffer[n];
    float buffer2[n];
    Oscillator osc = Oscillator(WaveShapes::Sine);
    Oscillator osc2 = Oscillator(WaveShapes::Sine);

    osc.setFrequency(440);
    osc2.setFrequency(440);

    osc2.setSemitones(12);

    osc.writeSamplesToBuffer(buffer, n);
    osc2.writeSamplesToBuffer(buffer2, n);

    int crossings1 = countZeroCrossings(buffer, n);
    int crossings2 = countZeroCrossings(buffer2, n);

    ASSERT_NE(crossings1, crossings2);

    ASSERT_EQ(crossings1, 20);

    // crossings should be twice as much since it is a whole octive higher
    ASSERT_EQ(crossings2, 40);
}

TEST(OscillatorTest, TestConsistentFrequency){
    // Render constant frequency over one second and check if the measured frequency is one percent
    const int sample_rate = 44100;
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

