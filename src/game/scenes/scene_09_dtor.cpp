#include "game/functions.h"
#include "game/scene_lifecycle.h"

TrainingScene::~TrainingScene()
{
    if (!func_00177124(7)) {
        func_00177084();
        func_00181b58(4);
        func_00176e24(this);
        func_00176df4();
        func_00176dc8(index);
    }
}
