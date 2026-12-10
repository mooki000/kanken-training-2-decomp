#include "game/input.h"
#include "game/list_controller.h"

bool func_00178fd4(const struct W6ListController *owner, int index)
{
    const struct W6ListGroup *group = owner->lists[index];
    int result = 0;
    if (group) {
        if (func_0016ec14(&group->motion.mode))
            return result;
        return 1;
    }
    return result;
}
