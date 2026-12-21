#include <gtest/gtest.h>
#include <cmath>
#include <array>

#include "osynth/oscillator.h"
#include "SignalMetrics.h"
using namespace OSynth::Core;
using namespace OSynth::Core::Support;
typedef struct WaveformMetrics {
    float rms = 0.0f;
    float peak = 0.0f;
    float mean = 0.0f;
} WaveformMetrics;

WaveformMetrics get_metrics_at_freq(WaveShapes shape, float f, float sample_rate, float pulse_width = 0.5f){
    WaveformMetrics metrics = {};
    auto osc = Oscillator(shape, new SynthNode(sample_rate));
    osc.setFrequency(f);
    osc.setPulseWidth(pulse_width);

    int n = sample_rate;
    float buffer[n];
    osc.writeSamplesToBuffer(buffer,n); 
    
    metrics.rms = Support::calc_rms(buffer, n);
    metrics.mean = Support::calc_mean(buffer, n);
    metrics.peak = Support::calc_peak(buffer, n); 

    return metrics;
}
TEST(WaveformCharacterTests, TestSineCharacater){
    
    std::array<int, 2> sample_rates = { 44100, 48000};
    std::array<float, 3> frequencies = {5000, 1000, 110};
    for (const auto& sample_rate: sample_rates){
        for (const auto& frequency: frequencies){
            auto metrics = get_metrics_at_freq(WaveShapes::Sine, frequency, sample_rate);
            ASSERT_NEAR(metrics.rms, 1.0f/sqrtf(2), 1e-4);
            ASSERT_NEAR(metrics.peak, 1.0f, 1e-4);
            ASSERT_NEAR(metrics.mean, 0.0f, 1e-4);
        }
    }
}

TEST(WaveformCharacterTests, Test50PulseCharacater){
    std::array<int, 2> sample_rates = { 44100, 48000};
    std::array<float, 3> frequencies = {5000, 1000, 110};
    for (const auto& sample_rate: sample_rates){
        for (const auto& frequency: frequencies){
            auto metrics = get_metrics_at_freq(WaveShapes::Pulse, frequency, sample_rate);
            ASSERT_NEAR(metrics.rms, 1.0f, 1e-3);
            ASSERT_NEAR(metrics.peak, 1.0f, 1e-4);
            ASSERT_NEAR(metrics.mean, 0.0f, 1e-2);
        }
    }
}
TEST(WaveformCharacterTests, Test0PulseCharacater){
    std::array<int, 2> sample_rates = { 44100, 48000};
    std::array<float, 3> frequencies = {5000, 1000, 110};
    for (const auto& sample_rate: sample_rates){
        for (const auto& frequency: frequencies){
            auto metrics = get_metrics_at_freq(WaveShapes::Pulse, frequency, sample_rate, 0.0f);
            ASSERT_NEAR(metrics.rms, 1.0f, 1e-3);
            ASSERT_NEAR(metrics.peak, 1.0f, 1e-4);
            ASSERT_NEAR(metrics.mean, -1.0f, 1e-2);
        }
    }
}
TEST(WaveformCharacterTests, Test100PulseCharacater){
    std::array<int, 2> sample_rates = { 44100, 48000};
    std::array<float, 3> frequencies = {5000, 1000, 110};
    for (const auto& sample_rate: sample_rates){
        for (const auto& frequency: frequencies){
            auto metrics = get_metrics_at_freq(WaveShapes::Pulse, frequency, sample_rate, 1.0f);
            ASSERT_NEAR(metrics.rms, 1.0f, 1e-3);
            ASSERT_NEAR(metrics.peak, 1.0f, 1e-4);
            ASSERT_NEAR(metrics.mean, 1.0f, 1e-2);
        }
    }
}

TEST(WaveformCharacterTests, TestSawCharacater){
    std::array<int, 2> sample_rates = { 44100, 48000};
    std::array<float, 3> frequencies = {5000, 1000, 110};
    for (const auto& sample_rate: sample_rates){
        for (const auto& frequency: frequencies){
            auto metrics = get_metrics_at_freq(WaveShapes::Saw, frequency, sample_rate);
            ASSERT_NEAR(metrics.rms, 1.0f/sqrtf(3), 1e-3);
            ASSERT_NEAR(metrics.peak, 1.0f, 1e-4);
            ASSERT_NEAR(metrics.mean, 0.0f, 1e-1);
        }
    }

}
TEST(WaveformCharacterTests, TestTriangleCharacater){
    std::array<int, 2> sample_rates = { 44100, 48000};
    std::array<float, 3> frequencies = {5000, 1000, 110};
    for (const auto& sample_rate: sample_rates){
        for (const auto& frequency: frequencies){
            auto metrics = get_metrics_at_freq(WaveShapes::Triangle, frequency, sample_rate);
            ASSERT_NEAR(metrics.rms, 1.0f/sqrtf(3), 1e-3);
            ASSERT_NEAR(metrics.peak, 1.0f, 1e-4);
            ASSERT_NEAR(metrics.mean, 0.0f, 1e-4);
        }
    }

}

