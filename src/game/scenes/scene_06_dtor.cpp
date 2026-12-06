#include "game/functions.h"
#include "game/prompt.h"
#include "game/scene_lifecycle.h"

CreditsScene::~CreditsScene()
{
    if (!func_00177124(7)) {
        func_00177084();
        func_001c1600(func_0016e270());
        func_00176e24(this);
        func_00176df4();
        func_00176dc8(index);
    }
}
