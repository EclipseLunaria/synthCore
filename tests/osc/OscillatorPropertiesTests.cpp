#include <gtest/gtest.h>

#include "FrequencyEstimator.h"
#include "osynth/oscillator.h"
using namespace OSynth::Core;

TEST(TestOscillatorProperties, TestSemitoneTransoposeByOneOctave){
    // Inputs
    const float base_freq = 400;
    const float shifted_freq = 800;
    const int n_samples = 48000;

    // Expected values
    float buf1[n_samples];
    auto estimator1 = Support::FrequencyEstimator(n_samples);
    auto osc1 = Oscillator();
    osc1.setFrequency(base_freq);
    osc1.setSemitones(12);

    osc1.writeSamplesToBuffer(buf1, n_samples);
    estimator1.ingest_samples(buf1, n_samples);

    float buf2[n_samples];
    auto estimator2 = Support::FrequencyEstimator(n_samples);
    auto osc2 = Oscillator();
    osc2.setFrequency(shifted_freq);
    
    osc2.writeSamplesToBuffer(buf2, n_samples);
    estimator2.ingest_samples(buf2, n_samples);

    ASSERT_NEAR(estimator1.get_frequency(), estimator2.get_frequency(), 1e-3);
}

TEST(TestOscillatorProperties, TestSemitoneTransoposeBy100Cents){
    // Inputs
    const float base_freq = 400;
    const float shifted_freq = 800;
    const int n_samples = 48000;

    // Expected values
    float buf1[n_samples];
    float buf2[n_samples];
    auto estimator1 = Support::FrequencyEstimator(n_samples);
    auto estimator2 = Support::FrequencyEstimator(n_samples);

    auto osc1 = Oscillator();
    osc1.setFrequency(base_freq);
    osc1.setSemitones(1);

    auto osc2 = Oscillator();
    osc2.setFrequency(base_freq);
    osc2.setCents(100);

    osc1.writeSamplesToBuffer(buf1, n_samples);
    osc2.writeSamplesToBuffer(buf2, n_samples);
    
    estimator1.ingest_samples(buf1, n_samples);
    estimator2.ingest_samples(buf2, n_samples);

    ASSERT_NEAR(estimator1.get_frequency(), estimator2.get_frequency(), 1e-3);
}