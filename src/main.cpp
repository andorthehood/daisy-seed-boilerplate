#include "board.h"

using namespace daisy;

static void Callback(AudioHandle::InputBuffer in,
                     AudioHandle::OutputBuffer out,
                     size_t size)
{
    board::ProcessControls();
    for (size_t i = 0; i < size; ++i)
    {
        out[0][i] = in[0][i]; // Left channel
        out[1][i] = in[1][i]; // Right channel
    }
}

int main(void)
{
    board::Init();
    board::StartAudio(Callback);
    while (1)
    {
    }
}
