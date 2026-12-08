/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_SoundArchive.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: public header unchanged except standalone relative include paths
 * Modified 2026-12-07: retail layout and members (claude-snd provider adoption): parameters
 *   hook pointer at +0x08 and the internal::SoundArchiveParametersHook class (absent upstream);
 *   StreamSoundInfo2 with detail_ReadStreamSoundInfo2; SoundArchivePlayerInfo::streamBufferTimes;
 *   GroupInfo::groupFileSize (cleared by its constructor); retail detail_OpenFileStream, OpenExtStream and
 *   OpenExtStreamImpl signatures.
 * Modified 2026-12-08: retail size 0x11c: twelve bytes of lock storage at +0x110 after
 *   m_FileBlockOffset (c042-snd-native-family-r2).
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_SOUND_ARCHIVE_H_
#define NW_SND_SOUND_ARCHIVE_H_

#include "snd_Util.h"
#include "snd_Global.h"
#include "snd_Config.h"

namespace nw {
namespace io {
    class FileStream;
}
namespace snd {
namespace internal {

class SoundArchiveFileReader;
class SoundArchiveParametersHook;

} // namespace internal

class SoundArchive
{
public:
    typedef u32 ItemId;

    static const ItemId INVALID_ID = 0xffffffff;

    typedef ItemId FileId;
    typedef ItemId StringId;

    enum SoundType
    {
        SOUND_TYPE_INVALID,
        SOUND_TYPE_SEQ,
        SOUND_TYPE_STRM,
        SOUND_TYPE_WAVE
    };

    struct SoundInfo
    {
        FileId fileId;
        ItemId playerId;

        int actorPlayerId;

        int playerPriority;
        int volume;
        u8 panMode;
        u8 panCurve;
        bool isFrontBypass;
    };

    struct Sound3DInfo
    {
        enum DecayCurve
        {
            DECAY_CURVE_LOG    = 1,
            DECAY_CURVE_LINEAR = 2
        };

        enum FlagCtrl
        {
            FLAG_CTRL_VOLUME   = (1 << 0),
            FLAG_CTRL_PRIORITY = (1 << 1),
            FLAG_CTRL_PAN      = (1 << 2),
            FLAG_CTRL_SPAN     = (1 << 3),
            FLAG_CTRL_FILTER   = (1 << 4)
        };

        u32 flags;          
        f32 decayRatio;
        u8 decayCurve;
        u8 dopplerFactor;
    };

    static const u32 SEQ_BANK_MAX = nw::snd::SEQ_BANK_MAX;

    struct SequenceSoundInfo
    {
        u32 startOffset;
        u32 bankIds[SEQ_BANK_MAX];

        u32 allocateTrackFlags;
        u8  channelPriority;
        bool isReleasePriorityFix;

        SequenceSoundInfo(): 
            startOffset(0), 
            allocateTrackFlags(0), 
            channelPriority(0), 
            isReleasePriorityFix(false)
        {
            for (u32 i = 0; i < SEQ_BANK_MAX; i++)
                bankIds[i] = INVALID_ID;
        }
    };

    static const u32 STRM_TRACK_NUM = internal::STRM_TRACK_NUM;

    struct StreamSoundTrackInfo
    {
        u8 volume;
        u8 pan;
        u8 span;
        u8 flags;
        u8 mainSend;
        u8 fxSend[AUX_BUS_NUM];
        u8 lpfFreq;
        u8 biquadType;
        u8 biquadValue;
        u8 channelCount;
        u8 globalChannelIndex[WAVE_CHANNEL_MAX];
    };

    struct StreamSoundInfo
    {
        u16 allocTrackCount;
        u16 allocChannelCount;
        StreamSoundTrackInfo trackInfo[4];
        f32 pitch;
        u8 mainSend;
        u8 fxSend[AUX_BUS_NUM];
        u8 streamType;
        u32 prefetchFileId;

        StreamSoundInfo(): 
            allocTrackCount(0),
            allocChannelCount(0)
        {
        }
    };

