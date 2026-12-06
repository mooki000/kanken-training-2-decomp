#include "game/resource_runtime.h"

ScreenResourceManager::ScreenResourceManager(int first_n, int second_n, int third_n)
{
    first = 0;
    second = 0;
    third = 0;
    state18 = -1;
    state1c = -1;
    first_count = first_n;
    second_count = second_n;
    third_count = third_n;
    state2c = 0;
    flag30 = 0;
    secondary = func_001dce40();
    primary = func_001dca5c();
    records = func_001e3380();
    items = func_001b3344();
    numbers = func_001ea020();
    controls = func_001e8a38();
    display = func_001eade0();
    buttons = func_0015eae0();
    selector = func_001af370();
    handle_panel = func_001acf28();
    navigation = func_001671d4();
    scalar = func_001b695c();
    optional_panel = func_001b44fc();
    animation = func_00167284();
    progress = func_001aea80();
    subpanel = func_001acc88();
    message = func_001ad2e0();
    characters = func_001b50bc();
    handwriting = func_001b48c8();
    indicators = func_001b7360();
    statistics = func_001ada1c();
    transition = func_001b6400();
}
