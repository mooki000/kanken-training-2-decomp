/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_SequenceSoundPlayer.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: standalone UTF-8 and relative include normalization.
 * Modified 2026-12-11: retail (3.7.5) ParserPlayerParam (the main volume is a move value, +0x74..+0x83
 *   of the object) with a constructor, and the retail members after m_TickCounter (file readers, state
 *   flags, start info, loader pointers, load info; object size 0x1b0); GetBankFile is removed with
 *   m_pBankFiles. Evidence: SequenceSoundPlayer() (0x0014d690), compiled from the upstream text against
 *   this layout, MATCHes; it builds the two reader arrays and the load info at the offsets given below.
 *   The loader classes are only forward-declared.
 * Modified 2026-12-12: add the retail reader accessors used by SequenceNoteOnCallback::NoteOn.
 * Modified 2026-12-13: retail Setup takes the command's three-word allocation record
 *   (0x0014e930, 0x00151658); [INFERENCE] record name and const reference spelling.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_SEQUENCE_SOUND_PLAYER_H_
#define NW_SND_SEQUENCE_SOUND_PLAYER_H_

#include "snd_BasicSoundPlayer.h"
#include "snd_DisposeCallback.h"
#include "snd_SoundThread.h"
#include "snd_NoteOnCallback.h"
#include "snd_MoveValue.h"
#include "snd_SoundArchive.h"
#include "snd_BankFileReader.h"
#include "snd_WaveArchiveFileReader.h"
#include "snd_SoundArchiveLoader.h"

namespace nw { 
namespace snd {

struct SequenceUserprocCallbackParam
{
    vs16* localVariable;
    vs16* globalVariable;
    vs16* trackVariable;
    bool cmpFlag;
};

typedef void (*SequenceUserprocCallback)(u16 procId, SequenceUserprocCallbackParam* param, void* arg);

namespace internal { 
namespace driver {

class SequenceTrack;
class SequenceTrackAllocator;
class SequenceSoundLoader;             // retail (3.7.5); [INFERENCE] name
class SequenceSoundLoaderManager;      // retail (3.7.5); [INFERENCE] name

class SequenceSoundPlayer : public BasicSoundPlayer, public DisposeCallback, public SoundThread::PlayerCallback
{
public:
    static const int PLAYER_VARIABLE_NUM    = 16;
    static const int GLOBAL_VARIABLE_NUM    = 16;
    static const int TRACK_NUM_PER_PLAYER   = 16;
    static const int VARIABLE_DEFAULT_VALUE = -1;

    static const int DEFAULT_TIMEBASE       = 48;
    static const int DEFAULT_TEMPO          = 120;

    static const int MAX_SKIP_TICK_PER_FRAME = 48*4*4;

public:
    struct ParserPlayerParam
    {
        u8 priority;
        u8 timebase;
        u16 tempo;
        MoveValue<u8,s16> volume;       // retail: a move value (the constructor stores 0, 0, 127, 127 here)

        NoteOnCallback* callback;

        // retail: the volume starts at 127. The SequenceSoundPlayer constructor (0x0014d690) stores it
        // after the base constructors and before it builds the reader arrays; [INFERENCE] this form.
        ParserPlayerParam() { volume.InitValue(127); }
    };

    enum OffsetType
    {
        OFFSET_TYPE_TICK,
        OFFSET_TYPE_MILLISEC
    };

public:
    static void InitSequenceSoundPlayer();

    static void SetSkipIntervalTick(s32 intervalTick);
    static s32 GetSkipIntervalTick();

    SequenceSoundPlayer();
    virtual ~SequenceSoundPlayer();
    
    virtual void Initialize();
    virtual void Finalize();
    
    struct SetupParam
    {
        SequenceTrackAllocator* trackAllocator;
        u32 allocTracks;
        NoteOnCallback* noteOnCallback;
    };
    void Setup(const SetupParam& param);
    void Prepare(
        const void* seqBase,
        const void* bankFiles[],
        const void* warcFiles[],
        const bool warcIsIndividuals[],
        s32 seqOffset
    );

    virtual void Start();
    virtual void Stop();
    virtual void Pause(bool flag);
    void Skip(OffsetType offsetType, int offset);

