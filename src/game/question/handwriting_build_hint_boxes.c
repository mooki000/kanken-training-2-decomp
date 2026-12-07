#include "game/character_panel.h"
#include "game/screen.h"
#include "game/wave2_pure_c_decls.h"

void func_00168f40(struct CharacterPanel *panel, const unsigned short *text)
{
    unsigned short buf[12];
    unsigned short *dst;
    int slot;
    const unsigned short *p;

    func_0016e47c(&panel->controller, 0x13, text, 1);
    slot = 0x14;
    if (text != 0) {
        dst = buf;
        p = text;
        /* ORIGINAL BUG: buf[12] is written without bounds checking if a line exceeds 11 characters. */
        for (;;) {
            if (func_0015e088(*p)) {
                *dst++ = 0x25a1;
            } else if (*p != 0x0a && *p != 0) {
                *dst++ = 0x4e;
            } else {
                if (slot > 0x1a)
                    return;
                *dst = 0;
                func_0016e47c(&panel->controller, slot, buf, 1);
                dst = buf;
                slot++;
                if (*p == 0)
                    break;
            }
            p++;
        }
    }
    while (slot <= 0x1a) {
        func_0016e47c(&panel->controller, slot, (const unsigned short *)L"\x3000", 1);
        slot++;
    }
}
