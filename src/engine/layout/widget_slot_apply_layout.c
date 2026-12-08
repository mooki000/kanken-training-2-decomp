#include "game/widget_slots.h"

void func_001667e8(struct WidgetSlot **slots, int active, int count)
{
    int i;
    float x = -111.0f;
    if (active) {
        switch (count) {
        case 12:
            func_0016c07c(slots, 0, 1);
            func_0016c07c(slots, 4, 1);
            break;
        case 1:
            func_0016c07c(slots, 1, 1);
            break;
        case 2:
            func_0016c07c(slots, 1, 1);
            func_0016c07c(slots, 2, 1);
            break;
        case 3:
            func_0016c07c(slots, 1, 1);
            func_0016c07c(slots, 2, 1);
            func_0016c07c(slots, 3, 1);
            break;
        }
    } else {
        func_0016c07c(slots, 0, 0);
        func_0016c07c(slots, 1, 0);
        func_0016c07c(slots, 2, 0);
        func_0016c07c(slots, 3, 0);
        func_0016c07c(slots, 4, 0);
    }
    for (i = 0; i < count; ++i)
        func_0016c07c(slots, i + 5, active);
    if (active) {
        switch (count) {
        case 12:
            for (i = 0; i < count; ++i)
                func_0016c020(slots, i + 5, x, 106.0f - (float)i * 15.0f);
            break;
        case 1:
            func_0016c020(slots, 1, 0.0f, 23.0f);
            func_0016c020(slots, 5, -63.0f, 9.0f);
            break;
        case 2:
            func_0016c020(slots, 1, 0.0f, 59.0f);
            func_0016c020(slots, 2, 0.0f, -13.0f);
            func_0016c020(slots, 5, -63.0f, 45.0f);
            func_0016c020(slots, 6, -63.0f, -27.0f);
            break;
        case 3:
            func_0016c020(slots, 1, 0.0f, 85.0f);
            func_0016c020(slots, 2, 0.0f, 23.0f);
            func_0016c020(slots, 3, 0.0f, -39.0f);
            func_0016c020(slots, 5, -63.0f, 71.0f);
            func_0016c020(slots, 6, -63.0f, 9.0f);
            func_0016c020(slots, 7, -63.0f, -53.0f);
            break;
        }
    }
}
