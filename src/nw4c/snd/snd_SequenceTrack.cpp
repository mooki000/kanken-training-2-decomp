/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SequenceTrack.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: the SequenceTrack members of this file that have a copy in the retail image,
 *   against the retail SequenceTrack, SequenceSoundPlayer and Channel layouts (include/nw/snd/); debug
 *   assertions omitted. Statements are the upstream ones unless a comment says "retail"; the tool-driven
 *   spellings are commented at UpdateChannelRelease and StopAllChannel.
 * Modified 2026-12-12: document the pooled lifetime bug; use the signed retail filter type.
 * Modified 2026-12-13: explain the flag's lifetime and the silence duration rollover.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SequenceTrack.h>

#include <nw/snd/snd_SequenceSoundPlayer.h>
#include <nw/snd/snd_HardwareManager.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

void SequenceTrack::InitParam()
{
    m_ExtVolume = 1.0f;
    m_ExtPitch = 1.0f;
    m_ExtPan = 0.0f;
    m_ExtSurroundPan = 0.0f;
    m_PanRange = 1.0f;

    m_ParserTrackParam.baseAddr = NULL;
    m_ParserTrackParam.currentAddr = NULL;

    m_ParserTrackParam.cmpFlag = true;
    m_ParserTrackParam.noteWaitFlag = true;
    m_ParserTrackParam.tieFlag = false;
    m_ParserTrackParam.monophonicFlag = false;

    m_ParserTrackParam.callStackDepth = 0;

    // Neither construction nor InitParam sets frontBypassFlag. It can be indeterminate
    // until Setup registers the track (0x00151708), before the parser can play it.
    m_ParserTrackParam.wait = 0;

    m_ParserTrackParam.muteFlag = false;
    m_ParserTrackParam.silenceFlag = false;
    m_ParserTrackParam.noteFinishWait = false;
    m_ParserTrackParam.portaFlag = false;
    m_ParserTrackParam.damperFlag = false;

    m_ParserTrackParam.bankIndex = 0;
    m_ParserTrackParam.prgNo = 0;

    for (int i = 0; i < MOD_COUNT; i++)     // retail: four LFO sets
    {
        m_ParserTrackParam.lfoParam[i].Initialize();
        m_ParserTrackParam.lfoTarget[i] = Channel::LFO_TARGET_PITCH;
    }
    m_ParserTrackParam.sweepPitch = 0.0f;

    m_ParserTrackParam.volume.InitValue(127);
    m_ParserTrackParam.volume2.InitValue(127);      // retail: a move value, initialized after volume (3.7.4: volume2 = 127 after surroundPan)
    m_ParserTrackParam.pan.InitValue(0);
    m_ParserTrackParam.surroundPan.InitValue(0);
    m_ParserTrackParam.velocityRange = 127;
    m_ParserTrackParam.pitchBend.InitValue(0);
    m_ParserTrackParam.bendRange = DEFAULT_BENDRANGE;
    m_ParserTrackParam.initPan = 0;
    m_ParserTrackParam.transpose = 0;
    m_ParserTrackParam.priority = DEFAULT_PRIORITY;
    m_ParserTrackParam.portaKey = DEFAULT_PORTA_KEY;
    m_ParserTrackParam.portaTime = 0;

    m_ParserTrackParam.attack = INVALID_ENVELOPE;
    m_ParserTrackParam.decay = INVALID_ENVELOPE;
    m_ParserTrackParam.sustain = INVALID_ENVELOPE;
    m_ParserTrackParam.release = INVALID_ENVELOPE;
    m_ParserTrackParam.envHold = INVALID_ENVELOPE;

    m_ParserTrackParam.mainSend = 127;
    for (int i = 0; i < AUX_BUS_NUM; i++)
    {
        m_ParserTrackParam.fxSend[i] = 0;
    }

    m_ParserTrackParam.lpfFreq = 0.0f;
    m_ParserTrackParam.biquadType = 0;
    m_ParserTrackParam.biquadValue = 0;

    for(int varNo = 0; varNo < TRACK_VARIABLE_NUM ; varNo++)
    {
        m_TrackVariable[varNo] = SequenceSoundPlayer::VARIABLE_DEFAULT_VALUE;
    }
}

