#pragma once
#include <string_view>

#include "osynth/utils.h"

namespace OSynth::Core::Config
{

    const int BYTE = 1;
    const int KILOBYTE = 1024;
    const int MEGABYTE = 1024 * KILOBYTE;
    // constant values

    struct SynthConfig
    {
        std::string_view build_profile;
        int max_voices;
        int max_block_size;
        int wavetable_length;
        int oversampling_factor;
        int command_queue_size;
        int cache_line_size;
        int voice_count;
    };

    constexpr SynthConfig get_build_profile()
    {
#ifndef OSYNTH_BUILD_PROFILE
#define OSYNTH_BUILD_PROFILE "full"
#endif

        constexpr std::string_view build_profile = OSYNTH_BUILD_PROFILE;
        if constexpr (build_profile == "lite")
        {
            return {
                .build_profile = std::string_view("lite"),
                .max_voices = 16,
                .max_block_size = 256,
                .wavetable_length = 512,
                .oversampling_factor = 1,
                .command_queue_size = 4 * KILOBYTE,
                .cache_line_size = 32,
                .voice_count = 4};
        }
        else
        {
            return {
                .build_profile = std::string_view("full"),
                .max_voices = 64,
                .max_block_size = 1024,
                .wavetable_length = 1024,
                .oversampling_factor = 2,
                .command_queue_size = 1 * MEGABYTE,
                .cache_line_size = 64,
                .voice_count = 16};
        }
    }

    // Definitions for Configuration constants

// create constant variables with the appropriate SynthConfig based on the build profile
#ifdef OSYNTH_MAX_VOICES
    static_assert(Utils::is_positive_integer(OSYNTH_MAX_VOICES), "OSYNTH_MAX_VOICES is expected to be a positive number");
    inline const int MAX_VOICES = MAX_VOICES;
#else
    inline const int MAX_VOICES = get_build_profile().max_voices;
#endif

#ifdef OSYNTH_MAX_BLOCK_SIZE
    static_assert(Utils::is_positive_integer(OSYNTH_MAX_BLOCK_SIZE), "OSYNTH_MAX_BLOCK_SIZE is expected to be a positive number");
    inline const int MAX_BLOCK_SIZE = OSYNTH_MAX_BLOCK_SIZE;
#else
    inline const int MAX_BLOCK_SIZE = get_build_profile().max_block_size;
#endif

#ifdef OSYNTH_WAVETABLE_LENGTH
    static_assert(Utils::is_power_of_two(OSYNTH_WAVETABLE_LENGTH), "OSYNTH_WAVETABLE_LENGTH is expected to be a power of 2");
    inline const int WAVETABLE_LENGTH = WAVETABLE_LENGTH;
#else
    inline const int WAVETABLE_LENGTH = get_build_profile().wavetable_length;
#endif

#ifdef OSYNTH_OVERSAMPLING_FACTOR
    static_assert(Utils::is_positive_integer(OSYNTH_OVERSAMPLING_FACTOR), "OSYNTH_OVERSAMPLING FACTOR is expected to be a positive number");
    inline const int OVERSAMPLING_FACTOR = OVERSAMPLING_FACTOR;
#else
    inline const int OVERSAMPLING_FACTOR = get_build_profile().oversampling_factor;
#endif

#ifdef OSYNTH_COMMAND_QUEUE_SIZE
    static_assert(Utils::is_power_of_two(OSYNTH_COMMAND_QUEUE_SIZE), "OSYNTH_COMMAND_QUEUE_SIZE is expected to be a power of 2");
    inline const int COMMAND_QUEUE_SIZE = COMMAND_QUEUE_SIZE;
#else
    inline const int COMMAND_QUEUE_SIZE = get_build_profile().command_queue_size;
#endif

#ifdef OSYNTH_CACHE_LINE_SIZE
    static_assert(Utils::is_power_of_two(OSYNTH_CACHE_LINE_SIZE), "OSYNTH_CACHE_LINE_SIZE is expected to be a power of 2");
    inline const int CACHE_LINE_SIZE = OSYNTH_CACHE_LINE_SIZE;
#else
    inline const int CACHE_LINE_SIZE = get_build_profile().cache_line_size;
#endif

    // Global Sample Rate functions
    int get_global_sample_rate();
    void set_global_sample_rate(int sample_rate);

} // namespace OSynthCore::Config
