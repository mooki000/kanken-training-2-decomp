#include "game/playback_screen.h"
#include "game/screen_operations.h"

void TitleScreenScene::onUpdate()
{
    switch (mode) {
    case 0: {
        const L043PlaybackEntry *entry = &data_0023f068[count];
        func_0017a6f4(buttons, entry->selection);
        func_00168118(first_options, entry->first);
        func_001795cc(navigation, entry->alternate, -1);
        func_00167f7c(second_options, entry->second);
        elapsed = entry->seconds * 1000.0f;
        func_0017abf8(0, 0x01000000);
        func_00181b68(7, 0, 1);
        mode = 1;
        break;
    }
    case 1:
        if (!func_00177124(7)) {
            unsigned held = bss_004972d8.buttons;
            if (held & 0x204000) {
                index = 2;
                func_001e9818(controls, 0, 0, 1);
                selected = func_0015e31c(-1u, 0x01000016);
                mode = 2;
            }
        }
        break;
    case 2:
        if (!func_0015e2b4(selected)) {
            selected = -1;
            func_00181b68(7, 1, 1);
            mode = 3;
        }
        break;
    case 3:
        if (!func_00177124(7)) {
            ++count;
            if (count >= 1) {
                func_00177b10(this, data_002188e0);
                return;
            }
            mode = 0;
        }
        break;
    }
    func_001b6d44(first_options);
    func_001b7f50(second_options);
    if (display && !func_0016ec14(&animation.mode)) {
        unsigned char alpha = (unsigned char)func_0016e874(&animation);
        func_00175ab8(&display->base, 0, 79, 79, 79, alpha);
        func_0016e924(&animation, -1.0f);
    }
    onFinish();
}
