/* SPDX-License-Identifier: GPL-3.0-or-later
 * Project-owned declaration-only interface, derived from public NW4C uses at
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * No Nintendo SDK header consulted or copied. Opaque synchronization object
 * layouts are deliberately not guessed here; dependants needing them stay blocked.
 * Modified 2026-12-10: a synchronization object is given a size only where the image evidences
 *   it (integrator ruling 2026-12-10); it is then a class of that many unnamed words with the member
 *   functions NW4C uses, and what the words hold is not stated: InterCoreCriticalSection and LightEvent (below).
 */
#pragma once
#include "types.h"
namespace nn { namespace os {
uptr GetDeviceMemoryAddress();
size_t GetDeviceMemorySize();
class CriticalSection;
/* Retail: 12 bytes (2026-12-10). SoundThread embeds m_CriticalSection at +0x1c4.
 * The singleton getter (0x00185d1c) constructs the thread via 0x001807c0.
 * SoundThread::Initialize (0x001470c8) passes that member to the mutex initializer at
 * 0x00195ec4 (config/names.json CTR_OS_MutexInitialize), which initializes the
 * lock word at +0 (0x0012e560) and stores zero at +4 and +8; the two LinkLists that follow the
 * member start at SoundThread+0x1d0 and +0x1dc (UnregisterPlayerCallback 0x0017e634 and
 * RegisterPlayerCallback 0x0017e640 address the player list at +0x1dc). Enter and Leave: the
 * pinned snd_SoundThread.h uses (SoundThread::Lock/Unlock). */
class InterCoreCriticalSection {
public:
    void Enter();
    void Leave();
private:
    u32 m_Storage[3];
};
/* Retail: 8 bytes (2026-12-10). nw::snd BasicSoundPlayer embeds one by value at +4, after its
 * vptr. The BasicSoundPlayer constructor (0x0017f458) clears both event words and sets
 * all five flags at +0x0c..+0x10. SequenceSoundPlayer::Initialize (0x001d8638) writes
 * only the first three. The derived constructor (0x0014d690) places its second base
 * at +0x44 (4 + 8 + 5 flags + padding + the 0x2c parameter
 * set + 4). The initializer CTR_OS_LightEventInitialize (config/names.json) stores a state word
 * and initializes a lock at +4. TryWait and Wait: the pinned snd_BasicSoundPlayer.h and snd_Task.h
 * use them (TryWaitInstanceFree, WaitInstanceFree, Task::Wait/TryWait). */
class LightEvent {
public:
    bool TryWait();
    void Wait();
private:
    u32 m_Storage[2];
};
class BlockingQueue;
class InterCoreBlockingQueue;
class Thread;
/* [INFERENCE] Tick wraps the public signed 64-bit svcGetSystemTick quantity:
 * https://www.3dbrew.org/wiki/SVC#GetSystemTick . Only declaration-level use
 * is provided; no unseen SDK arithmetic/conversion implementation is invented. */
class Tick {
    s64 m_Value;
public:
    Tick();
    explicit Tick(s64);
    static Tick GetSystemCurrent();
    s64 ToMicroSeconds() const;
    Tick& operator+=(const Tick&);
    Tick& operator-=(const Tick&);
};
Tick operator+(const Tick&, const Tick&);
Tick operator-(const Tick&, const Tick&);
namespace ARM { void DataMemoryBarrier(); }
} }
