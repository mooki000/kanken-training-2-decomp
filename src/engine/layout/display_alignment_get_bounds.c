#include "game/screen.h"
extern void func_0015e60c(struct DisplayPaneLink *alignment, float *width, float *height);

void func_0015e5f0(struct BoundDisplayObject *widget, unsigned index,
                   float *width, float *height)
{
    func_0015e60c(widget->bindings[index]->payload.link, width, height);
}
