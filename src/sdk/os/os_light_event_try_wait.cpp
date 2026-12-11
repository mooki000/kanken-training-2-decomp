#include "game/command_group.h"
#include "game/exclusive_access.h"
#include "game/stream_manager.h"

/* [INFERENCE] Compare-and-swap as an updater: records the value seen, and
 * replaces it only when it equals the comparand.
 * OUTPUT-SHAPING: `result = x` before the test and the test written as
 * `if (x == comparand) { ...; return true; } return false;` (the early-return
 * form gives 5-6 rows). */
struct CompareAndSwapUpdater {
    int comparand;
    int value;
    int result;
    CompareAndSwapUpdater(int c, int v) : comparand(c), value(v) {}
    bool operator()(int &x)
    {
        result = x;
        if (x == comparand) {
            x = value;
            return true;
        }
        return false;
    }
};

/* Returns the value seen; the swap happened when that equals the comparand. */
static inline int compare_and_swap(unsigned *address, int comparand, int value)
{
    ExclusiveWord word(address);
    CompareAndSwapUpdater updater(comparand, value);
    atomic_update(word, updater);
    return updater.result;
}

/* [INFERENCE] LightEvent try-wait: state 1 is a set manual-reset event and
 * stays set; state 0 is a set auto-reset event and is consumed to -1; anything
 * else is not signalled. Never blocks.
 * OUTPUT-SHAPING: `if (compare_and_swap(...) != 0) return 0; return 1;`
 * (`return compare_and_swap(...) == 0;` gives 6 rows). */
extern "C" int func_0019ec14(struct SignalState *state)
{
    if ((int)state->state == 1)
        return 1;
    if (compare_and_swap(&state->state, 0, -1) != 0)
        return 0;
    return 1;
}
