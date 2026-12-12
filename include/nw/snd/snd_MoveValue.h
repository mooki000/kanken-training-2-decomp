/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_MoveValue.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: public header unchanged except standalone relative include paths
 * Modified 2026-12-11: GetValue interpolates with the counter and frame count themselves; the
 *   3.7.4 conversions to ValueType are absent in the retail (3.7.5) image. Evidence: Channel::Update
 *   (0x0014f304, MoveValue<u8, u16>) and SequenceTrack::SetSilence (0x001d4adc, the channels' silence
 *   volume) MATCH with this body and MISMATCH with the 3.7.4 one (row counts in
 *   docs/known-issues-c050-snd-sequence-model-r2.md); the uncredited MmlParser::CommandProc (0x001f30ec)
 *   also never narrows the two s16 counters.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_MOVE_VALUE_H_
#define NW_SND_MOVE_VALUE_H_

namespace nw { 
namespace snd { 
namespace internal {

template <typename ValueType, typename CountType>
class MoveValue
{
public:
    MoveValue(): 
        m_Origin(0), 
        m_Target(0), 
        m_Frame(0), 
        m_Counter(0)
        {
    }

    void InitValue(ValueType value)
    {
        m_Origin  = value;
        m_Target  = value;
        m_Frame   = 0;
        m_Counter = 0;
    }

    void SetTarget(ValueType targetValue, CountType frames)
    {
        m_Origin  = GetValue();
        m_Target  = targetValue;
        m_Frame   = frames;
        m_Counter = 0;
    }

    ValueType GetTarget() const
    {
        return m_Target;
    }

    ValueType GetValue() const
    {
        if (IsFinished())
            return m_Target;

        // Retail: keep the counter and frame in the promoted arithmetic until the final conversion.
        return static_cast<ValueType>(m_Origin + (m_Target - m_Origin) * m_Counter / m_Frame);
    }

    void Update()
    {
        if (m_Counter < m_Frame)
            ++m_Counter;
    }

    bool IsFinished() const
    {
        return m_Counter >= m_Frame;
    }

    CountType GetRemainingCount() const
    {
        if (IsFinished())
            return static_cast<CountType>(0);

        return m_Frame - m_Counter;
    }

private:
    ValueType m_Origin;
    ValueType m_Target;
    CountType m_Frame;
    CountType m_Counter;
};

} // namespace internal
} // namespace snd
} // namespace nw

#endif // NW_SND_MOVE_VALUE_H_

