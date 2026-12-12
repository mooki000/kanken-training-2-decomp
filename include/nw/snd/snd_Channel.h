/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_Channel.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: standalone UTF-8 and relative include normalization.
 * Modified 2026-12-11: the retail (3.7.5) member layout, 0x1b8 bytes; every difference from 3.7.4 is
 *   marked "Retail" at the member. Evidence: Channel::InitParam (0x001d96e8) and Channel::Update
 *   (0x0014f304) MATCH, establishing the offsets they use, not the entire class.
 *   Modified 2026-12-12: the constructor (0x001d9820), disposal path (0x001d9580)
 *   and list use (0x0014d308) separately constrain the prefix and linkage.
 *   The accepted Channel views (NoteOff 0x001d9530, Release
 *   0x0017daf8, VoiceCallbackFunc 0x0018290c, AllocChannel 0x001d9198, SetSweepParam 0x001d9220,
 *   FreeChannel 0x0017dae0, Stop 0x00183758, UpdateSweep 0x001d9178) also MATCH natively with it.
 *   SetInitVolume is removed with its member; SetLfoParam/SetLfoTarget take the LFO index;
 *   SetPanMode/SetPanCurve forward to the voice (no channel member).
 * Modified 2026-12-12: pass the retail start offset to AppendWaveBuffer.
 *   Type wave notifications and expose the existing Disposer receiver for
 *   the address-named entry, retaining its declarations and slot order.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_CHANNEL_H_
#define NW_SND_CHANNEL_H_

#include "../../nn/snd.h"
#include "snd_Global.h"
#include "snd_Voice.h"
#include "snd_MoveValue.h"
#include "snd_CurveAdshr.h"
#include "snd_CurveLfo.h"
#include "snd_DisposeCallback.h"

#include "snd_HardwareManager.h"

namespace nw { 
namespace snd { 
namespace internal { 
namespace driver {

class Channel;
// Retail-only loop-mode update and its Voice notification. No pinned names for these entries.
extern "C" void func_001d911c(Channel* channel, s8 mode);
extern "C" void func_001d49e8(Voice* voice, int index, const nn::snd::CTR::WaveBuffer* buffer);

class Channel
{
public:
    enum LfoTarget
    {
        LFO_TARGET_PITCH,
        LFO_TARGET_VOLUME,
        LFO_TARGET_PAN
    };

    enum ChannelCallbackStatus
    {
        CALLBACK_STATUS_STOPPED,
        CALLBACK_STATUS_DROP,
        CALLBACK_STATUS_FINISH,
        CALLBACK_STATUS_CANCEL
    };

    typedef void (*ChannelCallback)(Channel* channel, ChannelCallbackStatus status, u32 userData);

    static const int PRIORITY_RELEASE = Voice::PRIORITY_RELEASE;

private:
    static void VoiceCallbackFunc(driver::Voice* voice, Voice::VoiceCallbackStatus status, void* arg);
    void AppendWaveBuffer(const WaveInfo& waveInfo, u32 startOffset); // Retail: 001d94a0 forwards the offset.

    static const int KEY_INIT = 60;
    static const int ORIGINAL_KEY_INIT = 60;
    static const u8  SILENCE_VOLUME_MAX = 255;
    static const u8  SILENCE_VOLUME_MIN = 0;
    static const int MOD_COUNT = 4;         // Retail: four LFOs (stride 0x20 in InitParam/Update); [INFERENCE] name
public:
    static const int WAVE_BUFFER_MAX = 2;
    class Disposer : public DisposeCallback
    {
    public:
        Disposer(Channel* channel) : m_pChannel(channel) {}
        virtual ~Disposer() {}
        virtual void InvalidateData(const void* start, const void* end);
        const Voice* GetVoice() const { return m_pChannel->m_pVoice; }
        const nn::snd::CTR::WaveBuffer& GetWaveBuffer(int channelIndex, int bufferIndex) const
        {
            return m_pChannel->m_WaveBuffer[channelIndex][bufferIndex];
        }
        // Expanded only in the address-named dispatch entry, with Channel::Stop visible.
        inline void Cancel();
    private:
        Channel* m_pChannel;
    };

private:
    friend class Disposer;
    friend void func_001d911c(Channel* channel, s8 mode);

