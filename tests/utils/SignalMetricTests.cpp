#include <gtest/gtest.h>
#include <cmath>
#include "SignalMetrics.h"
using namespace OSynth::Core::Support;

TEST(SignalMetricTests, TestRMSCalculation){
    const int buffer_size = 1000;
    float buffer[buffer_size];
    for (int i = 0; i < buffer_size; ++i) {
        buffer[i] = (i % 2 == 0) ? 1.0f : -1.0f;
    }

    float rms = calc_rms(buffer, buffer_size);
    ASSERT_NEAR(rms, 1.0f, 1e-3);
}

// Tests for metrics tests against sine wave

TEST(SignalMetricTests, TestSineRMSCalculation){
    const int buffer_size = 1000;
    float buffer[buffer_size];
    for (int i = 0; i < buffer_size; i++){
        buffer[i] = sinf(i);
    }

    float rms = calc_rms(buffer, buffer_size);

    ASSERT_NEAR(rms, 1/sqrtf(2), 1e-3);
}

TEST(SignalMetricTests, TestSineMeanCalculation){
    const int buffer_size = 1000;
    float buffer[buffer_size];
    for (int i = 0; i < buffer_size; i++){
        buffer[i] = sinf(i);
    }

    float rms = calc_mean(buffer, buffer_size);

    ASSERT_NEAR(rms, 0.0f, 1e-3);

}

TEST(SignalMetricTests, TestSineMinMaxCalculation){
    const int buffer_size = 1000;
    float buffer[buffer_size];
    for (int i = 0; i < buffer_size; i++){
        buffer[i] = sinf(i);
    }

    float min = calc_min(buffer, buffer_size);
    float max = calc_max(buffer, buffer_size);
    ASSERT_NEAR(min, -1.0, 1e-3);
    ASSERT_NEAR(max, 1.0, 1e-3);

}