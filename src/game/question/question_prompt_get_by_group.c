#include "game/messages.h"

/* [INFERENCE] The first argument is the caller scene's prompt table, which this
 * table-backed implementation does not use; both indices are caller-evidenced. */
const unsigned short *func_001ebe04(const struct L041PromptTable *prompts,
                                  unsigned group, unsigned index)
{
    const struct TextChoices *entry = bss_00290ec4[group];
    return entry->entries[index];
}
