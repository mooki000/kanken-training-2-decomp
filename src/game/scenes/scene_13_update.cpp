#include "game/category_progress.h"

void RecordScene::onUpdate()
{
    onSubUpdate();
    func_001c1590(frame);
    if (show_category) {
        unsigned value, minutes, seconds;
        func_001dbf40(&value, &minutes, &seconds, 0);
        func_0017a034(numbers, 1, value);
        func_0017a034(numbers, 2, minutes);
        func_0017a034(numbers, 3, seconds);
    }
    onFinish();
}
