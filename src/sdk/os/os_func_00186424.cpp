#include "game/exclusive_access.h"
#include "game/service_lock.h"
#include "game/stream_manager.h"

/* Takes the word only while it reads 1 (free, no waiters).
 * OUTPUT-SHAPING: the comparand is the literal 1 and the new value is a
 * member; with the new value written as a literal here the constant is not
 * hoisted out of the loop (10 rows). */
struct TakeUpdater {
    int value;
    TakeUpdater(int v) : value(v) {}
    bool operator()(int &x)
    {
        if (x != 1)
            return false;
        x = value;
        return true;
    }
};

static inline bool atomic_take(unsigned *address, int value)
{
    ExclusiveWord word(address);
    TakeUpdater updater(value);
    return atomic_update(word, updater);
}

/* [INFERENCE] Try-enter: a free word (1) becomes -1 and the call reports 1;
 * any other value is left alone and reports 0. */
extern "C" int func_00186424(struct StreamCriticalSection *lock)
{
    return atomic_take(&lock->state, -1);
}
