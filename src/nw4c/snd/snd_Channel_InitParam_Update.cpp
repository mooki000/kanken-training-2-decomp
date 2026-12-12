/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_Channel.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: Channel::InitParam, Stop, UpdateSweep, GetSweepValue and Update against the retail
 *   Channel layout (include/nw/snd/snd_Channel.h); debug assertions omitted. Statements are the upstream
 *   ones unless a comment says "retail"; the output-shaping spellings are noted at their uses.
 * Modified 2026-12-12: add the Disposer entry (pinned snd_Channel.cpp:473), with a typed
 *   dispatch boundary and unsigned address comparison. See below for the placement limit.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_Channel.h>
#include <nw/snd/snd_Util.h>
#include <nw/snd/snd_HardwareManager.h>
#include <nw/snd/snd_VoiceManager.h>
#include <nw/snd/snd_ChannelManager.h>
#include <nw/snd/snd_Global.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

namespace
{
u8 GetNwInterpolationTypeFromHardwareManager()
{
    u8 result = 0;
    switch (HardwareManager::GetInstance().GetSrcType())
    {
    case SRC_TYPE_NONE:
        result = 2;
        break;
    case SRC_TYPE_LINEAR:
        result = 1;
        break;
    case SRC_TYPE_4TAP:
        //! Fallthrough
        break;
    }

    return result;
}
} // namespace

void Channel::InitParam(ChannelCallback callback, u32 callbackData)
{
    m_pNextLink = NULL;

    m_Callback = callback;
    m_CallbackData = callbackData;

    m_PauseFlag = false;
    m_AutoSweep = true;
    m_ReleasePriorityFixFlag = false;
    m_IsIgnoreNoteOff = false;

    m_LoopFlag = false;
    m_LoopStartFrame = 0;
    m_OriginalLoopStartFrame = 0;   // retail
    m_StartOffsetSamples = 0;       // retail

    m_Length = 0;
    m_Key = KEY_INIT;
    m_OriginalKey = ORIGINAL_KEY_INIT;
    m_InitPan = 0.0f;
    m_InitSurroundPan = 0.0f;
    m_Tune = 1.0f;

    m_Cent = 0.0f;
    m_CentPitch = 1.0f;

    m_UserVolume = 1.0f;
    m_UserPitch = 0.0f;
    m_UserPitchRatio = 1.0f;
    m_UserPan = 0.0f;
    m_UserSurroundPan = 0.0f;
    m_UserLpfFreq = 0.0f;
    m_BiquadType = 0;       // retail: 0 (3.7.4 stores -1, "invalid type")
    m_BiquadValue = 0.0f;
    m_MainSend = 0.0f;
    for (int i = 0; i < AUX_BUS_NUM; i++)
    {
        m_FxSend[i] = 0.0f;
    }

    m_SilenceVolume.InitValue(SILENCE_VOLUME_MAX);

    m_SweepPitch = 0.0f;
    m_SweepLength = 0;
    m_SweepCounter = 0;

    m_CurveAdshr.Initialize();
    for (int i = 0; i < MOD_COUNT; i++)     // retail: four LFOs
    {
        m_Lfo[i].GetParam().Initialize();
        m_LfoTarget[i] = LFO_TARGET_PITCH;
    }

    // retail: no pan mode / pan curve members (3.7.4 stores PAN_MODE_DUAL, PAN_CURVE_SQRT here)

    m_KeyGroupId = 0;
    m_InterpolationType = GetNwInterpolationTypeFromHardwareManager();
    m_InstrumentVolume = 1.0f;      // retail (3.7.4: m_InitVolume = 1.0f after m_OriginalKey)
    m_Velocity = 1.0f;              // retail
}

void Channel::Stop()
{
    if (m_pVoice == NULL)
        return;

    m_pVoice->Stop();
    m_pVoice->Free();
    m_pVoice = NULL;

    m_PauseFlag = false;
    m_ActiveFlag = false;

    if (m_Callback != NULL)
    {
        m_Callback(this, CALLBACK_STATUS_STOPPED, m_CallbackData);
    }

    if (m_AllocFlag)
    {
        m_AllocFlag = false;
        ChannelManager::GetInstance().Free(this);
    }
}

void Channel::UpdateSweep(int count)
{
    m_SweepCounter += count;
    if (m_SweepCounter > m_SweepLength)
    {
        m_SweepCounter = m_SweepLength;
    }
}

/* Tool-driven spelling: `inline`. Upstream defines GetSweepValue out of line in this file; the image holds
 * no copy (Update, its only caller, expands it), and an out-of-line definition would emit a function the
 * in-place link has no address for. */
inline f32 Channel::GetSweepValue() const
{
    if (m_SweepPitch == 0.0f)
        return 0.0f;
    if (m_SweepCounter >= m_SweepLength)
        return 0.0f;

    f32 sweep = m_SweepPitch;
    sweep *= m_SweepLength - m_SweepCounter;

    sweep /= m_SweepLength;

    return sweep;
}

