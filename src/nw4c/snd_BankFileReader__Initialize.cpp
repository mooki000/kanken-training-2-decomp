/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_BankFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected the body of the BankFileReader constructor with its file-local
 * IsValidFileHeader and version constants, as the retail out-of-line Initialize (0x0015276c): a
 * NULL file is ignored, the two version checks of IsValidFileHeader are one unsigned range test, as
 * in the original, and a valid file also sets m_IsInitialized. ORIGINAL BUG: as upstream, a missing
 * info block still yields an invalid body pointer. Replaces the accepted C provider. [INFERENCE]
 * member name. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_BankFileReader.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{

const u32 SUPPORTED_FILE_VERSION = 0x01000000;
const u32 CURRENT_FILE_VERSION   = 0x01000100;

bool IsValidFileHeader(const void* bankFile)
{
    const ut::BinaryFileHeader* header = reinterpret_cast<const ut::BinaryFileHeader*>(bankFile);

    if (header->signature != BankFileReader::SIGNATURE_FILE)
    {
        return false;
    }
    return header->version - SUPPORTED_FILE_VERSION <= CURRENT_FILE_VERSION - SUPPORTED_FILE_VERSION;
}

} // namespace

void BankFileReader::Initialize(const void* bankFile)
{
    if (bankFile == NULL)
    {
        return;
    }
    if (!IsValidFileHeader(bankFile))
    {
        return;
    }

    m_pHeader = reinterpret_cast<const BankFile::FileHeader*>(bankFile);
    // ORIGINAL BUG: a missing info block yields an invalid body pointer.
    const BankFile::InfoBlock* infoBlock = m_pHeader->GetInfoBlock();
    m_IsInitialized = true;
    m_pInfoBlockBody = &infoBlock->body;
}

} // namespace internal
} // namespace snd
} // namespace nw
