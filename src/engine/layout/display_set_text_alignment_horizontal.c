#include "game/screen.h"

static unsigned char keep_high(unsigned char flags) { return flags & 0xf0; }

void func_001803d0(struct DisplayObject *object, unsigned char alignment)
{
    struct DisplayPane *text = ((struct BoundDisplayObject *)object)->bindings[0]->pane;
    unsigned char flags = text->text_alignment;
    unsigned char lo = flags & 0x0f;
    text->text_alignment = keep_high(flags) | ((lo / 3) * 3 + alignment);
}
