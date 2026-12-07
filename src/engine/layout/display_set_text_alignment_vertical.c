#include "game/screen.h"

void func_00180388(struct DisplayObject *object, unsigned char alignment)
{
    struct BoundDisplayObject *widget = (struct BoundDisplayObject *)object;
    struct DisplayPane *text = widget->bindings[0]->pane;
    unsigned char flags = text->text_alignment;
    unsigned char origin = (flags & 15) % 3u;
    unsigned char selection = alignment * 3 + origin;
    text->text_alignment = (flags & 0xf0) | selection;
}
