#ifndef GAME_EXCLUSIVE_ACCESS_H
#define GAME_EXCLUSIVE_ACCESS_H

/* Exclusive-access and address-arbitration helpers shared by the lock and event
 * words of include/game/stream_manager.h (StreamCriticalSection, SignalState)
 * and the recursive-mutex try-lock word of include/game/synchronization.h.
 * The helper and class names below are the project's and descriptive only: no
 * CTR-SDK identity is claimed for them, and none is emitted out of line (each
 * user's bytes are its own function's). ARMCC __ldrex, __strex and __clrex are
 * approved compiler intrinsics (docs/rulings/2026-10-17-armcc-extensions.md). */

#include "ctr/svc.h"

#ifdef __cplusplus
extern "C" {
#endif
/* [INFERENCE] The process address arbiter, created by func_0010be58
 * (src/models/func_0010be58/func_0010be58.c). */
extern CtrHandle data_00243128;
/* The 24-byte svc 0x22 assembly wrapper at 0x00185108 (classified, not C),
 * declared under its address name like the other CTR-SDK internals here:
 * r0 arbiter, r1 address, r2 type, r3 value, the 64-bit timeout on the stack.
 * [INFERENCE] Parameter names; type 0 signals `value` waiters (-1: all),
 * type 1 waits while the word is below `value`
 * (https://www.3dbrew.org/wiki/SVC, ArbitrateAddress). include/ctr/svc.h keeps
 * no __svc declaration for 0x22 (ARMCC rejects its raw ABI). */
extern CtrResult func_00185108(CtrHandle arbiter, unsigned *address, int type, int value,
                               long long timeout);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/* [INFERENCE] One exclusive-access word. The lock and event counters are
 * signed while their words are `unsigned`, so the wrapper converts the value at
 * the intrinsic boundary (value conversions, no pointer casts). */
class ExclusiveWord {
    unsigned *value;
public:
    ExclusiveWord(unsigned *address) : value(address) {}
    int load() { return (int)__ldrex(value); }
    bool store(int replacement) { return __strex((unsigned)replacement, value) == 0; }
};

/* The same two operations as free functions, for the users compiled under the
 * `sdk` profile (-O2), where an ExclusiveWord object stays in memory (22 rows);
 * defined on the intrinsics, not on ExclusiveWord, for the same reason. */
static inline int load_exclusive(unsigned *word)
{
    return (int)__ldrex(word);
}

static inline bool store_exclusive(unsigned *word, int value)
{
    return __strex((unsigned)value, word) == 0;
}

/* [INFERENCE] Conditional atomic update: reload, let the updater change the
 * value, store, and repeat until the exclusive store succeeds; an updater may
 * refuse, which abandons the transaction with __clrex.
 * OUTPUT-SHAPING (middleware users): the word wrapper is taken by value and the
 * updater by reference; a member template, a pointer parameter or a direct
 * __ldrex/__strex loop puts the store status in r2/r3 instead of ip. */
template <class Updater>
static inline bool atomic_update(ExclusiveWord word, Updater &updater)
{
    int x;
    while (true) {
        x = word.load();
        if (!updater(x)) {
            __clrex();
            return false;
        }
        if (word.store(x))
            return true;
    }
}

/* Unconditional store as an updater. */
struct AssignUpdater {
    int value;
    AssignUpdater(int v) : value(v) {}
    bool operator()(int &x)
    {
        x = value;
        return true;
    }
};

static inline void atomic_assign(unsigned *address, int value)
{
    ExclusiveWord word(address);
    AssignUpdater updater(value);
    atomic_update(word, updater);
}

/* OUTPUT-SHAPING: the arbiter handle is read through this getter; naming
 * data_00243128 in the call moves the argument set-up (5 rows in
 * func_00182280). */
static inline CtrHandle const &arbiter()
{
    return data_00243128;
}

/* Two call shapes, each the only one found that reproduces its users' timeout
 * set-up (the two profiles schedule the 64-bit zero differently):
 *  - `sdk` users (func_00182280, func_001863b0): one inline level, the timeout
 *    a plain long long; the two-level form below mismatches there;
 *  - `middleware` user (func_00145da8): the timeout a by-value object and two
 *    inline levels (handle read in the outer one); a long long, a reference,
 *    one level or the handle read in the inner level give 2-15 rows. */
static inline CtrResult arbitrate(unsigned *word, int type, int value, long long timeout)
{
    return func_00185108(arbiter(), word, type, value, timeout);
}

/* [INFERENCE] A 64-bit nanosecond timeout passed by value. */
class ArbitrationTimeout {
    long long nanoseconds;
public:
    ArbitrationTimeout(long long ns) : nanoseconds(ns) {}
    long long get() const { return nanoseconds; }
};

static inline CtrResult arbitrate_on(CtrHandle handle, unsigned *word, int type, int value,
                                     ArbitrationTimeout timeout)
{
    return func_00185108(handle, word, type, value, timeout.get());
}

static inline CtrResult arbitrate(unsigned *word, int type, int value, ArbitrationTimeout timeout)
{
    return arbitrate_on(arbiter(), word, type, value, timeout);
}

#endif /* __cplusplus */

#endif
