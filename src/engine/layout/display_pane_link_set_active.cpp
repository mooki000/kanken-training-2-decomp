#include "game/screen.h"

extern "C" void func_0015e954(DisplayPaneLink *link, int active)
{
    /* ORIGINAL BUG (under int signature): non-boolean active values outside {0, 1}
     * are ORed directly into m_Flag without masking to bit 0. */
    link->pane->SetVisibleRaw(active);
}