    f32 GetSweepValue() const;
    void InitParam(ChannelCallback callback, u32 callbackData);

    nn::snd::CTR::WaveBuffer m_WaveBuffer[Voice::CHANNEL_MAX][WAVE_BUFFER_MAX];   // +0x00
    nn::snd::CTR::AdpcmContext m_AdpcmContext[Voice::CHANNEL_MAX];               // +0x60
    nn::snd::CTR::AdpcmContext m_AdpcmLoopContext[Voice::CHANNEL_MAX];           // +0x6c
    u32 m_StartOffsetSamples;       // +0x78 Retail: cleared by InitParam; [INFERENCE] name and role (the start offset)
    u32 m_LoopStartFrame;           // +0x7c
    u32 m_OriginalLoopStartFrame;   // +0x80 Retail: cleared by InitParam; [INFERENCE] name and role
    bool m_LoopFlag;                // +0x84
    Disposer m_Disposer;            // +0x88
    CurveAdshr m_CurveAdshr;        // +0x98
    CurveLfo m_Lfo[MOD_COUNT];      // +0xb4 Retail: four (3.7.4: one)
    u8 m_LfoTarget[MOD_COUNT];      // +0x134 Retail: four (3.7.4: one)

    u8 m_PauseFlag;
    u8 m_ActiveFlag;
    u8 m_AllocFlag;
    u8 m_AutoSweep;
    u8 m_ReleasePriorityFixFlag;
    u8 m_IsIgnoreNoteOff;
    u8 m_BiquadType;
    
    f32 m_UserVolume;
    f32 m_UserPitchRatio;
    f32 m_UserPan;
    f32 m_UserSurroundPan;
    f32 m_UserLpfFreq;
    f32 m_BiquadValue;
    f32 m_MainSend;
    f32 m_FxSend[AUX_BUS_NUM];

    f32 m_UserPitch;
    f32 m_SweepPitch;
    s32 m_SweepCounter;
    s32 m_SweepLength;

    f32 m_InitPan;                  // +0x174 Retail: no m_InitVolume before it (see m_InstrumentVolume, m_Velocity)
    f32 m_InitSurroundPan;
    f32 m_Tune;
    MoveValue<u8, u16> m_SilenceVolume;

    f32 m_Cent;
    f32 m_CentPitch;
    
    s32 m_Length;

    u8 m_Key;                       // +0x194 Retail: no pan mode / pan curve members before the keys
    u8 m_OriginalKey;
    u8 m_KeyGroupId;
    u8 m_InterpolationType;

    f32 m_InstrumentVolume;         // +0x198 Retail: InitParam stores 1.0; Bank::NoteOn (0x001f2f60) stores the region volume / 127; [INFERENCE] name
    f32 m_Velocity;                 // +0x19c Retail: InitParam stores 1.0; Bank::NoteOn stores the note velocity / 127; Update multiplies by its square; [INFERENCE] name

    ChannelCallback m_Callback;
    u32 m_CallbackData;

    Voice* m_pVoice;

    Channel* m_pNextLink;

public:
    ut::LinkListNode m_Link;
    
    static Channel* AllocChannel(int voiceChannelCount, int priority, ChannelCallback callback, u32 callbackData);
    static void FreeChannel(Channel* channel);
public:
    Channel();
    ~Channel();

    void Update(bool doPeriodicProc);

    void Start(const WaveInfo& waveParam, int length, u32 startOffset);
    void NoteOff();
    void Release();
    void Stop();
    void Pause( bool flag ) { m_PauseFlag = flag; m_pVoice->Pause( flag ); }
    bool IsActive() const { return m_ActiveFlag != 0; }
    bool IsPause() const { return m_PauseFlag != 0; }

