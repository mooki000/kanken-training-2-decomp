#include "game/screen.h"

void func_0015e5f0(struct BoundDisplayObject *widget, unsigned index,
                   float *width, float *height)
{
    func_0015e60c(widget->bindings[index]->payload.link, width, height);
}
