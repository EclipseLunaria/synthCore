#include "osynth/engine.h"

using namespace OSynth::Core;
using namespace OSynth::Core::Commands;

// Probes the OSynth Library for checking the references pulled at linking and compile time
int main()
{
    OscillatorEngine engine = OscillatorEngine(44100);
    auto & queue = engine.getQueue();
    queue.push(Commands::SetFrequency({440.0f}));
    queue.push(Commands::SetGain({1.0f}));

    volatile float * volatileBuffer = engine.getBuffer();
    while (true)
    {
        engine.renderBuffer(OSynth::Core::Config::MAX_BLOCK_SIZE);
        volatileBuffer = engine.getBuffer();
    }

}