void SequenceTrack::SetSeqData(const void* seqBase, s32 seqOffset)
{
    m_ParserTrackParam.baseAddr = static_cast<const u8*>(seqBase);
    m_ParserTrackParam.currentAddr = m_ParserTrackParam.baseAddr + seqOffset;
}

void SequenceTrack::Open()
{
    m_ParserTrackParam.noteFinishWait = false;
    m_ParserTrackParam.callStackDepth = 0;
    m_ParserTrackParam.wait = 0;

    m_OpenFlag = true;
}

void SequenceTrack::Close()
{
    ReleaseAllChannel(-1);
    FreeAllChannel();

    m_OpenFlag = false;
}

/* Tool-driven spelling: `inline`. Upstream defines UpdateChannelRelease out of line; the image holds no copy
 * (UpdateChannelLength, its caller in this file, expands it). */
inline void SequenceTrack::UpdateChannelRelease(Channel* channel)
{
    if ((channel->GetLength() == 0) && (!channel->IsRelease()))
    {
        if (!m_ParserTrackParam.damperFlag)
        {
            channel->NoteOff();
        }
    }
}

int SequenceTrack::ParseNextTick(bool doNoteOn)
{
    if (!m_OpenFlag)
    {
        return 0;
    }

    m_ParserTrackParam.volume.Update();
    m_ParserTrackParam.volume2.Update();    // retail
    m_ParserTrackParam.pan.Update();
    m_ParserTrackParam.surroundPan.Update();
    m_ParserTrackParam.pitchBend.Update();

    if (m_ParserTrackParam.noteFinishWait)
    {
        if (m_pChannelList != NULL)
        {
            return 1;
        }
        m_ParserTrackParam.noteFinishWait = false;
    }
    if (m_ParserTrackParam.wait > 0)
    {
        m_ParserTrackParam.wait--;
        if (m_ParserTrackParam.wait > 0)
        {
            return 1;
        }
    }

    if (m_ParserTrackParam.currentAddr != NULL)
    {
        // retail: at most 10000 commands are parsed in one tick (3.7.4 has no limit); the literal is the
        // image's, no name is known for it
        int count = 0;
        while(m_ParserTrackParam.wait == 0 && ! m_ParserTrackParam.noteFinishWait)
        {
            if (++count > 10000)
            {
                break;
            }

            ParseResult result = Parse(doNoteOn);
            if (result == PARSE_RESULT_FINISH)
            {
                return -1;
            }
        }
    }

    return 1;
}

void SequenceTrack::UpdateChannelLength()
{
    if (!m_OpenFlag)
    {
        return;
    }

    Channel* channel = m_pChannelList;
    while(channel != NULL)
    {
        if (channel->GetLength() > 0)
        {
            channel->SetLength(channel->GetLength() - 1);
        }

        UpdateChannelRelease(channel);

        if (!channel->IsAutoUpdateSweep())
        {
            channel->UpdateSweep(1);
        }

        channel = channel->GetNextTrackChannel();
    }
}

/* Tool-driven spelling: `inline`. Upstream defines StopAllChannel out of line; the image holds no copy
 * (SetMute, its caller in this file, expands it). */
inline void SequenceTrack::StopAllChannel()
{
    Channel* channel = m_pChannelList;

    while(channel != NULL)
    {
        Channel::FreeChannel(channel);
        channel->Stop();
        /* ORIGINAL BUG: Stop can return an allocated channel to the pool. Free
         * (0x00182994) destroys it before this link is read. The surviving link
         * in the pool storage does not extend the object's lifetime. */
        channel = channel->GetNextTrackChannel();
    }

    m_pChannelList = NULL;
}

void SequenceTrack::ReleaseAllChannel(int release)
{
    UpdateChannelParam();

    Channel* channel = m_pChannelList;
    while(channel != NULL)
    {
        if (channel->IsActive())
        {
            if (release >= 0)
            {
                channel->SetRelease(static_cast<u8>(release));
            }
            channel->Release();
        }
        channel = channel->GetNextTrackChannel();
    }
}

