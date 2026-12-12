/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Util.cpp:752
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: GetByteBySample only, debug assertion omitted.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_Util.h>

namespace nw { namespace snd { namespace internal {

unsigned long Util::GetByteBySample(unsigned long samples, SampleFormat format)
{
    unsigned long byte = 0;
    unsigned long frac;

    switch (format)
    {
    case SAMPLE_FORMAT_DSP_ADPCM:
        byte = (samples / 14) * 8;
        frac = samples % 14;
        if (frac != 0)
        {
            byte += ((frac + 1) >> 1) + 1;
        }
        break;

    case SAMPLE_FORMAT_PCM_S8:
        byte = samples;
        break;

    case SAMPLE_FORMAT_PCM_S16:
        byte = samples << 1;
        break;

    default:
        break;
    }

    return byte;
}

} } } // namespace nw::snd::internal
