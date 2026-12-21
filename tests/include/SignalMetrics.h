#pragma once
#include <cmath>

namespace OSynth::Core::Support {
    
    inline float calc_mean(float * buffer, int n){
        float sum = 0.0f;
        for (int i = 0; i < n; i++){
            sum += buffer[i];
        }
        return sum / n;
    }

    inline float calc_min(float * buffer, int n){
        float min = buffer[0];
        for (int i = 1; i < n; i++){
            if (min > buffer[i]){
                min = buffer[i];
            }
        }
        return min;
    }
    inline float calc_max(float * buffer, int n){
        float max = buffer[0];
        for (int i = 1; i < n; i++){
            if(max < buffer[i]) max = buffer[i];
        }
        return max;
    }
    
    inline float calc_peak(float * buffer, int n){
        float peak = buffer[0];
        for (int i = 1; i < n; i++){
            if (peak < abs(buffer[i])){
                peak = abs(buffer[i]);
            }
        }
        return peak;
    }

    inline float calc_rms(float * buffer, int n){
        float sum = 0;
        for (int i = 0; i < n; i++){
            sum = sum + (buffer[i] * buffer[i]);
        }
        return sqrtf(sum/n);
    }


}