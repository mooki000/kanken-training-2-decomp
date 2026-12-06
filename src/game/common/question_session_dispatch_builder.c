#include "game/item_entries.h"
#include "game/selection.h"

void func_00172ea0(struct ItemPageSet *set)
{
    if (set->content) {
        signed char kind = (signed char)set->kind;
        if (kind) {
            switch (kind) {
            case 2:
                if (func_00174444())
                    func_001e6df8(set);
                else
                    func_001e612c(set);
                break;
            case 4:
                if (func_00174444())
                    func_001e6f40(set);
                else
                    func_001e6624(set);
                break;
            case 3:
                func_001e6a14(set);
                break;
            }
        }
    }
}
