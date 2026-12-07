#include "game/training_screen.h"

void KanjiDictionaryScene::onSubUpdate()
{
    switch (layer) {
    case 0: func_001b8908(this); break;
    case 1: func_001b8424(this); break;
    case 2: func_001b8238(this); break;
    }
}
