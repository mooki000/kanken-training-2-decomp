#include "game/scene_classes.h"

void QuestionChoiceScene::onSubUpdate()
{
    switch (current) {
    case 0:
        func_00161240(this);
        break;
    case 1:
        func_001608b4(this);
        break;
    case 2:
        func_00160694(this);
        break;
    }
}
