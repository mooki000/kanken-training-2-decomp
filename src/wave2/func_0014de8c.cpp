#include <preinclude.h>
#include <nn/snd.h>

// [INFERENCE] Both Channel and StreamChannel construct 0x18-byte elements
// here. Initializing the contents is a separate operation (0017da3c).
nn::snd::CTR::WaveBuffer::WaveBuffer()
{
}
