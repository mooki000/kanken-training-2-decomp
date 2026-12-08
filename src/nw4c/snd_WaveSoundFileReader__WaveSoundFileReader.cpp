/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected the WaveSoundFileReader constructor with the file-local
 * IsValidFileHeader and version constants; the two version checks of IsValidFileHeader are one
 * unsigned range test, as in the original; otherwise unchanged (the assertion is empty in this
 * build). Replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveSoundFileReader.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{

const u32 SUPPORTED_FILE_VERSION = 0x01000000;
const u32 CURRENT_FILE_VERSION = 0x01000100;

bool IsValidFileHeader(const void* bankFile)
{
    const ut::BinaryFileHeader* header = reinterpret_cast<const ut::BinaryFileHeader*>(bankFile);

    if (header->signature != WaveSoundFileReader::SIGNATURE_FILE)
    {
        return false;
    }
    return header->version - SUPPORTED_FILE_VERSION <= CURRENT_FILE_VERSION - SUPPORTED_FILE_VERSION;
}

} // namespace

WaveSoundFileReader::WaveSoundFileReader(const void* waveSoundFile):
    m_pHeader(NULL),
    m_pInfoBlockBody(NULL)
{
    NW_NULL_ASSERT(waveSoundFile);

    if (!IsValidFileHeader(waveSoundFile))
    {
        return;
    }

    m_pHeader = reinterpret_cast<const WaveSoundFile::FileHeader*>(waveSoundFile);

    const WaveSoundFile::InfoBlock* infoBlock = m_pHeader->GetInfoBlock();
    if (infoBlock == NULL)
    {
        return;
    }
    m_pInfoBlockBody = &infoBlock->body;
}

} // namespace internal
} // namespace snd
} // namespace nw
