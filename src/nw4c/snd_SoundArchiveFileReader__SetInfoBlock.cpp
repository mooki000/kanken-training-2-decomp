/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_SoundArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no out-of-class definition of any SoundArchiveFileReader member (it has no
 * sources/libraries/snd/snd_SoundArchiveFileReader.cpp). Written for this project 2026-12-10 from
 * the original's behaviour at 0x001470bc: the info-block body follows the block header of the
 * INFO block that was loaded. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

void SoundArchiveFileReader::SetInfoBlock(const void* infoBlock)
{
    m_pInfoBlockBody = &reinterpret_cast<const SoundArchiveFile::InfoBlock*>(infoBlock)->body;
}

} // namespace internal
} // namespace snd
} // namespace nw