    struct WaveSoundInfo
    {
        u32     index;
        u32     allocTrackCount;
        u8      channelPriority;
        bool    isReleasePriorityFix;

        WaveSoundInfo(): 
            allocTrackCount(0), 
            channelPriority(0), 
            isReleasePriorityFix(false)
        {
        }
    };

    // Retail: loop settings of a stream sound, from StreamSoundExtension (archive version
    // 0x02030100 and later) or the legacy option word (SoundArchiveFileReader::
    // ReadStreamSoundInfo2, 0x001f2e3c). [INFERENCE] names.
    struct StreamSoundInfo2
    {
        bool isLoop;
        u32  loopStartFrame;
        u32  loopEndFrame;
    };

    struct BankInfo
    {
        FileId fileId;

        BankInfo(): 
            fileId(INVALID_ID) 
        {
        }
    };

    struct PlayerInfo
    {
        int playableSoundMax;
        u32 playerHeapSize;

        PlayerInfo(): 
            playableSoundMax(0),
            playerHeapSize(0) 
        {
        }
    };

    struct SoundGroupInfo
    {
        ItemId startId;
        ItemId endId;
        const internal::Util::Table<ut::ResU32>* fileIdTable;

        SoundGroupInfo(): 
            startId(INVALID_ID),
            endId(INVALID_ID),
            fileIdTable(NULL) 
        {
        }
    };

    struct SoundArchivePlayerInfo
    {
        int sequenceSoundMax;
        int sequenceTrackMax;
        int streamSoundMax;
        int streamTrackMax;
        int streamChannelMax;
        int waveSoundMax;
        int waveTrackMax;
        // Retail: archive SoundArchivePlayerInfo::streamBufferTimes, 1 for archives older
        // than 0x02030200 (0x0014a3c4). [INFERENCE] name
        int streamBufferTimes;
    };

    struct WaveArchiveInfo
    {
        u32  fileId;
        u32  waveCount;
        bool isLoadIndividual;
        u8   padding1;
        u16  padding2;

        WaveArchiveInfo(): 
            fileId(INVALID_ID), 
            isLoadIndividual(false) 
        {
        }
    };

    struct GroupInfo
    {
        FileId fileId;
        // Retail: size of the group file when it is stored inside the archive, else
        // 0xffffffff (SoundArchiveFileReader::ReadGroupInfo, 0x001f2b04); the constructor
        // clears it (SoundArchiveLoader::detail_GetFileAddressByItemId, 0x0016a29c). [INFERENCE] name
        u32 groupFileSize;
        GroupInfo(): 
            fileId(INVALID_ID),
            groupFileSize(0)
        {
        }
    };

    struct FileInfo
    {
        u32 fileSize;
        u32 offsetFromFileBlockHead;
        const char* externalFilePath;

        FileInfo(): 
            fileSize(0xffffffff),
            offsetFromFileBlockHead(0xffffffff),
            externalFilePath(NULL)
        {
        }
    };

public:
    static const int FILE_PATH_MAX  = 256;

    SoundArchive();
    
    virtual ~SoundArchive();
    virtual const void* detail_GetFileAddress(FileId fileId) const = 0;
    virtual size_t detail_GetRequiredStreamBufferSize() const = 0;

    void Initialize(internal::SoundArchiveFileReader* fileReader);
    void Finalize();

    bool IsAvailable() const;
    u32 GetSoundCount() const;
    u32 GetGroupCount() const;
    u32 GetPlayerCount() const;
    u32 GetSoundGroupCount() const;
    u32 GetBankCount() const;
    u32 GetWaveArchiveCount() const;
    SoundArchive::SoundType GetSoundType(ItemId soundId) const;

    u32 detail_GetFileCount() const;
    const internal::Util::Table<u32>* detail_GetWaveArchiveIdTable(ItemId id) const;

    const char* GetItemLabel(ItemId id) const;
    ItemId GetItemId(const char* pLabel) const;
    FileId GetItemFileId(ItemId id) const;
    FileId GetItemPrefetchFileId(ItemId id) const;

