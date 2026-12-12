/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_HardwareManager.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: standalone UTF-8 and relative include normalization.
 * Modified 2026-12-11: include nn/snd.h and qualify the two SDK aux-bus names so that the header
 *   compiles.
 * Modified 2026-12-12: retail manager layout and the callback contract shared with the C clients.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_HARDWARE_MANAGER_H_
#define NW_SND_HARDWARE_MANAGER_H_

#include "../../nn/snd.h"
#include "../ut/ut_LinkList.h"
#include "snd_FxBase.h"
#include "snd_Global.h"
#include "snd_MoveValue.h"
#include "snd_Util.h"
#include "snd_BiquadFilterCallback.h"
#include "snd_BiquadFilterPresets.h"

namespace nw { 
namespace snd { 
namespace internal { 
namespace driver {

class HardwareManager : public Util::Singleton<HardwareManager> // achieves the Util::Singleton symbol
{
public:
    typedef void (*HardwareCallback)();
public:
    HardwareManager();
    
    typedef ut::LinkList< FxBase, offsetof(FxBase, m_Link) > FxList;
    
    static const SampleFormat FX_SAMPLE_FORMAT = SAMPLE_FORMAT_PCM_S32;
    static const int FX_SAMPLE_RATE = 32728;
    static const s32 SOUND_BIQAUDS_COUNT = 128;
    static const u32 SOUND_FRAME_INTERVAL_MSEC = 5;
    static const u32 SOUND_VOICE_COUNT = NN_SND_VOICE_NUM;

    /* Initialization */
    void Initialize();
    void Finalize();
    void Update();

    /* Effects */
    bool AppendEffect(AuxBus bus, FxBase* pFx);
    bool AppendEffect(AuxBus bus, nn::snd::CTR::FxDelay* pFx);
    bool AppendEffect(AuxBus bus, nn::snd::CTR::FxReverb* pFx);
    void ClearEffect(AuxBus bus, int fadeTimes);
    bool IsFinishedClearEffect(AuxBus bus) const { return m_AuxFadeVolume[bus].IsFinished(); }
    void FinalizeEffect(AuxBus bus);

    /* Set Modes */
    void SetOutputMode(OutputMode mode);
    void SetMasterVolume(float volume, int fadeTimes);
    void SetBiquadFilterCallback(int type, const BiquadFilterCallback* cb);
    // Retail: same signature as the installed callback in func_00150570 and its caller 0x001543b8.
    static void AuxCallbackFunc(int** channels, unsigned sampleLength, void* userData);

    /* Inlines for sub-classes */
    bool IsInitialized() { return m_IsInitialized != 0; }
    OutputMode GetOutputMode() const { return m_OutputMode; }
    nn::os::Tick GetEffectProcessTick(AuxBus bus) const { return m_EffectProcessTick[bus]; }
    f32 GetMasterVolume() const { return m_MasterVolume.GetValue(); }
    SrcType GetSrcType() const { return m_SrcType; }
    const BiquadFilterCallback* GetBiquadFilterCallback(int type) { return m_BiquadFilterCallbackTable[type]; }

    f32 GetOutputVolume() const;

    static const BiquadFilterLpf        BIQUAD_FILTER_LPF;
    static const BiquadFilterHpf        BIQUAD_FILTER_HPF;
    static const BiquadFilterBpf512     BIQUAD_FILTER_BPF_512;
    static const BiquadFilterBpf1024    BIQUAD_FILTER_BPF_1024;
    static const BiquadFilterBpf2048    BIQUAD_FILTER_BPF_2048;
private:
    bool m_IsInitialized;

    OutputMode m_OutputMode;
    SrcType m_SrcType;

    MoveValue<f32, int> m_MasterVolume;
    // Retail: no reset ramp between master and aux. The constructor (0x001d5570)
    // builds two pairs of ramps and two lists; 0x00150570 uses +0x14 and +0x54.
    MoveValue<f32, int> m_AuxFadeVolume[AUX_BUS_NUM];   // +0x14
    MoveValue<f32, int> m_AuxUserVolume[AUX_BUS_NUM];   // +0x34 [INFERENCE] purpose
    FxList m_FxList[AUX_BUS_NUM];                        // +0x54
    ::AuxCallback m_AuxCallback[AUX_BUS_NUM];           // +0x6c

    // Initialize (0x001472a4) clears 128 entries and saves both callback contexts.
    const BiquadFilterCallback* m_BiquadFilterCallbackTable[BIQUAD_FILTER_TYPE_USER_MAX+1]; // +0x74
    void* m_AuxCallbackContext[AUX_BUS_NUM];             // +0x274
    nn::os::Tick m_EffectProcessTick[AUX_BUS_NUM];       // +0x280
    // Retail: four effect slots instead of a pair of wait counters. 0x0018362c
    // visits the bus's slots; see the common element layout in nn/snd_aux.h.
    ::AuxEffectSlot m_EffectSlots[AUX_BUS_NUM][2];      // +0x290
};

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw

#endif // NW_SND_HARDWARE_MANAGER_H_

