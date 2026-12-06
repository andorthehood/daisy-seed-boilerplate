#pragma once

#include "hid/audio.h"

namespace board
{
void Init();
void StartAudio(daisy::AudioHandle::AudioCallback callback);
void ProcessControls();
}
