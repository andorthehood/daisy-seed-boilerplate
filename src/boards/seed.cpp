#include "../board.h"
#include "daisy_seed.h"

namespace
{
daisy::DaisySeed hw;
}

namespace board
{
void Init()
{
    hw.Init();
    hw.SetAudioBlockSize(4);
}

void StartAudio(daisy::AudioHandle::AudioCallback callback)
{
    hw.StartAudio(callback);
}

void ProcessControls()
{
}
}
