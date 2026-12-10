#include "game/functions.h"
#include "game/scene_lifecycle.h"

void UserSetupScene::onExit()
{
    if (func_00177124(7))
        return;
    func_00177084();
    func_001c3854(slots19->handles);
    func_001c42e8(slots18->handles);
    if (first_asset)
        func_00183208(first_asset);
    if (second_asset)
        func_00183208(second_asset);
    func_0016f024(&motion);
    if (option) {
        func_0016d4f8(controller);
        func_0016d310(controller);
    }
    if (option) {
        func_0016f55c(3, 1, 1, 0.0f, 0.0f, 0, 0);
        index = 10;
    } else {
        index = 4;
    }
    func_00176e24(this);
    func_00176df4();
    func_00176dc8(index);
}
