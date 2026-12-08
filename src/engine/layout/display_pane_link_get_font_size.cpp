#include <string.h>

#include "game/screen.h"

/* [INFERENCE] Reports the linked text box's font size (TextBox::GetFontSize).
 * The two values are staged through a float pair with memcpy, as in
 * display_data_get_size.c, which keeps the word-wise copy of the original. */
extern "C" void func_0015e60c(DisplayPaneLink *link, float *width, float *height)
{
    const nw::lyt::TextBox *pane = link->pane;
    float size[2];
    memcpy(size, &pane->GetFontSize(), sizeof size);
    memcpy(width, &size[0], sizeof *width);
    memcpy(height, &size[1], sizeof *height);
}
