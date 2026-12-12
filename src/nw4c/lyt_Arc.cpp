/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Arc.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: select located methods and required public private types; algorithms unchanged.
 * Modified 2026-12-12: use the retail parent-directory scan bound and upper-byte
 * tag. Reconstruct the path overloads of ARCOpenDir and ARCChangeDir against
 * the public signatures, not the numeric overloads. ARCReadDir stores the
 * entry number before the handle and retries in a loop.
 * This file is free software under GNU GPL version 3; see LICENSE.txt.
 */
#define NW_RELEASE
#include <nw/lyt/lyt_Arc.h>
#include <ctype.h>

namespace nw { namespace lyt {
struct FSTArcEntry
{
    u32    isDirAndStringOff;
    u32    parentOrPosition;
    u32    nextEntryOrLength;
};

#define entryIsDir(fstStart, i)     \
    (((fstStart[i].isDirAndStringOff & 0xff000000) == 0)? false:true)
#define stringOff(fstStart, i)      \
        (fstStart[i].isDirAndStringOff & 0x00ffffff )
#define parentDir(fstStart, i)       \
        (fstStart[i].parentOrPosition )
#define nextDir(fstStart, i)        \
        (fstStart[i].nextEntryOrLength )
#define filePosition(fstStart, i)       \
        (fstStart[i].parentOrPosition )
#define fileLength(fstStart, i)         \
        (fstStart[i].nextEntryOrLength )

bool ARCInitHandle(void* arcStart, ARCHandle* handle)
{
    FSTArcEntry*           FSTEntries;
    ARCHeader*          arcHeader;

    arcHeader = (ARCHeader*)arcStart;
    
    handle->archiveStartAddr = arcStart;
    handle->FSTStart = FSTEntries = reinterpret_cast<FSTArcEntry*>((u32)arcStart + arcHeader->fstStart);
    handle->fileStart = (void*)((u32)arcStart + arcHeader->fileStart);

    handle->entryNum = nextDir(FSTEntries, 0);
    handle->FSTStringStart = reinterpret_cast<wchar_t*>(&(FSTEntries[handle->entryNum]));
    handle->FSTLength = (u32)arcHeader->fstSize;
    handle->currDir = 0;

    return true;
}

bool ARCFastOpen(ARCHandle* handle, s32 entrynum, ARCFileInfo* af)
{
    FSTArcEntry*           FSTEntries;

    FSTEntries = (FSTArcEntry*)handle->FSTStart;


    if ((entrynum < 0) || (entrynum >= static_cast<s32>(handle->entryNum)) || entryIsDir(FSTEntries, entrynum))
    {
        return false;
    }

    af->handle = handle;
    af->startOffset = filePosition(FSTEntries, entrynum);
    af->length = fileLength(FSTEntries, entrynum);

    return true;
}

/* Keep the upstream inline byte-offset conversion and independent advancing
 * cursors in isSame; ARMCC folds both into the path search. */
inline wchar_t* GetStringPtr(wchar_t* strings, size_t byteOffset)
{
    return reinterpret_cast<wchar_t*>(reinterpret_cast<u8*>(strings) + byteOffset);
}

static bool isSame(const wchar_t* path, const wchar_t* string)
{
    while (*string != L'\0')
    {
        /* The retail comparator uses narrow tolower on both wide cursors.
         * [INFERENCE] Compared characters must fit the unsigned-char domain. */
        if (tolower(*path++) != tolower(*string++))
            return false;
    }
    return *path == L'/' || *path == L'\0';
}

bool ARCOpenDir(ARCHandle* handle, const wchar_t* path, ARCDir* dir)
{
    s32 index = ARCConvertPathToEntrynum(handle, path);
    const FSTArcEntry* entries = static_cast<const FSTArcEntry*>(handle->FSTStart);
    if (index >= 0 && entryIsDir(entries, index))
    {
        dir->handle = handle;
        dir->entryNum = index;
        dir->location = index + 1;
        dir->next = nextDir(entries, index);
        return true;
    }
    return false;
}

bool ARCChangeDir(ARCHandle* handle, const wchar_t* path)
{
    s32 index = ARCConvertPathToEntrynum(handle, path);
    const FSTArcEntry* entries = static_cast<const FSTArcEntry*>(handle->FSTStart);
    if (index >= 0 && entryIsDir(entries, index))
    {
        handle->currDir = index;
        return true;
    }
    return false;
}

bool ARCReadDir(ARCDir* dir, ARCDirEntry* entry)
{
    ARCHandle* handle = dir->handle;
    const FSTArcEntry* entries = static_cast<const FSTArcEntry*>(handle->FSTStart);
    u32 i = dir->location;
    for (;;)
    {
        if (!(dir->entryNum < i && i < dir->next))
            return false;
        entry->entryNum = i;
        entry->handle = handle;
        entry->isDir = entryIsDir(entries, i);
        entry->name = GetStringPtr(handle->FSTStringStart, stringOff(entries, i));
        if (entry->name[0] != L'.' || entry->name[1] != L'\0')
            break;
        ++i;
    }
    dir->location = entryIsDir(entries, i) ? nextDir(entries, i) : i + 1;
    return true;
}

s32 ARCConvertPathToEntrynum(ARCHandle* handle, const wchar_t* pathPtr)
{
    const wchar_t* ptr;
    wchar_t* stringPtr;
    bool isDir;
    s32 length;
    u32 dirLookAt = handle->currDir;
    u32 i;
    FSTArcEntry* entries = static_cast<FSTArcEntry*>(handle->FSTStart);
    for (;;)
    {
        if (*pathPtr == L'\0')
            return static_cast<s32>(dirLookAt);
        else if (*pathPtr == L'/')
        {
            dirLookAt = 0;
            ++pathPtr;
            continue;
        }
        else if (*pathPtr == L'.')
        {
            if (pathPtr[1] == L'.')
            {
                if (pathPtr[2] == L'/')
                {
                    dirLookAt = parentDir(entries, dirLookAt);
                    pathPtr += 3;
                    continue;
                }
                else if (pathPtr[2] == L'\0')
                    return parentDir(entries, dirLookAt);
            }
            else if (pathPtr[1] == L'/')
            {
                pathPtr += 2;
                continue;
            }
            else if (pathPtr[1] == L'\0')
                return static_cast<s32>(dirLookAt);
        }

        for (ptr = pathPtr; *ptr != L'\0' && *ptr != L'/'; ++ptr) {}
        isDir = *ptr != L'\0';
        length = static_cast<s32>(ptr - pathPtr);
        ptr = pathPtr;

        for (i = dirLookAt + 1; i < nextDir(entries, dirLookAt);
             i = entryIsDir(entries, i) ? nextDir(entries, i) : i + 1)
        {
        dot:
            /* Keep the public source's explicit bool comparisons: ARMCC
             * schedules this guard differently in its shortened form. */
            if (entryIsDir(entries, i) == false && isDir == true)
                continue;
            stringPtr = GetStringPtr(handle->FSTStringStart, stringOff(entries, i));
            if (stringPtr[0] == L'.' && stringPtr[1] == L'\0')
            {
                /* ORIGINAL BUG: if '.' is the last child, retrying here
                 * examines the entry at the parent end without a bounds check. */
                ++i;
                goto dot;
            }
            if (isSame(ptr, stringPtr))
                goto next_hier;
        }
        return -1;
    next_hier:
        if (!isDir)
            return i;
        dirLookAt = i;
        pathPtr += length + 1;
    }
}

} }
