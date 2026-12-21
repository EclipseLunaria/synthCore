#include "osynth/synthNode.h"
#include "osynth/config.h"
using namespace OSynth::Core;
OSynth::Core::SynthNode::SynthNode(SynthNode *parent)
{
    m_parent = parent;
}


SynthNode::SynthNode(int sample_rate, SynthNode *parent){
    m_sample_rate = sample_rate;
    m_parent = parent;
}

SynthNode *SynthNode::getParent()
{
    return nullptr;
}

int SynthNode::getSampleRate()
{
    if (m_sample_rate) return m_sample_rate;

    return m_parent ? m_parent->getSampleRate() : Config::get_global_sample_rate();
}
