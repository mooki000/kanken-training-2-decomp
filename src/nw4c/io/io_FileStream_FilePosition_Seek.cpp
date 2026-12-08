/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/io/io_FileStream.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-08: select FileStream::FilePosition::Seek and, as an inline same-TU helper,
 * FilePosition::Skip (retail inlines it here; its out-of-line copy is credited at 0x001c5d94
 * with the same body); algorithms unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/io/io_FileStream.h>
#include <nw/ut/ut_Inlines.h>

namespace nw {
namespace io {

inline u32 FileStream::FilePosition::Skip(s32 offset)
{
    if (offset != 0)
    {
        /* ORIGINAL BUG: unsigned addition wraps before the 64-bit clamp. */
        s64 position = m_Position + offset;

        position = ut::Clamp(position, static_cast<s64>(0), static_cast<s64>(m_FileSize));

        m_Position = static_cast<u32>(position);
    }
    return m_Position;
}

void FileStream::FilePosition::Seek(s32 offset, u32 origin)
{
    switch (origin)
    {
    case FILE_STREAM_SEEK_BEGIN:
        m_Position = 0;
        break;
    case FILE_STREAM_SEEK_CURRENT:
        break;
    case FILE_STREAM_SEEK_END:
        m_Position = m_FileSize;
        break;
    }
    (void)this->Skip(offset);
}

}
}
