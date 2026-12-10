#include "game/screen.h"
#include "game/text_flow.h"

/* [INFERENCE] Lays out text for the widget's text box with one of the two
 * formatters (cell size from the box's font size) and stores it in the box. */
extern "C" int func_00170c20(ResourceEvent *widget, int mode, const unsigned short *text,
                             unsigned short *output, int reset)
{
    float width = 0.0f;
    float height = 0.0f;
    nw::lyt::TextBox *pane = widget->bound.bindings[0]->payload.link->pane;
    int result;
    int length = 0;
    /* The local object address changes register allocation versus a direct field load. */
    RichTagProcessor *formatter = &bss_0049daa4;
    if (mode != 0) {
        func_0015e5f0(&widget->bound, 0, &width, &height);
        result = func_0015ecf4(&bss_0049daa4, output, text, width, height, width * 1.5f,
                               formatter->line_limit);
    } else {
        func_0015e5f0(&widget->bound, 0, &width, &height);
        result = func_001af7ec(&bss_0049db14, output, text, width, height, width * 1.5f, 240.0f);
    }
    while (output[length] != 0)
        ++length;
    if (reset != 0) {
        pane->FreeStringBuffer();
        pane->AllocStringBuffer(static_cast<u16>(length), 0);
    }
    pane->SetString((const wchar_t *)output, 0);
    return result;
}
