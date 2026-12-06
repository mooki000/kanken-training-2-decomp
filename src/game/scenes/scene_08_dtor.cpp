#include "game/functions.h"
#include "game/scene_lifecycle.h"

MyKankenScene::~MyKankenScene()
{
    if (!func_00177124(7)) {
        func_00177084();
        func_00181b58(3);
        func_00176e24(this);
        func_00176df4();
        func_00176dc8(index);
    }
}
