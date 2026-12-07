#include "game/drawing_screen.h"

void IdiomDictionaryScene::onSubUpdate()
{
    switch (mode) {
    case 0: func_001bc2a0(this); break;
    case 1: func_001bbfc4(this); break;
    case 2: func_001bbdd4(this); break;
    }
}
