#include <gtest/gtest.h>
#include <numbers>
#include "osynth/config.h"
#include "FrequencyEstimator.h"

using namespace OSynth::Core;
using namespace OSynth::Core::Support;

TEST(FrequencyEstimatorTests, TestBasicFrequencyEstimation){
    int buf_size = 44100;
    int sample_rate = 44100;
    float buffer[buf_size];
    float frequency = 440.0f;

    FrequencyEstimator estimator = FrequencyEstimator(sample_rate);
    for(int i = 0; i < buf_size; i++){
        buffer[i] = sinf((2*std::numbers::pi_v<float> * frequency * i) / (sample_rate));
    }
    estimator.ingest_samples(buffer, buf_size);

    ASSERT_NEAR(frequency, estimator.get_frequency(), 1e-3);
}

TEST(FrequencyEstimatorTests, TestFrequencyEstimationWithDifferentFrequency){
    int buf_size = 44100;
    int sample_rate = 44100;
    float buffer[buf_size];
    float frequency = 110.0f;

    FrequencyEstimator estimator = FrequencyEstimator(sample_rate);
    for(int i = 0; i < buf_size; i++){
        buffer[i] = sinf((2*std::numbers::pi_v<float> * frequency * i) / (sample_rate));
    }
    estimator.ingest_samples(buffer, buf_size);

    ASSERT_NEAR(frequency, estimator.get_frequency(), 1e-3);
}