#include "osynth/engine.h"

using namespace OSynth::Core;

int main()
{
    OscillatorEngine engine = OscillatorEngine(44100);
    auto & queue = engine.getQueue();
    queue.push(Commands::SetFrequency(440.0));
    queue.push(Commands::SetGain(1.0));

    volatile float * volatileBuffer = engine.getBuffer();
    while (true)
    {
        volatileBuffer = engine.getBuffer();
    }

    return 0;
}