/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_CurveLfo.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: standalone UTF-8 and relative include normalization.
 * Modified 2026-12-11: retail (3.7.5) layout. CurveLfoParam keeps two bytes in the padding:
 *   CurveLfoParam::Initialize (0x0017e818) clears +0x0d and +0x0e, CurveLfo::Update (0x00151928) starts
 *   the counter at the byte at +0x0e / 127, and GetValue (0x0017e6c8, uncredited) selects its waveform by
 *   the byte at +0x0d. CurveLfo is 0x20 bytes (Channel keeps four at a stride of 0x20, Channel::InitParam
 *   0x001d96e8 and Channel::Update 0x0014f304): a float at +0x18 and two flag bytes at +0x1c/+0x1d follow
 *   m_Counter (the accepted Reset 0x001d98f4 and the constructor 0x001d9920 store 1.0, false, false;
 *   Update sets +0x1c on its first run and +0x1d when the counter passes 1.0; GetValue keeps its last
 *   random value at +0x18). Both members are compiled natively in src/nw4c/snd/snd_CurveLfo.cpp and
 *   MATCH. [INFERENCE] the five names.
 * Modified 2026-12-12: GetValue is const but refreshes the cached value at
 *   +0x18 (0x0017e738). Only the cache is mutable.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_CURVE_LFO_H_
#define NW_SND_CURVE_LFO_H_

#include "../../nn/types.h"

namespace nw {
namespace snd {
namespace internal {

struct CurveLfoParam
{
    f32 depth;
    f32 speed;
    u32 delay;
    u8  range;
    u8  curve;                  // Retail: +0x0d; [INFERENCE] name
    u8  phase;                  // Retail: +0x0e; [INFERENCE] name
    u8  padding[1];

    CurveLfoParam() { Initialize(); }
    void Initialize();
};

class CurveLfo
{
private:
    static const int TABLE_SIZE = 32;
    static const int PERIOD = TABLE_SIZE * 4;

private:
    static s8 GetSinIdx(int index);

public:
    // Retail: the constructor also sets the three members after m_Counter (accepted unit for 0x001d9920:
    // parameter defaults, delay counter 0, counter 0, +0x18 = 1.0, both flags false)
    CurveLfo() : 
        m_DelayCounter(0), 
        m_Counter(0.0f),
        m_RandomValue(1.0f),
        m_IsStart(false),
        m_IsNext(false)
        {
    }
    void Reset();

    void Update(int msec);
    f32  GetValue() const;

    void SetParam(const CurveLfoParam& lfoParam) { m_Param = lfoParam; }
    CurveLfoParam& GetParam() { return m_Param; }
    const CurveLfoParam& GetParam() const { return m_Param; }

private:
    CurveLfoParam m_Param;
    u32      m_DelayCounter;
    f32      m_Counter;
    mutable f32 m_RandomValue;  // Retail: +0x18; [INFERENCE] name
    bool     m_IsStart;         // Retail: +0x1c; [INFERENCE] name
    bool     m_IsNext;          // Retail: +0x1d; [INFERENCE] name
};

} // namespace internal
} // namespace snd
} // namespace nw


#endif // NW_SND_CURVE_LFO_H_

