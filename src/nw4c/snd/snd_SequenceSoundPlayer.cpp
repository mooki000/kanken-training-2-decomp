/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SequenceSoundPlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: InitSequenceSoundPlayer, GetVariablePtr, GetPlayerTrack and
 *   CallSequenceUserprocCallback against the retail SequenceSoundPlayer layout (0x1b0 bytes,
 *   include/nw/snd/snd_SequenceSoundPlayer.h); upstream statements unchanged, debug assertions omitted.
 * Modified 2026-12-12: SetGlobalVariable, FinishPlayer and NoteOn. Retail unregisters
 *   separately from clearing the started flag and expands CloseTrack in FinishPlayer.
 * Modified 2026-12-13: use the shared retail member constants. Taking just these
 *   two member addresses here omits the surrounding constants and changes the loads.
 *   Instantiate the float specialization used by the six one-parameter commands.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SequenceSoundPlayer.h>
#include <nw/snd/snd_SequenceTrack.h>
#include <nw/snd/snd_SequenceTrackAllocator.h>
#include <nw/snd/snd_SequenceTrackSetters.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

void SequenceSoundPlayer::InitSequenceSoundPlayer()
{
    for(int variableNo = 0 ; variableNo < GLOBAL_VARIABLE_NUM ; variableNo++)
    {
        m_GlobalVariable[variableNo] = VARIABLE_DEFAULT_VALUE;
    }
}

void SequenceSoundPlayer::SetGlobalVariable(int varNo, s16 var)
{
    /* ORIGINAL BUG: without the debug range assertion a negative index or one at least
     * GLOBAL_VARIABLE_NUM writes outside the array. [INFERENCE] Callers provide a valid index. */
    m_GlobalVariable[varNo] = var;
}

vs16* SequenceSoundPlayer::GetVariablePtr(int varNo)
{
    /* ORIGINAL BUG: a negative varNo passes the signed bound check, and the address that many entries
     * before m_LocalVariable is returned (the release build has no range assertion). [INFERENCE] The
     * program's callers do not pass one: MmlParser::GetVariablePtr passes a variable number read from the
     * sequence data as a byte (below 32 on this path), and CallSequenceUserprocCallback passes 0 and 16. */
    if (varNo < PLAYER_VARIABLE_NUM)
    {
        return &m_LocalVariable[varNo];
    }
    else if (varNo < PLAYER_VARIABLE_NUM + GLOBAL_VARIABLE_NUM)
    {
        return &m_GlobalVariable[varNo - PLAYER_VARIABLE_NUM];
    }
    else
    {
        return NULL;
    }
}

SequenceTrack* SequenceSoundPlayer::GetPlayerTrack(int trackNo)
{
    /* ORIGINAL BUG: a negative trackNo passes the bound check, and the word that many entries before
     * m_pTracks is returned as a track (the release build has no range assertion). [INFERENCE] The
     * program's callers do not pass one: the MML open-track command passes its byte operand, and the
     * driver command passes the track number the application gave. */
    if (trackNo > TRACK_NUM_PER_PLAYER - 1)
    {
        return NULL;
    }

    return m_pTracks[trackNo];
}

void SequenceSoundPlayer::SetTrackSilence(unsigned long trackBitFlag, bool silenceFlag, int fadeTimes)
{
    SetTrackParam(trackBitFlag, data_0021df3c.silence, silenceFlag, fadeTimes);
}

void SequenceSoundPlayer::SetTrackBiquadFilter(u32 trackBitFlag, int type, float value)
{
    SetTrackParam(trackBitFlag, data_0021df3c.biquadFilter, type, value);
}

template void SequenceSoundPlayer::SetTrackParam<float>(u32, void (SequenceTrack::*)(float), float);

void SequenceSoundPlayer::FinishPlayer()
{
    if (m_IsRegisterPlayerCallback)
    {
        SoundThread::GetInstance().UnregisterPlayerCallback(this);
        m_IsRegisterPlayerCallback = false;
    }
    if (m_StartedFlag)
    {
        m_StartedFlag = false;
    }

    for (int trackNo = 0; trackNo < TRACK_NUM_PER_PLAYER; ++trackNo)
    {
        // CloseTrack is expanded here. Reload the slot after Close, as in the pinned implementation.
        SequenceTrack* track = GetPlayerTrack(trackNo);
        if (track != NULL)
        {
            track->Close();
            m_pSequenceTrackAllocator->FreeTrack(m_pTracks[trackNo]);
            m_pTracks[trackNo] = NULL;
        }
    }
}

void SequenceSoundPlayer::CallSequenceUserprocCallback(u16 procId, SequenceTrack* track)
{
    if (m_SequenceUserprocCallback == NULL)
    {
        return;
    }

    SequenceTrack::ParserTrackParam& trackParam = track->GetParserTrackParam();

    SequenceUserprocCallbackParam param;
    param.localVariable = GetVariablePtr(0);
    param.globalVariable = GetVariablePtr(16);
    param.trackVariable = track->GetVariablePtr(0);
    param.cmpFlag = trackParam.cmpFlag;

    m_SequenceUserprocCallback(
        procId,
        &param,
        m_pSequenceUserprocCallbackArg
    );

    trackParam.cmpFlag = param.cmpFlag;
}

Channel* SequenceSoundPlayer::NoteOn(u8 bankIndex, const NoteOnInfo& noteOnInfo)
{
    Channel* channel = m_ParserParam.callback->NoteOn(this, bankIndex, noteOnInfo);
    return channel;
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