    static ItemId GetSoundIdFromIndex(u32 index)
    {
        return internal::Util::GetMaskedItemId(index, internal::ItemType_Sound);
    }

    static ItemId GetSoundGroupIdFromIndex(u32 index)
    {
        return internal::Util::GetMaskedItemId(index, internal::ItemType_SoundGroup);
    }

    static ItemId GetBankIdFromIndex(u32 index)
    {
        return internal::Util::GetMaskedItemId(index, internal::ItemType_Bank);
    }

    static ItemId GetPlayerIdFromIndex(u32 index)
    {
        return internal::Util::GetMaskedItemId(index, internal::ItemType_Player);
    }

    static ItemId GetWaveArchiveIdFromIndex(u32 index)
    {
        return internal::Util::GetMaskedItemId(index, internal::ItemType_WaveArchive);
    }

    static ItemId GetGroupIdFromIndex(u32 index)
    {
        return internal::Util::GetMaskedItemId(index, internal::ItemType_Group);
    }

    bool ReadSoundInfo(ItemId soundId, SoundInfo* info) const;
    bool ReadSequenceSoundInfo(ItemId soundId, SequenceSoundInfo* info) const;
    bool ReadBankInfo(ItemId bankId, BankInfo* info) const;
    bool ReadPlayerInfo(ItemId playerId, PlayerInfo* info) const;
    bool ReadSoundArchivePlayerInfo(SoundArchivePlayerInfo* info) const;
    bool ReadSound3DInfo(ItemId soundId, Sound3DInfo* info) const;
    bool ReadWaveArchiveInfo(ItemId warcId, WaveArchiveInfo* info) const;

    bool detail_ReadStreamSoundInfo(ItemId soundId, StreamSoundInfo* info) const;
    bool detail_ReadStreamSoundInfo2(ItemId soundId, StreamSoundInfo2* info) const; // retail, 0x001f17a8 [INFERENCE] name
    bool detail_ReadWaveSoundInfo(ItemId soundId, WaveSoundInfo* info) const;
    bool detail_ReadSoundGroupInfo(ItemId groupId, SoundGroupInfo* info) const;
    bool detail_ReadGroupInfo(ItemId groupId, GroupInfo* info) const;
    bool detail_ReadFileInfo(FileId fileId, FileInfo* info) const;
    // Retail signature (0x00181eac): an external file opens through cacheBuffer, and
    // overrideFilePath, when given, replaces its stored path. [INFERENCE] parameter names.
    io::FileStream* detail_OpenFileStream(FileId fileId, void* buffer, int size, void* cacheBuffer,
                                          int cacheSize, const char* overrideFilePath, u32 openFlags);

    void SetExternalFileRoot(const char* extFileRoot);

    u32 GetSoundUserParam(ItemId soundId) const;
protected:
    virtual io::FileStream* OpenStream(void* buffer, int size, u32 begin, u32 length) = 0;
    // Retail signature (vtable +0x14, called by OpenExtStreamImpl 0x00143df4). [INFERENCE] parameter names
    virtual io::FileStream* OpenExtStream(void* buffer, int size, const char* extFilePath,
                                          void* cacheBuffer, int cacheSize, u32 openFlags) const = 0;
private:
    static const int FILE_PATH_CHARS_MAX = 256;

    io::FileStream* OpenExtStreamImpl(void* buffer, int size, const char* extFilePath,
                                      void* cacheBuffer, int cacheSize, u32 openFlags) const;

    internal::SoundArchiveFileReader* m_pFileReader;
    // Retail +0x08: optional parameter overrides consulted after every Read*Info
    // (internal::SoundArchiveParametersHook). [INFERENCE] name
    internal::SoundArchiveParametersHook* m_pParametersHook;
    char m_ExtFileRoot[FILE_PATH_CHARS_MAX];

    u32 m_FileBlockOffset;

