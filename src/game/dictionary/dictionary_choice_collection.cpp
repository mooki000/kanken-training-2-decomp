#include "game/w11_control.h"

/* [INFERENCE] Static initialization zeros the tail, which the handle
 * constructor leaves alone. Both scene entries pass this object to
 * func_001b03fc to set layout and clear active; func_001b0600 resets
 * selection. The registered destructor remains external at 0x001b064c. */

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static retains the actual C++ lifetime semantics
 * (same shape as func_001b6400 in src/checkpoint11/pair_collection.cpp). */
extern "C" DictionaryChoiceCollection *func_001aff94()
{
    static DictionaryChoiceCollection bss_00290cb8;
    return &bss_00290cb8;
}
