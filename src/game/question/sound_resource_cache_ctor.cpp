/* Project-written. Constructor of the handwriting carousel component
 * (SoundResourceCache, 0x001b4f58), called once by its singleton getter
 * func_001b48c8, which keeps it as a C function returning the object: one
 * mask word, ten eight-byte slots allocated where the array has none, and
 * seven touch samples that are always replaced.
 *
 * Qualifications (output-shaping):
 * - the whole construction is one inline helper and the exported function
 *   only returns the object, the shape of a constructor inlined into its
 *   caller; written flat in the exported function, the zero constant and the
 *   slot address exchange registers (7 differing rows);
 * - the word count is the quotient (bits_per_word + 31) / 32 computed from the
 *   stored width, and only mask word 0 is cleared, as in the accepted panel
 *   constructors (src/game/common/touch_panel_constructors.cpp).
 * [INFERENCE] The samples get TouchSample's construction: the four-float
 * rectangle constructor only (armlink inlined that 8-byte helper; its
 * definition is src/models/touch_panels/input_rectangle_ctor.cpp), with no
 * state store and no rectangle setter call. */
#include "game/sound_cache_registration.h"

static inline void construct(SoundResourceCache *cache)
{
    cache->controller.bits_per_word = 32;
    cache->controller.word_count = (cache->controller.bits_per_word + 31) / 32;
    cache->controller.masks[0] = 0;
    for (int i = 0; i < 10; ++i) {
        if (!cache->slots[i])
            cache->slots[i] = new (data_002232d5) SoundCacheSlot;
    }
    for (int i = 0; i < 7; ++i)
        cache->inputs[i] = new (data_002232d5) TouchSample;
}

extern "C" SoundResourceCache *func_001b4f58(SoundResourceCache *cache)
{
    construct(cache);
    return cache;
}
