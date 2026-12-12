#include <preinclude.h>
#include <nn/snd.h>
#include <string.h>

// [INFERENCE] Initializer used by the stream and channel queueing paths.
// The separate status assignment follows the retail full-buffer clear.
void nn::snd::CTR::InitializeWaveBuffer(WaveBuffer* buffer)
{
    memset(buffer, 0, sizeof(*buffer));
    buffer->status = WaveBuffer::STATUS_FREE;
}
