/* nn::snd::CTR::FlushDataCache forwards to the DSP data-cache flush (func_00183034);
 * the binary reaches it by falling through. Native adoption of the former C provider.
 * [INFERENCE] The DSP-side result is discarded at this declaration (void in nn/snd.h). */
#include <preinclude.h>
#include "nn/snd.h"
#include "game/audio_dsp.h"

namespace nn {
namespace snd {
namespace CTR {

void FlushDataCache(uptr address, size_t size)
{
    func_00183034(reinterpret_cast<void*>(address), size);
}

} // namespace CTR
} // namespace snd
} // namespace nn
