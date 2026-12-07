#include "game/screen.h"

extern "C" void func_0015e954(DisplayPaneLink *link, int active)
{
    /* ORIGINAL BUG: under the preserved int active signature, non-boolean values
     * outside {0, 1} are ORed directly into m_Flag without masking to bit 0. */
    link->pane->SetVisibleRaw(active);
}
