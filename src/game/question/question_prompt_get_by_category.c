#include "game/messages.h"

/* [INFERENCE] The unused first input is the caller scene's prompt table. */
/* The returned pointer is passed as UTF-16 text to func_0017a43c by both callers. */
const unsigned short *func_00177bcc(const struct L041PromptTable *prompts, int category, int kind)
{
    const struct TextChoices *values = bss_00290ec4[category];
    int index = func_001dd3a4(category, kind);
    /* ORIGINAL BUG: a missing kind produces index -1, selecting the prefix word. */
    return values->entries[index];
}