    /* Set Inines */
    void SetKey(u8 key) { m_Key = key; }
    void SetKey(u8 key, u8 originalKey) { m_Key = key; m_OriginalKey = originalKey; }
    void SetInitPan(f32 pan) { m_InitPan = pan; }
    void SetInitSurroundPan(f32 surroundPan) { m_InitSurroundPan = surroundPan; }
    void SetTune(f32 tune) { m_Tune = tune; }
    void SetAttack(int attack) { m_CurveAdshr.SetAttack(attack); }
    void SetHold(int hold) { m_CurveAdshr.SetHold(hold); }
    void SetDecay(int decay) { m_CurveAdshr.SetDecay(decay); }
    void SetSustain(int sustain) { m_CurveAdshr.SetSustain(sustain); }
    void SetRelease(int release) { m_CurveAdshr.SetRelease(release); }
    void SetSilence(bool silenceFlag, int fadeTimes) { m_SilenceVolume.SetTarget(silenceFlag ? SILENCE_VOLUME_MIN : SILENCE_VOLUME_MAX, static_cast<u16>(fadeTimes)); }

    s32 GetLength() const { return m_Length; }
    void SetLength( s32 length ) { m_Length = length; }
    bool IsRelease() const { return m_CurveAdshr.GetStatus() == CurveAdshr::STATUS_RELEASE; }

    void SetUserVolume(f32 volume) { m_UserVolume = volume; }
    void SetUserPitch(f32 pitch) { m_UserPitch = pitch; }
    void SetUserPitchRatio(f32 pitchRatio) { m_UserPitchRatio = pitchRatio; }
    void SetUserPan(f32 pan) { m_UserPan = pan; }
    void SetUserSurroundPan(f32 surroundPan) { m_UserSurroundPan = surroundPan; }
    void SetUserLpfFreq(f32 lpfFreq) { m_UserLpfFreq = lpfFreq; }
    void SetBiquadFilter(int type, f32 value);
    // Retail: one parameter set and one target per LFO; [INFERENCE] the index parameter
    void SetLfoParam(const CurveLfoParam& param, int index) { m_Lfo[index].SetParam(param); }
    void SetLfoTarget(LfoTarget type, int index) { m_LfoTarget[index] = type; }
    void SetPriority(int priority) { m_pVoice->SetPriority(priority); }
    void SetReleasePriorityFix(bool fix) { m_ReleasePriorityFixFlag = fix; }
    void SetIsIgnoreNoteOff(bool flag) { m_IsIgnoreNoteOff = flag; }
    void SetFrontBypass(bool flag) { m_pVoice->SetFrontBypass(flag); }

    void SetSweepParam(f32 sweepPitch, int sweepTime, bool autoUpdate);
    bool IsAutoUpdateSweep() const { return m_AutoSweep != 0 ; }
    void UpdateSweep(int count);

    // Retail: the channel keeps no pan mode / pan curve; SequenceTrack::NoteOn (0x001d4ea8, not credited)
    // passes the player's values straight to Voice::SetPanMode / SetPanCurve on the channel's voice
    void SetPanMode(PanMode panMode) { m_pVoice->SetPanMode(panMode); }
    void SetPanCurve(PanCurve panCurve) { m_pVoice->SetPanCurve(panCurve); }

    void SetMainSend(f32 send) { m_MainSend = send; }
    void SetFxSend(AuxBus bus, f32 send) { m_FxSend[ bus ] = send; }

    Channel* GetNextTrackChannel() const { return m_pNextLink; }
    void SetNextTrackChannel(Channel* channel) { m_pNextLink = channel; }

    u32 GetCurrentPlayingSample() const;

    void SetKeyGroupId(u8 id) { m_KeyGroupId = id; }
    u8 GetKeyGroupId() const { return m_KeyGroupId; }

    void SetInterpolationType(u8 type) { m_InterpolationType = type; }
    u8 GetInterpolationType() const { return m_InterpolationType; }
};

} // namespace nw
} // namespace snd
} // namespace internal
} // namespace driver

#endif // NW_SND_CHANNEL_H_

