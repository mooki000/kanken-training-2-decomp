#include "game/functions.h"
#include "game/scene_lifecycle.h"

static __forceinline void exit_kanji_dictionary(KanjiDictionaryScene *scene)
{
    if (!func_00177124(7)) {
        func_00177084();
        scene->index = 4;
        func_0016d394(scene->rows);
        if (scene->controller) {
            func_0016d4f8(scene->controller);
            func_0016d310(scene->controller);
        }
        func_0017731c(scene->secondary);
        func_00176e24(scene);
        func_00176df4();
        func_00176dc8(scene->index);
    }
}

KanjiDictionaryScene::~KanjiDictionaryScene()
{
    exit_kanji_dictionary(this);
}
