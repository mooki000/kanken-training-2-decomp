/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: the file-local DEFAULT_ADSHR_CURVE constant is the shared static member
 * WaveSoundFile::DEFAULT_ADSHR_CURVE (retail object 0x0024380a); this unit holds only its
 * definition, whose dynamic initializer is the credited function 0x0021443c.
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveSoundFile.h>

namespace nw {
namespace snd {
namespace internal {

const AdshrCurve WaveSoundFile::DEFAULT_ADSHR_CURVE(
    127,
    127,
    127,
    127,
    127
);

} // namespace internal
} // namespace snd
} // namespace nw
