#include "../board.h"
#include "daisy_field.h"

namespace
{
daisy::DaisyField hw;
}

namespace board
{
void Init()
{
    hw.Init();
    hw.SetAudioBlockSize(48);

    hw.gate_out.Write(false);
    hw.SetCvOut1(0);
    hw.SetCvOut2(0);
    hw.display.Fill(false);
    hw.display.Update();
    hw.led_driver.SetAllTo(0.0f);
    hw.led_driver.SwapBuffersAndTransmit();

    hw.StartAdc();
}

void StartAudio(daisy::AudioHandle::AudioCallback callback)
{
    hw.StartAudio(callback);
}

void ProcessControls()
{
    hw.ProcessAllControls();
}
}
