#include "game/controller_transitions.h"
#include "game/playback_screen.h"
#include "game/notification.h"
#include "game/screen_operations.h"
#include "game/functions.h"

struct L042IntroStep {
    short buttons;
    short first_option;
    short selection;
    short second_option;
    float seconds;
};
extern "C" L042IntroStep data_0023f02c[];

static __forceinline void schedule_transition(CallbackTarget *scene)
{
    func_00177b10(scene, data_002184c8);
}

static __forceinline unsigned pressed_keys(void)
{
    return bss_004972d8.buttons;
}

void TitleSplashScene::onUpdate()
{
    int next_phase;
    switch (phase) {
    case 1:
        func_0015d6bc(question);
        func_00169b58();
        func_0015e260();
        next_phase = 2;
        goto set_phase;
    case 2:
        if (!func_00169974())
            goto update;
        {
            int result = func_001682b4();
            if (result == 1)
                goto enter_phase6;
            if (result == 2 || result == 3)
                goto enter_phase3;
            if (++question >= 5)
                goto enter_phase0;
            next_phase = 1;
            goto set_phase;
        }
enter_phase3:
        next_phase = 3;
        goto set_phase;
enter_phase0:
        next_phase = 0;
        goto set_phase;
    case 3:
        func_0017a6f4(buttons, data_0023f02c[4].buttons);
        func_00168118(first_options, data_0023f02c[4].first_option);
        func_001795cc(navigation, data_0023f02c[4].selection, -1);
        func_00167f7c(second_options, data_0023f02c[4].second_option);
        func_00181b68(7, 0, 1);
        next_phase = 4;
        goto set_phase;
    case 4:
        if (func_00177124(7))
            goto update;
        func_0015d770();
        func_00169b58();
        next_phase = 5;
        goto set_phase;
    case 5:
        if (!func_00169974())
            goto update;
        {
            int result = func_001682b4();
            if (result == 1 || result == 2)
                goto enter_phase8;
            if (result == 3)
                goto enter_phase3;
            goto enter_phase6;
        }
enter_phase8:
        next_phase = 8;
        goto set_phase;
    case 6:
        func_0015d6e0(question);
        func_00169b58();
        next_phase = 7;
        goto set_phase;
    case 7:
        if (!func_00169974())
            goto update;
        {
            int result = func_001682b4();
            if (result == 1 || result == 2)
                goto enter_phase8;
            if (result == 3)
                goto enter_phase3;
            if (++question >= 5)
                goto close_question;
        }
enter_phase6:
        next_phase = 6;
        goto set_phase;
close_question:
        func_00181b68(7, 1, 1);
        next_phase = 0;
        goto set_phase;
    case 8:
        func_00181b68(7, 1, 1);
        next_phase = 9;
        goto set_phase;
    case 0:
        if (func_00177124(7))
            goto update;
        {
            L042IntroStep *step = data_0023f02c + page;
            if (page >= 3)
                sound = func_0015e31c(~0u, 0x1000014);
            func_0017a6f4(buttons, step->buttons);
            func_00168118(first_options, step->first_option);
            func_001795cc(navigation, step->selection, -1);
            func_00167f7c(second_options, step->second_option);
            remaining = step->seconds * 1000.0f;
        }
        func_00181b68(7, 0, 1);
        next_phase = 11;
set_phase:
        phase = next_phase;
        goto update;
    case 11:
        if (func_00177124(7))
            goto update;
        remaining -= func_00191134();
        if (remaining <= 0.0f || (pressed_keys() & 0x204000u)) {
            func_00181b68(7, 1, 1);
            next_phase = 12;
            goto set_phase;
        }
        goto update;
    case 12:
        if (!func_00177124(7))
            goto advance_page;
        goto update;
    default:
        goto update;
    }
update:
    func_001b6d44(first_options);
    func_001b7f50(second_options);
    onFinish();
    return;
advance_page:
    if (++page >= 4) {
        index = 1;
        schedule_transition(this);
        return;
    }
    goto enter_phase0;
}
