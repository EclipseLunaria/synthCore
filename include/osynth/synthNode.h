#pragma once
namespace OSynth::Core
{

    class Parameter;
    class SynthNode
    {
        SynthNode *m_parent = nullptr;
        int m_sample_rate = 0;

    public:
        SynthNode(SynthNode *parent = nullptr);
        SynthNode(int sample_rate, SynthNode *parent = nullptr);
        /// @brief Gets the parent node of the synth node.
        /// @return parent synth node.
        SynthNode *getParent();

        /// @brief gets the sample rate for the synth node tree. If the parent node is not defined use global sample rate.
        /// @return
        int getSampleRate();

        virtual void initialize() {}
        virtual void reset() {}
        virtual void update() {}
    };
}