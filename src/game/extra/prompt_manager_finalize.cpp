/* PromptManager teardown, matched as func_001c1970. It returns its receiver, which is the
 * ARM EABI shape of a destructor body, but nothing here names a C++ class: PromptManager is
 * the shared C struct in game/prompt.h, and every helper is a file-local function over it.
 * The helpers keep the (owner, index) shape the sibling prompt functions use, so each call
 * site re-reads owner->handles[i] exactly where the original does. [INFERENCE] helper names.
 */
#include "game/resource_runtime.h"
#include "game/prompt.h"

static void clear_slot(PromptObjects *slot)
{
    if (slot) {
        slot->objects[0] = 0;
        slot->objects[1] = 0;
    }
}

static void release_pair(PromptObjects *slot)
{
    for (int j = 0; j < 2; ++j) {
        if (slot->objects[j])
            func_00183208(slot->objects[j]);
    }
}

static void release_at(PromptManager *owner, int i)
{
    if (owner->handles[i])
        release_pair(owner->handles[i]);
    clear_slot(owner->handles[i]);
}

static void free_handle(PromptObjects *slot)
{
    func_001852f4(slot);
}

static void clear_handle(PromptManager *owner, int i)
{
    owner->handles[i] = 0;
}

static void destroy_at(PromptManager *owner, int i)
{
    PromptObjects *owned = owner->handles[i];
    if (owned) {
        release_at(owner, i);
        /* Output-shaping: this null test is redundant after the guard above, and the original
         * binary contains both tests. ARMCC keeps an explicit repeated test but folds the test of
         * a delete-expression or of a null-checking inline helper (both give 104 bytes), so the
         * original source holds the null-checked free spelled out, as here. */
        if (owned)
            free_handle(owned);
        clear_handle(owner, i);
    }
}

extern "C" PromptManager *func_001c1970(PromptManager *owner)
{
    for (int i = 0; i < 1; ++i)
        destroy_at(owner, i);
    return owner;
}
