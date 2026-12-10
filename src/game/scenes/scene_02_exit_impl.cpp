#include "game/functions.h"
#include "game/scene_lifecycle.h"

void UserSelectScene::onExit()
{
    if (func_00177124(7))
        return;
    func_00177084();
    func_001c31c0(slots3->handles);
    func_001c3618(slots5->handles);
    if (geometry)
        func_001c3c50(geometry);
    func_001dc0a4(review_index);
    if (func_0016d000(-1)) {
        index = 13;
        func_00181b58(9);
    } else {
        func_00181b58(8);
        index = 3;
        func_0016f55c(3, 0, 1, 0.0f, 0.0f, 0, 0);
    }
    func_00176e24(this);
    func_00176df4();
    func_00176dc8(index);
}
