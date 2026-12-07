#include <string.h>
#include "game/property_descriptor.h"
#include "game/screen.h"
#include "game/selection_components.h"
#include "game/wave2_pure_c_decls.h"

struct TransformTarget {
    unsigned char reserved00[8];
    unsigned value;
    unsigned char reserved0c[0xf0];
    unsigned short text[24];
    unsigned short output[0x62];
    struct DisplayObject *badge;
    struct ResourceEvent *label;
};

void func_001c3ac0(struct TransformTarget *const *screen, int index,
                   unsigned value, const unsigned short *text)
{
    struct TransformTarget *target = screen[index];

    if (target == 0) {
        return;
    }

    {
        struct ResourceEvent *label = target->label;
        if (label != 0) {
            int i;

            if (text == 0) {
                value = (unsigned)-2;
                text = (const unsigned short *)L"\x2015\x2015\x2015\x2015\x2015\x2015\x2015\x2015\x2015\x2015-";
            }
            memset(target->text, 0, sizeof(target->text));
            target->value = value;
            for (i = 0; i < 10; ++i) {
                if (text[i] == 0) {
                    break;
                }
                target->text[i] = text[i];
            }
            func_00170c20(label, 0, target->text, target->output, 1);
        }
    }

    if (target->badge != 0) {
        /* ORIGINAL BUG: data_0023f014[0] is dereferenced without a null check. */
        struct NameTable *table = data_0023f014[0];
        if (table->count > 0) {
            func_0017a968(target->badge, table, (int)(value + 2), 0);
        }
    }

    func_0016bde0(screen, index, 0, 0.0f, 0.0f);
}
