#pragma once

namespace OSynth::Core::Support{
    class FrequencyEstimator {
        private:
        float m_crossings = 0;
        int m_samples = 0;
        float m_last_value = 0.0f;
        int m_sample_rate;
        public:
        FrequencyEstimator(int sample_rate): m_sample_rate(sample_rate) {}

        void reset() {
            m_crossings = 0;
            m_samples = 0;
        }
        float get_frequency(){
            if (m_samples == 0) return 0.0f;
            return (m_crossings / 2.0f) * m_sample_rate / (float) m_samples;
        }
        int sample_count(){
            return m_samples;
        }
        int sample_rate(){
            return m_sample_rate;
        }
        int get_crossings(){
            return m_crossings;
        }

        void ingest_samples(float * buffer, int nsamples){
            
            for (int i = 0; i < nsamples; i++){
                float sample = buffer[i];
                // Detect zero crossings
                if (m_last_value == 0 && sample != 0) {
                    m_crossings++;
                }
                else if (m_last_value > 0 && sample < 0) {
                    m_crossings++;
                }
                else if (m_last_value < 0 && sample > 0){
                    m_crossings++;
                }

                m_samples++;
                m_last_value = sample;
            }

        }
    };
}