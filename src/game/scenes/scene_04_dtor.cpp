#include "game/notification.h"
#include "game/scene_lifecycle.h"

MainMenuScene::~MainMenuScene()
{
    if (func_00177124(7) == 0) {
        func_00177084();
        func_001c1abc(small);
        func_001c29ac(display_view);
        func_001c2d74(wide);
        func_00181b58(1);
        if ((index == 7 || index == 9) &&
            func_0016f9c0(0x2000) != 0) {
            func_001dc240(0x2000);
            func_00170f20(17);
            func_00174454(17, 0)->count = index;
            index = 17;
        }
        func_00176e24(this);
        func_00176df4();
        func_00176dc8(index);
    }
}
