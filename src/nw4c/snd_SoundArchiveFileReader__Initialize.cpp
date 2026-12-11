/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_SoundArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no out-of-class definition of any SoundArchiveFileReader member (it has no
 * sources/libraries/snd/snd_SoundArchiveFileReader.cpp). Written for this project 2026-12-10 from
 * the original's behaviour at 0x00147054: a CSAR file whose version lies in
 * [0x02000000, 0x02030200] has its file header copied into the reader; anything else is ignored.
 * The file-local IsValidFileHeader follows the form of the sibling readers' upstream helpers
 * (e.g. snd_WaveArchiveFileReader.cpp), with the two version tests written as one unsigned range
 * test, as in the original (the same spelling as the accepted BankFileReader units; output-shaping:
 * two separate tests MISMATCH under all three profiles). GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{

const u32 SUPPORTED_FILE_VERSION = 0x02000000;
const u32 CURRENT_FILE_VERSION   = 0x02030200;

bool IsValidFileHeader(const void* soundArchiveData)
{
    const ut::BinaryFileHeader& header = *reinterpret_cast<const ut::BinaryFileHeader*>(soundArchiveData);

    if (header.signature != SoundArchiveFileReader::SIGNATURE_FILE)
    {
        return false;
    }
    return header.version - SUPPORTED_FILE_VERSION <= CURRENT_FILE_VERSION - SUPPORTED_FILE_VERSION;
}

} // namespace

void SoundArchiveFileReader::Initialize(const void* soundArchiveData)
{
    NW_NULL_ASSERT(soundArchiveData);
    if (!IsValidFileHeader(soundArchiveData))
    {
        return;
    }

    m_Header = *reinterpret_cast<const SoundArchiveFile::FileHeader*>(soundArchiveData);
}

} // namespace internal
} // namespace snd
} // namespace nw