    Channel* NoteOn(
        u8 bankIndex,
        const NoteOnInfo& noteOnInfo
    );

    void SetSequenceUserprocCallback(SequenceUserprocCallback callback, void* arg);
    void CallSequenceUserprocCallback(u16 procId, SequenceTrack* track);

    void SetTempoRatio(f32 tempoRatio);
    void SetPanRange(f32 panRange);
    void SetChannelPriority(int priority);
    void SetReleasePriorityFix(bool fix);

    f32 GetTempoRatio() const { return m_TempoRatio; }
    f32 GetPanRange() const { return m_PanRange; }
    int GetChannelPriority() const { return m_ParserParam.priority; }

    bool IsReleasePriorityFix() const { return m_ReleasePriorityFixFlag; }

    void SetTrackMute(u32 trackBitFlag, SeqMute mute);
    void SetTrackSilence(unsigned long trackBitFlag, bool silenceFlag, int fadeTimes);
    void SetTrackVolume(u32 trackBitFlag, f32 volume);
    void SetTrackPitch(u32 trackBitFlag, f32 pitch);
    void SetTrackPanRange(u32 trackBitFlag, f32 panRange);
    void SetTrackLpfFreq(u32 trackBitFlag, f32 lpfFreq);
    void SetTrackBiquadFilter(u32 trackBitFlag, int type, f32 value);
    void SetTrackModDepth(u32 trackBitFlag, f32 depth);
    void SetTrackModSpeed(u32 trackBitFlag, f32 speed);
    bool SetTrackBankIndex(u32 trackBitFlag, int bankIndex);
    void SetTrackTranspose(u32 trackBitFlag, s8 transpose);
    void SetTrackVelocityRange(u32 trackBitFlag, u8 range);
    void SetTrackOutputLine(u32 trackBitFlag, u32 outputLine);
    void SetSeqData(const void* seqBase, s32 seqOffset);
    void SetBankData(const void* bankFiles[], u32 bankFileCount);
    void SetTrackPan(u32 trackBitFlag, float pan);
    void SetTrackSurroundPan(u32 trackBitFlag, float span);
    void ResetTrackOutputLine(u32 trackBitFlag);

    s16 GetLocalVariable(int varNo) const;
    static s16 GetGlobalVariable(int varNo);
    void SetLocalVariable(int varNo, s16 var);
    static void SetGlobalVariable(int varNo, s16 var);

    vs16* GetVariablePtr(int varNo);

    virtual void InvalidateData(const void* start, const void* end);

    const ParserPlayerParam& GetParserPlayerParam() const { return m_ParserParam; }
    ParserPlayerParam& GetParserPlayerParam() { return m_ParserParam; }
    u32 GetTickCounter() const { return m_TickCounter; }

    SequenceTrack* GetPlayerTrack(int trackNo);
    const SequenceTrack* GetPlayerTrack(int trackNo) const;
    void SetPlayerTrack(int trackNo, SequenceTrack* track);

    const SequenceTrackAllocator* GetTrackAllocator() { return m_pSequenceTrackAllocator; }

    // [INFERENCE] Retail accessor names. The note-on callback (0x001d1c10) indexes
    // parallel arrays at +0x134 and +0xf4 with the same bank index.
    const BankFileReader& GetBankFileReader(u8 index) const { return m_BankFileReader[index]; }
    const WaveArchiveFileReader& GetWaveArchiveFileReader(u8 index) const { return m_WarcFileReader[index]; }

    void Update();

    virtual void ChannelCallback(Channel* channel) { (void)channel; }

protected:
    virtual void OnUpdateFrameSoundThread() { Update(); }
    virtual void OnShutdownSoundThread() { Stop(); }

private:
    template <typename T>
    void SetTrackParam(u32 trackBitFlag, void (SequenceTrack::*func)(T), T param);
    template <typename T, typename U>
    void SetTrackParam(u32 trackBitFlag, void (SequenceTrack::*func)(T, U), T param1, U param2);

    int  ParseNextTick(bool doNoteOn);

    void UpdateChannelParam();
    void UpdateTick();
    void SkipTick();

    void CloseTrack(int trackNo);
    void FinishPlayer();
    