void Channel::Update(bool doPeriodicProc)
{
    if (!m_ActiveFlag)
        return;

    if (m_PauseFlag)
    {
        doPeriodicProc = false;
    }

    m_SilenceVolume.Update();
    // retail: velocity squared times the instrument volume, in place of m_InitVolume
    // (the four LFO loops below are retail as well; 3.7.4 has one LFO)
    register f32 volume = m_Velocity * m_Velocity * m_InstrumentVolume * m_UserVolume * m_SilenceVolume.GetValue() / SILENCE_VOLUME_MAX;

    if (m_CurveAdshr.GetStatus() == CurveAdshr::STATUS_RELEASE && m_CurveAdshr.GetValue() < -90.4f)
    {
        Stop();
        return;
    }

    f32 cent = m_Key - m_OriginalKey + m_UserPitch + GetSweepValue();
    for (int i = 0; i < MOD_COUNT; i++)
    {
        if (m_LfoTarget[i] == LFO_TARGET_PITCH)
        {
            cent += m_Lfo[i].GetValue();
        }
    }

    register f32 pitch;
    if (cent == m_Cent)
    {
        pitch = m_CentPitch;
    }
    else
    {
        pitch = Util::CalcPitchRatio(static_cast<s32>(cent * (1 << Util::PITCH_DIVISION_BIT)));
        m_Cent = cent;
        m_CentPitch = pitch;
    }

    pitch = pitch * m_Tune * m_UserPitchRatio;

    f32 pan = m_InitPan + m_UserPan;
    for (int i = 0; i < MOD_COUNT; i++)
    {
        if (m_LfoTarget[i] == LFO_TARGET_PAN)
        {
            pan += m_Lfo[i].GetValue();
        }
    }

    f32 surroundPan = m_InitSurroundPan + m_UserSurroundPan;

    if (doPeriodicProc)
    {
        if (m_AutoSweep)
        {
            UpdateSweep(HardwareManager::SOUND_FRAME_INTERVAL_MSEC);
        }
        for (int i = 0; i < MOD_COUNT; i++)
        {
            m_Lfo[i].Update(HardwareManager::SOUND_FRAME_INTERVAL_MSEC);
        }
        m_CurveAdshr.Update(HardwareManager::SOUND_FRAME_INTERVAL_MSEC);
    }

    f32 lpfFreq = 1.0f + m_UserLpfFreq;

    volume *= Util::CalcVolumeRatio(m_CurveAdshr.GetValue());
    for (int i = 0; i < MOD_COUNT; i++)
    {
        if (m_LfoTarget[i] == LFO_TARGET_VOLUME)
        {
            volume *= Util::CalcVolumeRatio(m_Lfo[i].GetValue() * 6.0f);
        }
    }

    if (m_pVoice != NULL)
    {
        m_pVoice->SetVolume(volume);
        m_pVoice->SetPitch(pitch);
        m_pVoice->SetPan(pan);
        m_pVoice->SetSurroundPan(surroundPan);

        m_pVoice->SetLpfFreq(lpfFreq);
        m_pVoice->SetBiquadFilter(m_BiquadType, m_BiquadValue);

        m_pVoice->SetMainSend(m_MainSend);
        for (int i = 0; i < AUX_BUS_NUM; i++)
        {
            m_pVoice->SetFxSend(static_cast<AuxBus>(i), m_FxSend[i]);
        }
    }
}

// The retail Disposer table at 00224a78 has two null destructor slots. Defining the virtual
// key here emits both destructors and their table, which the adopted models cannot place.
// Keep the original class and virtual slot; expose just its dispatch target under the address
// name. The C boundary borrows the voice and buffers but only the Disposer mutates its Channel.
// Output-shaping: the walk lives directly here. Wrapping the entire pinned body in an inline
// member adds one entry row. Cancellation is inline, with Stop expanded as in Update.
inline void Channel::Disposer::Cancel()
{
    if (m_pChannel->m_Callback != NULL)
    {
        m_pChannel->m_Callback(m_pChannel, CALLBACK_STATUS_CANCEL, m_pChannel->m_CallbackData);
        m_pChannel->m_Callback = NULL;
    }
    m_pChannel->Stop();
}

extern "C" void func_001d9580(Channel::Disposer* disposer, const void* start, const void* end)
{
    if (disposer->GetVoice() == NULL)
        return;

    bool disposeFlag = false;
    int channelCount = disposer->GetVoice()->GetChannelCount();

    for (int channelIndex = 0; channelIndex < channelCount; channelIndex++)
    {
        for (int waveBufferIndex = 0; waveBufferIndex < Channel::WAVE_BUFFER_MAX; waveBufferIndex++)
        {
            const nn::snd::CTR::WaveBuffer& waveBuffer = disposer->GetWaveBuffer(channelIndex, waveBufferIndex);
            if (waveBuffer.status == nn::snd::CTR::WaveBuffer::STATUS_FREE ||
                waveBuffer.status == nn::snd::CTR::WaveBuffer::STATUS_DONE)
            {
                continue;
            }

            // The disposed interval need not be part of this buffer's allocation. Compare
            // target addresses, retaining the inclusive end test of the pinned implementation.
            const void* bufferEnd = ut::AddOffsetToPtr(
                waveBuffer.bufferAddress,
                Util::GetByteBySample(waveBuffer.sampleLength, disposer->GetVoice()->GetFormat()));
            if (reinterpret_cast<uptr>(start) <= reinterpret_cast<uptr>(bufferEnd) &&
                reinterpret_cast<uptr>(end) >= reinterpret_cast<uptr>(waveBuffer.bufferAddress))
            {
                disposeFlag = true;
                break;
            }
        }
    }

    if (disposeFlag)
    {
        disposer->Cancel();
    }
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
