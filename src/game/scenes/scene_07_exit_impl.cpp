#include "game/functions.h"
#include "game/scene_lifecycle.h"

void ExamScene::onExit()
{
    if (func_00177124(7) == 0) {
        func_00177084();
        func_00181b58(2);
        func_001c0f5c(selection_slots);
        func_001c1cfc(footer_slots);
        func_00176e24(this);
        func_00176df4();
        func_00176dc8(index);
    }
}
