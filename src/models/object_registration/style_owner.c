#include "game/functions.h"

/* [INFERENCE] Source-only typed no-op registration. The original call identity
 * was erased; no callback is stored or invoked and no helper earns credit. */
void register_style_owner_cleanup(struct W8DisplaySet *object,
    struct W8DisplaySet *(*destroy)(struct W8DisplaySet *),
    void (*image_base)(void))
{
}