    f32 CalcTickPerMinute() const { return m_ParserParam.timebase * m_ParserParam.tempo * m_TempoRatio; }
    f32 CalcTickPerMsec() const { return CalcTickPerMinute() / (60 * 1000.0f); }
    
    static vs16 m_GlobalVariable[GLOBAL_VARIABLE_NUM];

    bool m_ReleasePriorityFixFlag;

    f32 m_PanRange;
    f32 m_TempoRatio;
    f32 m_TickFraction;
    u32 m_SkipTickCounter;
    f32 m_SkipTimeCounter;

    ParserPlayerParam m_ParserParam;
    SequenceTrackAllocator* m_pSequenceTrackAllocator;

    SequenceUserprocCallback m_SequenceUserprocCallback;
    void* m_pSequenceUserprocCallbackArg;

    SequenceTrack* m_pTracks[TRACK_NUM_PER_PLAYER];

    vs16 m_LocalVariable[PLAYER_VARIABLE_NUM];
    vu32 m_TickCounter;

    // retail (3.7.5) from here to the end of the object at +0x1b0; the 3.7.4 m_pBankFiles[] is gone.
    // Evidence: the constructor 0x0014d690 (MATCH); the roles from the uncredited Initialize 0x001d8638,
    // Finalize 0x001d8d7c, Update 0x001d89e4 and the InvalidateData thunk 0x001f4eb4. [INFERENCE] every
    // name below.
    struct StartInfo                // 12 bytes; Update passes seqOffset to SequenceTrack::SetSeqData
    {
        s32 seqOffset;
        OffsetType startOffsetType;
        int startOffset;
    };
    struct LoadInfo                 // 0x34 bytes; Update hands its address to the loader
    {
        const void* soundArchive;       // three words the constructor clears; types not established
        const void* soundDataManager;
        const void* loadTarget;
        LoadItemInfo seqInfo;           // default-constructed (item id -1, address NULL)
        LoadItemInfo bankInfos[SoundArchive::SEQ_BANK_MAX];

        LoadInfo() : soundArchive(NULL), soundDataManager(NULL), loadTarget(NULL) {}
    };

    WaveArchiveFileReader m_WarcFileReader[SoundArchive::SEQ_BANK_MAX];     // +0xf4
    BankFileReader m_BankFileReader[SoundArchive::SEQ_BANK_MAX];            // +0x134
    u8 m_ResState;                      // +0x164: Update's load/prepare state
    bool m_IsInitialized;               // +0x165: true at the end of Initialize; Finalize signals the instance event when set
    bool m_IsRegisterPlayerCallback;    // +0x166: FinishPlayer (0x0017e35c) unregisters the player callback from the
                                        // sound thread when it is set and clears it; Update sets it once the player
                                        // is registered. [INFERENCE] name
    StartInfo m_StartInfo;              // +0x168
    SequenceSoundLoaderManager* m_pLoaderManager;   // +0x174
    SequenceSoundLoader* m_pLoader;                 // +0x178
    LoadInfo m_LoadInfo;                // +0x17c
};

template <typename T>
void SequenceSoundPlayer::SetTrackParam(u32 trackBitFlag, void (SequenceTrack::*func)(T), T param)
{
    for (int trackNo = 0; trackNo < TRACK_NUM_PER_PLAYER && trackBitFlag != 0 ; trackNo++, trackBitFlag >>= 1)
    {
        if ((trackBitFlag & 1) == 0)
        {
            continue;
        }
        SequenceTrack* track = GetPlayerTrack(trackNo);
        if (track != NULL)
        {
            (track->*func)(param);
        }
    }
}

template <typename T, typename U>
void SequenceSoundPlayer::SetTrackParam(u32 trackBitFlag, void (SequenceTrack::*func)(T, U), T param1, U param2)
{
    for (int trackNo = 0; trackNo < TRACK_NUM_PER_PLAYER && trackBitFlag != 0; trackNo++, trackBitFlag >>= 1)
    {
        if ((trackBitFlag & 1) == 0)
        {
            continue;
        }
        SequenceTrack* track = GetPlayerTrack(trackNo);
        if (track != NULL)
        {
            (track->*func)(param1, param2);
        }
    }
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw

#endif // NW_SND_SEQUENCE_SOUND_PLAYER_H_