    // Retail +0x110: a 12-byte lock object of the SDK, so that the retail SoundArchive is 0x11c
    // bytes. SoundArchive::SoundArchive() (0x00148b9c) stores 0 at +0x110 and 0 / -1 at +0x114 /
    // +0x118 (str r2, [r0, #0x110]; strd r2, r3, [r1, #4] with r1 = this+0x110), and
    // SoundArchive::Initialize (0x001469a8) initialises it (tail call to 0x00195ec4 with
    // r0 = this+0x110, which sets +0 to 1 through 0x0012e560 (ldrex/strex) and stores 0 at
    // +4/+8). The derived
    // RomSoundArchive places its own members from +0x11c (constructor 0x00146f44). The SDK lock
    // type's layout is not modelled (include/nn/os.h), so only its three words are kept.
    // [INFERENCE] name.
    u32 m_LockStorage[3];
};

namespace internal {

// Retail: the object at SoundArchive+0x08. The pinned commit has no such class and no public
// upstream source names it: the class name SoundArchiveParametersHook, its member names and the
// member name m_pParametersHook are this project's [INFERENCE] names. It is written for this
// project from the original's behaviour. Every SoundArchive member that reads item
// parameters calls the matching virtual slot through an inline wrapper that tests the enabled
// byte at +0x04 (0 when disabled), and ORs its result into the file reader's result
// (detail_ReadFileInfo instead lets the hook amend a successful read). Slot evidence:
// +0x0c GetItemLabel (0x0016a938), +0x14 GetSoundType by label (inlined in 0x001d0614),
// +0x18 ReadSoundInfo (0x001858dc), +0x1c ReadBankInfo (0x00185aec), +0x20 ReadPlayerInfo
// (0x0014a298), +0x24 ReadSoundGroupInfo (0x00131824), +0x28 ReadGroupInfo (0x001f16f8),
// +0x2c ReadWaveArchiveInfo (0x00183eb0), +0x30 ReadFileInfo (0x00138edc, 0x00181eac),
// +0x34 ReadSoundArchivePlayerInfo (0x00181334), +0x3c ReadSequenceSoundInfo (0x00185b44),
// +0x40 ReadStreamSoundInfo (0x001f1750), +0x44 ReadStreamSoundInfo2 (0x001f17a8),
// +0x48 ReadWaveSoundInfo (0x00185884).
// [INFERENCE] all names, and the slots no recovered code calls: +0x00/+0x04 (taken as the
// virtual destructor pair), +0x08, +0x10 and +0x38 (signatures chosen by analogy only). For
// +0x08 the analogy is the sibling object at SoundArchivePlayer+0x114 (same vptr / +4 enabled
// byte shape), whose slot +0x08 is called in 0x001d0614 with the item label returned by
// GetItemLabel, its result tested for zero (0x001d068c-0x001d06b0). +0x10 could equally be a
// label-to-id slot (upstream SoundArchive orders GetItemLabel, GetItemId, GetItemFileId).
class SoundArchiveParametersHook
{
public:
    virtual ~SoundArchiveParametersHook() {}

    bool IsEnabled() const { return m_IsEnabled; }

    const char* GetItemLabel(SoundArchive::ItemId id) const
    {
        if (!m_IsEnabled) return NULL;
        return GetItemLabelImpl(id);
    }
    SoundArchive::SoundType GetSoundType(const char* itemLabel) const
    {
        if (!m_IsEnabled) return SoundArchive::SOUND_TYPE_INVALID;
        return GetSoundTypeImpl(itemLabel);
    }
    bool ReadSoundInfo(SoundArchive::ItemId id, SoundArchive::SoundInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadSoundInfoImpl(id, info);
    }
    bool ReadBankInfo(SoundArchive::ItemId id, SoundArchive::BankInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadBankInfoImpl(id, info);
    }
    bool ReadPlayerInfo(SoundArchive::ItemId id, SoundArchive::PlayerInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadPlayerInfoImpl(id, info);
    }
    bool ReadSoundGroupInfo(SoundArchive::ItemId id, SoundArchive::SoundGroupInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadSoundGroupInfoImpl(id, info);
    }
    bool ReadGroupInfo(SoundArchive::ItemId id, SoundArchive::GroupInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadGroupInfoImpl(id, info);
    }
    bool ReadWaveArchiveInfo(SoundArchive::ItemId id, SoundArchive::WaveArchiveInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadWaveArchiveInfoImpl(id, info);
    }
    void ReadFileInfo(SoundArchive::FileId id, SoundArchive::FileInfo* info, int index) const
    {
        if (m_IsEnabled) ReadFileInfoImpl(id, info, index);
    }
    bool ReadSoundArchivePlayerInfo(SoundArchive::SoundArchivePlayerInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadSoundArchivePlayerInfoImpl(info);
    }
    bool ReadSequenceSoundInfo(SoundArchive::ItemId id, SoundArchive::SequenceSoundInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadSequenceSoundInfoImpl(id, info);
    }
    bool ReadStreamSoundInfo(SoundArchive::ItemId id, SoundArchive::StreamSoundInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadStreamSoundInfoImpl(id, info);
    }
    bool ReadStreamSoundInfo2(SoundArchive::ItemId id, SoundArchive::StreamSoundInfo2* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadStreamSoundInfo2Impl(id, info);
    }
    bool ReadWaveSoundInfo(SoundArchive::ItemId id, SoundArchive::WaveSoundInfo* info) const
    {
        if (!m_IsEnabled) return false;
        return ReadWaveSoundInfoImpl(id, info);
    }

protected:
    virtual bool IsTargetItemImpl(const char* itemLabel) const = 0;                              // +0x08 [INFERENCE] no caller
    virtual const char* GetItemLabelImpl(SoundArchive::ItemId id) const = 0;                    // +0x0c
    virtual SoundArchive::FileId GetItemFileIdImpl(SoundArchive::ItemId id) const = 0;          // +0x10 [INFERENCE] no caller
    virtual SoundArchive::SoundType GetSoundTypeImpl(const char* itemLabel) const = 0;          // +0x14
    virtual bool ReadSoundInfoImpl(SoundArchive::ItemId id, SoundArchive::SoundInfo* info) const = 0;
    virtual bool ReadBankInfoImpl(SoundArchive::ItemId id, SoundArchive::BankInfo* info) const = 0;
    virtual bool ReadPlayerInfoImpl(SoundArchive::ItemId id, SoundArchive::PlayerInfo* info) const = 0;
    virtual bool ReadSoundGroupInfoImpl(SoundArchive::ItemId id, SoundArchive::SoundGroupInfo* info) const = 0;
    virtual bool ReadGroupInfoImpl(SoundArchive::ItemId id, SoundArchive::GroupInfo* info) const = 0;
    virtual bool ReadWaveArchiveInfoImpl(SoundArchive::ItemId id, SoundArchive::WaveArchiveInfo* info) const = 0;
    virtual void ReadFileInfoImpl(SoundArchive::FileId id, SoundArchive::FileInfo* info, int index) const = 0;
    virtual bool ReadSoundArchivePlayerInfoImpl(SoundArchive::SoundArchivePlayerInfo* info) const = 0;
    virtual bool ReadSound3DInfoImpl(SoundArchive::ItemId id, SoundArchive::Sound3DInfo* info) const = 0; // +0x38 [INFERENCE] no caller
    virtual bool ReadSequenceSoundInfoImpl(SoundArchive::ItemId id, SoundArchive::SequenceSoundInfo* info) const = 0;
    virtual bool ReadStreamSoundInfoImpl(SoundArchive::ItemId id, SoundArchive::StreamSoundInfo* info) const = 0;
    virtual bool ReadStreamSoundInfo2Impl(SoundArchive::ItemId id, SoundArchive::StreamSoundInfo2* info) const = 0;
    virtual bool ReadWaveSoundInfoImpl(SoundArchive::ItemId id, SoundArchive::WaveSoundInfo* info) const = 0;

private:
    bool m_IsEnabled;
};

} // namespace internal

} 
}

#endif // NW_SND_SOUND_ARCHIVE_H_