void SequenceTrack::PauseAllChannel(bool flag)
{
    Channel* channel = m_pChannelList;

    while(channel != NULL)
    {
        if (channel->IsActive() && (channel->IsPause() != flag))
        {
            channel->Pause(flag);
        }
        channel = channel->GetNextTrackChannel();
    }
}

void SequenceTrack::FreeAllChannel()
{
    Channel* channel = m_pChannelList;

    while(channel != NULL)
    {
        Channel::FreeChannel(channel);
        channel = channel->GetNextTrackChannel();
    }
    m_pChannelList = NULL;
}

void SequenceTrack::ChannelCallbackFunc(Channel* dropChannel,
    Channel::ChannelCallbackStatus status, u32 userData)
{
    SequenceTrack* track = reinterpret_cast<SequenceTrack*>(userData);

    switch (status)
    {
    case Channel::CALLBACK_STATUS_STOPPED:
    case Channel::CALLBACK_STATUS_FINISH:
        Channel::FreeChannel(dropChannel);
        break;
    }

    if (track->m_pSequenceSoundPlayer != NULL)
    {
        track->m_pSequenceSoundPlayer->ChannelCallback(dropChannel);
    }

    if (track->m_pChannelList == dropChannel)
    {
        track->m_pChannelList = dropChannel->GetNextTrackChannel();
        return;
    }

    /* ORIGINAL BUG: when the track's channel list is empty (m_pChannelList is NULL) the loop below reads
     * through a NULL channel. [INFERENCE] The program does not reach it: the members of this file that
     * empty the list (FreeAllChannel, StopAllChannel) first clear each channel's callback with
     * Channel::FreeChannel. */
    Channel* channel = track->m_pChannelList;
    while(channel->GetNextTrackChannel() != NULL)
    {
        if (channel->GetNextTrackChannel() == dropChannel)
        {
            channel->SetNextTrackChannel(dropChannel->GetNextTrackChannel());
            return;
        }
        channel = channel->GetNextTrackChannel();
    }
}

void SequenceTrack::SetMute(SeqMute mute)
{
    switch (mute)
    {
    case SEQ_MUTE_OFF:
        m_ParserTrackParam.muteFlag = false;
        break;
    case SEQ_MUTE_STOP:
        StopAllChannel();
        m_ParserTrackParam.muteFlag = true;
        break;
    case SEQ_MUTE_RELEASE:
        ReleaseAllChannel(-1);
        FreeAllChannel();
        m_ParserTrackParam.muteFlag = true;
        break;
    case SEQ_MUTE_NO_STOP:
        m_ParserTrackParam.muteFlag = true;
        break;
    }
}

void SequenceTrack::SetSilence(bool silenceFlag, int fadeTimes)
{
    m_ParserTrackParam.silenceFlag = silenceFlag;

    Channel* channel = m_pChannelList;
    while(channel != NULL)
    {
        // ORIGINAL BUG: the rounded frame count narrows to u16 in Channel::SetSilence.
        // 327675 ms takes 65535 frames; 327676..327680 ms wraps to zero, so an
        // attached channel jumps straight to its target. 327681 ms takes one frame.
        channel->SetSilence(silenceFlag,
            (fadeTimes + HardwareManager::SOUND_FRAME_INTERVAL_MSEC - 1) /
              HardwareManager::SOUND_FRAME_INTERVAL_MSEC);
        channel = channel->GetNextTrackChannel();
    }
}

void SequenceTrack::SetBiquadFilter(int type, float value)
{
    m_ParserTrackParam.biquadType = static_cast<s8>( type );  // retail: signed field
    m_ParserTrackParam.biquadValue = value;
}

vs16* SequenceTrack::GetVariablePtr(int varNo)
{
    /* ORIGINAL BUG: a negative varNo passes the signed bound check, and the address that many entries
     * before m_TrackVariable is returned (the release build has no range assertion). [INFERENCE] The
     * program's callers do not pass one: MmlParser::GetVariablePtr passes varNo - 32 for a byte operand
     * in [32, 48), and SequenceSoundPlayer::CallSequenceUserprocCallback passes 0. */
    if (varNo < TRACK_VARIABLE_NUM)
    {
        return & m_TrackVariable[varNo];
    }
    else
    {
        return NULL;
    }
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw
