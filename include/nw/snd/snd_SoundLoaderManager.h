/* SPDX-License-Identifier: GPL-3.0-only
 * Project reconstruction, 2026-12-12. Retail loader managers, absent in 3.7.4.
 * [INFERENCE] Class and member names. SetupSequenceSound (0x00148f70) and
 * SetupWaveSound (0x00148bd0) partition the setup buffer, populate the free
 * lists and register these embedded callbacks with SoundThread (0x0014bc70).
 * OnBeginSoundFrame (0x002162e8 and 0x00216284) moves finished loaders from
 * +0x20 back to +0x14; their links are at +0x80 and +0x44 respectively.
 */
#ifndef NW_SND_SOUND_LOADER_MANAGER_H_
#define NW_SND_SOUND_LOADER_MANAGER_H_

#include "snd_SoundThread.h"

namespace nw {
namespace snd {
namespace internal {
namespace driver {

class SequenceSoundLoader;
class WaveSoundLoader;

class SequenceSoundLoaderManager : public SoundThread::SoundFrameCallback
{
public:
    virtual void OnBeginSoundFrame();

private:
    SequenceSoundLoader* m_pBuffer;
    u32 m_Unknown10;
    ut::LinkList<SequenceSoundLoader, 0x80> m_FreeList;
    ut::LinkList<SequenceSoundLoader, 0x80> m_FreeReqList;
};

class WaveSoundLoaderManager : public SoundThread::SoundFrameCallback
{
public:
    virtual void OnBeginSoundFrame();

private:
    WaveSoundLoader* m_pBuffer;
    u32 m_Unknown10;
    ut::LinkList<WaveSoundLoader, 0x44> m_FreeList;
    ut::LinkList<WaveSoundLoader, 0x44> m_FreeReqList;
};

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw

#endif // NW_SND_SOUND_LOADER_MANAGER_H_
