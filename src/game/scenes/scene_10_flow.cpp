/* ORIGINAL BUG: data_0023ecf4 is allocated with a non-throwing tagged allocator at
 * startup and dereferenced here without a null check ([INFERENCE] failure reachability unproved). */
/* [INFERENCE] callee identity: tier4_pageset_set_content is an armlink-inlined and removed single-store helper; historical identity is unproved. */
#include "game/command_state.h"
#include "game/item_pages.h"
#include "game/scene_classes.h"
#include "game/scene_lifecycle.h"
#include "game/selection.h"
#include "game/selection_components.h"

static inline void set_mode(AbilityIntroScene *scene, int next)
{
    scene->previous_modes[scene->stack_index] = scene->modes[scene->stack_index];
    scene->modes[scene->stack_index] = next;
}

extern "C" void func_001ab680(AbilityIntroScene *scene)
{
    switch (scene->modes[scene->stack_index]) {
    case 1:
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 2);
            func_001737c0(scene, 0);
            scene->elapsed = 0.0f;
        }
        break;
    case 2:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 30.0f) {
            func_00170fc4(scene->objects, 0, 1);
        }
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 3);
            func_001737c0(scene, 0);
            scene->elapsed = 0.0f;
        }
        break;
    case 3:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 15.0f) {
            func_00170fc4(scene->objects, 1, 1);
        }
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 4);
            func_001737c0(scene, 0);
            scene->elapsed = 0.0f;
        }
        break;
    case 4:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 60.0f) {
            func_00170fc4(scene->objects, 2, 1);
        }
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 5);
            func_001737c0(scene, 0);
            scene->elapsed = 0.0f;
        }
        break;
    case 5:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 75.0f) {
            func_00170fc4(scene->objects, 3, 1);
        }
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 6);
            func_001737c0(scene, 0);
            scene->elapsed = 0.0f;
        }
        break;
    case 6:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 90.0f) {
            func_00170fc4(scene->objects, 4, 1);
        }
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 7);
            func_001737c0(scene, 0);
            scene->elapsed = 0.0f;
        }
        break;
    case 7:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 15.0f) {
            func_00170fc4(scene->objects, 5, 1);
        }
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 8);
            func_001737c0(scene, 0);
            scene->elapsed = 0.0f;
        }
        break;
    case 8:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 15.0f) {
            func_00170fc4(scene->objects, 6, 1);
        }
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 9);
            func_001737c0(scene, 0);
            scene->elapsed = 0.0f;
        }
        break;
    case 9:
        scene->elapsed += 1.0f;
        if (scene->elapsed == 30.0f) {
            func_00170fc4(scene->objects, 7, 1);
        }
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 10);
            func_001737c0(scene, 0);
        }
        break;
    case 10: {
        int result = func_0017710c(scene->controls, 0);
        if (result == 0) {
            func_001ab590(scene, 4);
        } else if (result == 2) {
            set_mode(scene, 12);
        }
        break;
    }
    case 11: {
        int result = func_0017710c(scene->controls, 0);
        if (result == 0) {
            func_001ab590(scene, 4);
        } else if (result == 2) {
            if (func_00173608()) {
                func_00173350(1);
            }
            set_mode(scene, 12);
        }
        break;
    }
    case 12: {
        scene->entry_index = 11;
        ItemPageSet *set = data_0023ecf4;
        func_00173058(11);
        func_00172fdc(2);
        func_00172f50(set);
        tier4_pageset_set_content(set, scene->records);
        func_001719f4(set, 5, 3, 11, -1, 1);
        goto enter_13;
    }
    case 13:
        if (scene->entry_index != 11) {
            func_00171a34(scene->records, scene->entry_index, -1, 1);
        }
        func_00172f38(scene->records);
        set_mode(scene, 14);
        break;
    case 14:
        if (func_00172f28(scene->records) == 0) {
            ItemPageSet *set = data_0023ecf4;
            int entry = scene->entry_index;
            if (entry == -1) {
                func_00173058(11);
                func_00172fdc(2);
                func_00172f50(set);
                tier4_pageset_set_content(set, scene->records);
                func_001719f4(set, 5, 3, 11, -1, 1);
            } else {
                func_001e5dac(set, entry);
            }
            func_00172e60(scene->records);
            --scene->entry_index;
            if (scene->entry_index < 0) {
                set_mode(scene, 15);
            } else {
enter_13:
                set_mode(scene, 13);
            }
        }
        break;
    case 15:
        func_001ab590(scene, 11);
        break;
    case 16:
        if (func_0017710c(scene->controls, 0) == 1) {
            if (scene->flow_mode == 2) {
                set_mode(scene, 17);
                func_001737c0(scene, 0);
            } else if (scene->flow_mode == 3) {
                func_001ab590(scene, 4);
            }
        }
        break;
    case 17:
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 18);
            func_001737c0(scene, 0);
        }
        break;
    case 18:
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 19);
            func_001737c0(scene, 0);
        }
        break;
    case 19:
        if (func_0017710c(scene->controls, 0) == 1) {
            set_mode(scene, 20);
            func_001737c0(scene, 0);
        }
        break;
    case 20:
        if (func_0017710c(scene->controls, 0) == 1) {
            func_001ab590(scene, 4);
        }
        break;
    }
}
