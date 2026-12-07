#include "game/screen.h"

/* Preserve the interface used by src/wave4/func_00182718.c. */
void func_0018271c(void *object, unsigned char alpha)
{
    struct BoundDisplayObject *display = object;
    display->bindings[0]->pane->alpha = alpha;
}
