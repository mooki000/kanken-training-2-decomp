#include <stdbool.h>
#include "game/category_progress.h"
#include "game/mode_dispatch.h"
#include "game/notification.h"
#include "game/playback_screen.h"
#include "game/screen_transition.h"
#include "game/training_screen.h"

static void initialize_overlay(struct RecordScene *screen, int layer, int state);

void func_001ec890(struct RecordScene *screen)
{
    switch (screen->states[screen->active_layer]) {
    case 5: {
        int i;
        for (i = 0; i < 3; ++i) {
            if (func_00174160(screen->base.controls, 0, i) == 1) {
                func_00174210(screen->base.selector, 111 + i);
                break;
            }
        }
        switch (func_0017710c(screen->base.controls, 0)) {
        case 0:
            screen->previous_states[screen->active_layer] = screen->states[screen->active_layer];
            func_00166ae8(screen, 6, -1);
            initialize_overlay(screen, 1, 9);
            return;
        case 1:
            screen->previous_category = -1;
            screen->previous_states[screen->active_layer] = screen->states[screen->active_layer];
            func_00166ae8(screen, 7, -1);
            initialize_overlay(screen, 1, 9);
            return;
        case 2:
            screen->previous_states[screen->active_layer] = screen->states[screen->active_layer];
            func_00166ae8(screen, 8, -1);
            initialize_overlay(screen, 1, 9);
            return;
        default:
            for (i = 0; i < 3; ++i) {
                if (func_00174160(screen->base.controls, 0, i) == 1)
                    break;
            }
            if (i != 3) {
                switch (i) {
                case 0: func_00174210(screen->base.selector, 111); break;
                case 1: func_00174210(screen->base.selector, 112); break;
                default:
                    if (i == 2)
                        func_00174210(screen->base.selector, 113);
                    break;
                }
            }
            break;
        }
        switch (func_0017710c(screen->base.controls, 1)) {
        case 0:
            func_00166700(screen, 4);
            break;
        case 1:
            func_00166ae8(screen, 1, -1);
            initialize_overlay(screen, 1, 9);
            break;
        }
        break;
    }
    case 6:
        switch (func_0017710c(screen->base.controls, 2)) {
        case 0:
            screen->previous_states[screen->active_layer] = screen->states[screen->active_layer];
            func_00166ae8(screen, 5, -1);
            initialize_overlay(screen, 1, 9);
            break;
        case 1:
            func_00166700(screen, 4);
            break;
        }
        break;
    case 7:
        if (func_001ed464(screen) != 0)
            break;
        if (screen->phase == 0) {
            screen->phase = 1;
            func_00178e98(screen->base.controls, 3);
            func_001ed2cc(screen);
        }
        switch (func_0017710c(screen->base.controls, 3)) {
        case 0:
            screen->previous_states[screen->active_layer] = screen->states[screen->active_layer];
            func_00166ae8(screen, 5, -1);
            initialize_overlay(screen, 1, 9);
            break;
        case 1: {
            int v = screen->category + 1;
            screen->category = v;
            screen->phase = 0;
            if (v > 11)
                screen->category = 11;
            break;
        }
        case 2: {
            int v = screen->category - 1;
            screen->category = v;
            screen->phase = 0;
            if (v < 0)
                screen->category = 0;
            break;
        }
        }
        break;
    case 8:
        if (screen->phase == 0) {
            screen->phase = 1;
            func_00178e98(screen->base.controls, 3);
            func_001ed05c(screen);
        }
        switch (func_0017710c(screen->base.controls, 3)) {
        case 0:
            screen->previous_states[screen->active_layer] = screen->states[screen->active_layer];
            func_00166ae8(screen, 5, -1);
            initialize_overlay(screen, 1, 9);
            break;
        case 1:
            screen->selected_category += 1;
            screen->phase = 0;
            if (screen->selected_category > 11)
                screen->selected_category = 11;
            break;
        case 2:
            screen->selected_category -= 1;
            screen->phase = 0;
            if (screen->selected_category <= 0)
                screen->selected_category = 0;
            break;
        }
        break;
    case 1:
        switch (screen->phase) {
        case 0:
            screen->phase = 1;
            screen->elapsed = 0.0f;
            break;
        case 1:
            screen->elapsed += func_00191134();
            if (screen->elapsed >= 1000.0f) {
                screen->phase = 2;
                if (screen->previous_values[1] == 0) {
                    func_001665a4(screen->base.progress, 0);
                } else if (screen->previous_modes[0] == screen->previous_modes[1] &&
                           screen->previous_levels[0] == screen->previous_levels[1] &&
                           screen->previous_values[0] == screen->previous_values[1]) {
                    func_001665a4(screen->base.progress, 1);
                }
            }
            break;
        case 2:
            if (func_00166408(screen->base.progress) == 0) {
                if (screen->previous_modes[0] == screen->previous_modes[1] &&
                    screen->previous_levels[0] == screen->previous_levels[1] &&
                    screen->previous_values[0] == screen->previous_values[1]) {
                    func_00166ae8(screen, 3, -1);
                } else {
                    screen->phase = 3;
                    screen->elapsed = 0.0f;
                }
            }
            break;
        case 3:
            screen->elapsed += func_00191134();
            if (screen->elapsed >= 1000.0f)
                func_00166ae8(screen, 2, -1);
            break;
        }
        break;
    case 2:
        switch (screen->phase) {
        case 0:
            screen->phase = 1;
            func_001665a4(screen->base.progress, 2);
            break;
        case 1:
            if (func_00166408(screen->base.progress) == 0) {
                screen->phase = 2;
                screen->elapsed = 0.0f;
            }
            break;
        case 2: {
            int rem;
            screen->previous_values[1] += 1;
            func_001af00c(screen->base.progress, screen->previous_levels[1],
                          screen->previous_values[1], screen->level_capacity);
            func_001af154(screen->base.progress, screen->previous_values[1],
                          screen->level_capacity);
            func_0017a034(screen->base.numbers, 7,
                          screen->level_capacity - screen->previous_values[1]);
            rem = screen->total_value - screen->previous_values[1];
            if (rem >= 1000)
                rem = 999;
            func_0017a034(screen->base.numbers, 8, rem);
            screen->elapsed -= 1.0f;
            if (screen->elapsed <= 0.0f) {
                func_0015e31c(1, 0x01000021);
                screen->elapsed = 5.0f;
            }
            if (screen->previous_values[1] >= screen->target_value) {
                screen->elapsed = 0.0f;
                func_001db9f4();
                if (screen->previous_values[1] < screen->level_capacity)
                    func_00166ae8(screen, 3, -1);
                else
                    screen->phase = 3;
            }
            break;
        }
        case 3:
            screen->elapsed += func_00191134();
            if (screen->elapsed >= 2000.0f)
                func_00166ae8(screen, 4, -1);
            break;
        }
        break;
    case 3:
        if (screen->phase == 0) {
            screen->phase = 1;
            func_00179600(screen->base.controls, 4, 1);
            switch (screen->mode) {
            case 2:
                func_00179d48(screen->base.controls, 4, 1, 0);
                break;
            case 0:
                func_00179d48(screen->base.controls, 4, 0, 0);
                break;
            }
        }
        if (func_0017710c(screen->base.controls, 4) != -1) {
            if (screen->mode == 2) {
                struct TransformEntry *entry = func_00174454(13, 0);
                if (entry->count == 0) {
                    func_00166700(screen, 4);
                } else if (func_00175838() == 3) {
                    func_00166700(screen, 8);
                } else {
                    func_00166700(screen, 9);
                }
                entry->count = 0;
            } else {
                screen->previous_states[screen->active_layer] = screen->states[screen->active_layer];
                func_00166ae8(screen, 5, -1);
                initialize_overlay(screen, 1, 9);
            }
        }
        break;
    case 4:
        if (screen->phase == 0) {
            screen->phase = 1;
            func_001665a4(screen->base.progress, 3);
        }
        if (func_00166408(screen->base.progress) == 0)
            func_00166ae8(screen, 3, -1);
        break;
    }
}

static void initialize_overlay(struct RecordScene *screen, int layer, int state)
{
    screen->active_layer = layer;
    screen->states[layer] = state;
    screen->phase = 0;
}
