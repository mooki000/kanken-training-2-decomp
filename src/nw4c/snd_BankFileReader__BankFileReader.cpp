/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_BankFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected the BankFileReader constructor in the retail form: the members
 * (with the retail m_IsInitialized) are cleared and the body of the retail Initialize (0x0015276c),
 * written inline here, attaches a valid file; the two version checks of IsValidFileHeader are one
 * unsigned range test, as in the original (upstream's two tests MISMATCH under all three profiles).
 * GNU GPL v3; see LICENSE.txt.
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

inline void BankFileReader::Initialize(const void* bankFile)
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

BankFileReader::BankFileReader(const void* bankFile):
    m_pHeader(NULL), m_pInfoBlockBody(NULL), m_IsInitialized(false)
{
    Initialize(bankFile);
}

} // namespace internal
} // namespace snd
} // namespace nw
