#include "game/messages.h"

/* [INFERENCE] Candidate-only definition of an erased one-store setter; armlink
 * inlined its call, so the historical identity is unrecoverable. No original
 * address binding. */
void set_message_layout_ready(struct MessageLayout *layout, unsigned char ready)
{
    layout->ready = ready;
}
