/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_MmlParser.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: standalone UTF-8 and relative include normalization.
 * Modified 2026-12-12: inline Read16, ReadVar and GetVariablePtr from the pinned
 *   sources/libraries/snd/snd_MmlParser.cpp. ReadArg expands them; compiling them
 *   out of line also emits three unused bodies with no matching retail copies.
 *   Omit the debug assertions and use unsigned wrap for variable-length arguments.
 * Modified 2026-12-13: share the retail ten-frame stack bound with the track.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_MML_PARSER_H_
#define NW_SND_MML_PARSER_H_

#include "snd_Global.h"
#include "snd_SequenceSoundPlayer.h"
#include "snd_SequenceTrack.h"

namespace nw { 
namespace snd { 
namespace internal { 
namespace driver {

class MmlSequenceTrack;

class MmlParser
{
public:
    static const int PAN_CENTER = 64;
    static const int SURROUND_PAN_CENTER = 64;
    static const int CALL_STACK_DEPTH   = SequenceTrack::CALL_STACK_DEPTH;
    static const int TEMPO_MIN = 0;
    static const int TEMPO_MAX = 1023;
private:
    enum SeqArgType
    {
        SEQ_ARG_NONE,
        SEQ_ARG_U8,
        SEQ_ARG_S16,
        SEQ_ARG_VMIDI,
        SEQ_ARG_RANDOM,
        SEQ_ARG_VARIABLE
    };
public:
    SequenceTrack::ParseResult Parse(MmlSequenceTrack* track, bool doNoteOn) const;

    virtual ~MmlParser() {}

    static u32 ParseAllocTrack(const void* baseAddress, u32 seqOffset, u32* allocTrack);
    
    static void EnablePrintVar(bool enble) { mPrintVarEnabledFlag = enble; }
    static bool IsEnabledPrintVar() { return mPrintVarEnabledFlag; }
protected:
    virtual void CommandProc(MmlSequenceTrack* track, u32 command, s32 commandArg1, s32 commandArg2) const;
    virtual void NoteOnCommandProc(MmlSequenceTrack* track, int key, int velocity, s32 length, bool tieFlag) const;

private:
    static bool mPrintVarEnabledFlag;

    u8 ReadByte(const u8** ptr) const { return *(*ptr)++; }
    void UnreadByte( const u8** ptr) const { --(*ptr); }
    u16 Read16(const u8** ptr) const
    {
        u16 value = ReadByte(ptr);
        value <<= 8;
        value |= ReadByte(ptr);
        return value;
    }
    u32 Read24(const u8** ptr) const;
    s32 ReadVar(const u8** ptr) const
    {
        /* ORIGINAL BUG: the release reader has no continuation-byte limit. Use unsigned
         * arithmetic to reproduce the 32-bit wrap of an overlong argument. */
        u32 value = 0;
        u8 b;
        do
        {
            b = ReadByte(ptr);
            value = (value << 7) | (b & 0x7f);
        } while (b & 0x80);
        return static_cast<s32>(value);
    }
    s32 ReadArg(const u8** ptr, SequenceSoundPlayer* player, SequenceTrack* track, SeqArgType argType) const;
    vs16* GetVariablePtr(SequenceSoundPlayer* player, SequenceTrack* track, int varNo) const
    {
        if (varNo < SequenceSoundPlayer::PLAYER_VARIABLE_NUM + SequenceSoundPlayer::GLOBAL_VARIABLE_NUM)
        {
            return player->GetVariablePtr(varNo);
        }
        else if (varNo < SequenceSoundPlayer::PLAYER_VARIABLE_NUM
            + SequenceSoundPlayer::GLOBAL_VARIABLE_NUM + SequenceTrack::TRACK_VARIABLE_NUM)
        {
            return track->GetVariablePtr(varNo - SequenceSoundPlayer::PLAYER_VARIABLE_NUM
                - SequenceSoundPlayer::GLOBAL_VARIABLE_NUM);
        }
        else
        {
            return NULL;
        }
    }
};

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw

#endif // NW_SND_MML_PARSER_H_

