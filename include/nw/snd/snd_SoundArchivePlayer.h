/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_SoundArchivePlayer.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: standalone UTF-8 and relative include normalization.
 * Modified 2026-12-12: retail archive-player layout; expose the nested callback
 *   type for its ABI entry. IsAvailable follows sources/libraries/snd/snd_SoundArchivePlayer.cpp:44.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_SOUND_ARCHIVE_PLAYER_H_
#define NW_SND_SOUND_ARCHIVE_PLAYER_H_

#include "snd_SoundStartable.h"
#include "snd_NoteOnCallback.h"
#include "snd_SoundArchive.h"
#include "snd_BasicSound.h"
#include "snd_SequenceSoundPlayer.h"
#include "snd_StreamBufferPool.h"
#include "snd_SoundLoaderManager.h"
#include "snd_Util.h"
#include "snd_SoundInstanceManager.h"
#include "snd_MmlSequenceTrackAllocator.h"
#include "snd_MmlParser.h"

namespace nw { 
namespace snd {

class SoundPlayer;
class SoundDataManager;

namespace internal {

class PlayerHeap;
class SoundArchiveFilesHook;
class SequenceSound;
class WaveSound;
class StreamSound;

namespace driver {
class WaveSoundPlayer;
class StreamSoundPlayer;
}

typedef SoundInstanceManager<SequenceSound, driver::SequenceSoundPlayer> SequenceSoundInstanceManager;
typedef SoundInstanceManager<WaveSound, driver::WaveSoundPlayer> WaveSoundInstanceManager;
typedef SoundInstanceManager<StreamSound, driver::StreamSoundPlayer> StreamSoundInstanceManager;

} // namespace internal

class SoundArchivePlayer : public SoundStartable
{
private:
    static const int DEFAULT_STREAM_BLOCK_COUNT = 5;
    
public:
    class SequenceNoteOnCallback : public internal::driver::NoteOnCallback
    {
        NW_DISALLOW_COPY_AND_ASSIGN(SequenceNoteOnCallback);

    public:
        SequenceNoteOnCallback(const SoundArchivePlayer& player): 
            m_pSoundArchivePlayer(player)
        {
        }

        virtual internal::driver::Channel* NoteOn(internal::driver::SequenceSoundPlayer* seqPlayer,
            u8 bankIndex, const internal::driver::NoteOnInfo& noteOnInfo);

        const SoundArchivePlayer& GetSoundArchivePlayer() const { return m_pSoundArchivePlayer; }

    private:
        const SoundArchivePlayer& m_pSoundArchivePlayer;
    };

    SoundArchivePlayer();

    virtual ~SoundArchivePlayer();
    virtual SoundArchive::ItemId detail_GetItemId(const char* pString) 
    { 
        NW_NULL_ASSERT(m_pSoundArchive);
        return m_pSoundArchive->GetItemId(pString); 
    }
    const void* detail_GetFileAddress(SoundArchive::FileId fileId) const;

    size_t GetRequiredMemSize(const SoundArchive* arc);
    size_t GetRequiredStreamBufferSize(const SoundArchive* arc);

    bool Initialize(const SoundArchive* arc, const SoundDataManager* manager, void* buffer, u32 size, void* strmBuffer, u32 strmBufferSize);

    size_t GetRequiredStreamCacheSize(const SoundArchive* arc, size_t cacheSizePerSound) const;

    void Finalize();
    bool IsAvailable() const { return m_pSoundArchive && m_pSoundArchive->IsAvailable(); }
    void Update();

    const SoundArchive& GetSoundArchive() const;

    SoundPlayer& GetSoundPlayer(SoundArchive::ItemId playerId);
    SoundPlayer& GetSoundPlayer(const char* pPlayerName);

    StartResult detail_SetupSoundImpl(SoundHandle* handle, u32 soundId, internal::BasicSound::AmbientInfo* ambientArgInfo,
        SoundActor* actor, bool holdFlag, const StartInfo* startInfo);

    void SetSequenceUserprocCallback(SequenceUserprocCallback callback, void* callbackArg);
    void UpdateCommonSoundParam(internal::BasicSound* sound, const SoundArchive::SoundInfo* commonInfo);

protected:
    virtual StartResult detail_SetupSound(SoundHandle* handle, u32 soundId, bool holdFlag, const StartInfo* startInfo);
private:
    StartResult PrepareSequenceSoundImpl(
        internal::SequenceSound* sound, const SoundArchive::SoundInfo* commonInfo,
        const SoundArchive::SequenceSoundInfo* info, SoundStartable::StartInfo::StartOffsetType startOffsetType,
        int startOffset, const StartInfo::SeqSoundInfo* externalSeqInfo);

    StartResult PrepareStreamSoundImpl(internal::StreamSound* sound, const SoundArchive::SoundInfo* commonInfo, const SoundArchive::StreamSoundInfo* info,
        SoundStartable::StartInfo::StartOffsetType startOffsetType, int startOffset);

    StartResult PrepareWaveSoundImpl(internal::WaveSound* sound, const SoundArchive::SoundInfo* commonInfo, const SoundArchive::WaveSoundInfo* info,
        SoundStartable::StartInfo::StartOffsetType startOffsetType, int startOffset);

    template<typename Sound, typename Player>
    Sound* AllocSound(
        internal::SoundInstanceManager<Sound, Player>* manager,
        SoundArchive::ItemId soundId, int priority, int ambientPriority,
        internal::BasicSound::AmbientInfo* ambientArgInfo);

    internal::PlayerHeap* CreatePlayerHeap(void** ppBuffer, void* pEndAddress, size_t heapSize);
    bool SetupMram(const SoundArchive* arc, void* buffer, unsigned long size);
    bool SetupSoundPlayer(const SoundArchive* arc, void** buffer, void* endp);
    bool SetupSequenceSound(const SoundArchive* arc, int numSounds, void** buffer, void* endp);
    bool SetupSequenceTrack(const SoundArchive* arc, int numTracks, void** buffer, void* endp);
    bool SetupWaveSound(const SoundArchive* arc, int numWaves, void** buffer, void* endp);
    bool SetupStreamSound(const SoundArchive* arc, int numStreams, void** buffer, void* endp);
    bool SetupStreamBuffer(const SoundArchive* arc, void* buffer, unsigned long size);
    bool SetupUserParamForBasicSound(const SoundArchive::SoundArchivePlayerInfo& info, void** buffer, const void* endp);
    void SetCommonSoundParam(internal::BasicSound* sound, const SoundArchive::SoundInfo* commonInfo);
private:

    // 0x0013e020 allocates 0x118 bytes. The constructor at 0x00143964 installs
    // 0x00224544 at +0 and 0x00224530 at +8, and gives the callback *this at +0xc.
    // The retail userproc pair follows immediately; no separate wave callback.
    const SoundArchive* m_pSoundArchive;                    // +0x04
    SequenceNoteOnCallback m_SequenceCallback;              // +0x08
    SequenceUserprocCallback m_SequenceUserprocCallback;    // +0x10
    void* m_pSequenceUserprocCallbackArg;
    u32 m_SoundPlayerCount;
    SoundPlayer* m_pSoundPlayers;
    internal::SequenceSoundInstanceManager m_SequenceSoundInstanceManager;        // +0x20
    internal::driver::SequenceSoundLoaderManager m_SequenceSoundLoaderManager;   // +0x40
    internal::WaveSoundInstanceManager m_WaveSoundInstanceManager;                // +0x6c
    internal::driver::WaveSoundLoaderManager m_WaveSoundLoaderManager;           // +0x8c
    internal::StreamSoundInstanceManager m_StreamSoundInstanceManager;            // +0xb8
    internal::driver::StreamBufferPool m_StreamBufferPool;                        // +0xd8
    internal::driver::SequenceTrackAllocator* m_pSequenceTrackAllocator;         // +0xf0
    internal::driver::MmlSequenceTrackAllocator m_MmlSequenceTrackAllocator;     // +0xf4
    internal::driver::MmlParser m_MmlParser;                                    // +0x100
    void* m_pSetupBufferAddress;
    u32 m_SetupBufferSize;
    size_t m_SoundUserParamSize;
    const SoundDataManager* m_pSoundDataManager;
    internal::SoundArchiveFilesHook* m_pSoundArchiveFilesHook; // +0x114
};

// Tool-driven ABI entry. SequenceSoundPlayer calls the virtual override at +8.
// The address point 0x00224530 has two null destructor cells; placing the
// override out of line here would also emit live D1 and D0 entries. Define the
// override in this header and use its concrete, unadjusted receiver at the
// entry instead. No independent callback table or second dispatch.
extern "C" internal::driver::Channel* func_001d1c10(
    SoundArchivePlayer::SequenceNoteOnCallback* callback,
    internal::driver::SequenceSoundPlayer* seqPlayer,
    u8 bankIndex, const internal::driver::NoteOnInfo& noteOnInfo);

inline internal::driver::Channel* SoundArchivePlayer::SequenceNoteOnCallback::NoteOn(
    internal::driver::SequenceSoundPlayer* seqPlayer, u8 bankIndex,
    const internal::driver::NoteOnInfo& noteOnInfo)
{
    return func_001d1c10(this, seqPlayer, bankIndex, noteOnInfo);
}


} // namespace snd
} // namespace nw

#endif // NW_SND_SOUND_ARCHIVE_PLAYER_H_

