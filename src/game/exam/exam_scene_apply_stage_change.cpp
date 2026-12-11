#include "game/category_progress.h"
#include "game/display_animation.h"
#include "game/item_entries.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/menu_controller.h"
#include "game/notification.h"
#include "game/scene_classes.h"
#include "game/screen.h"
#include "game/selection.h"
#include "game/selection_collections.h"
#include "game/selection_components.h"
#include "game/text_renderer.h"
#include "game/training_screen.h"
#include "game/transition_controller.h"
#include "game/w11_control.h"

/* [INFERENCE] ExamScene_ApplyStageChange: tears down the panels of the stage
 * being left (previous_stages[0]) and sets up the panels of the stage being
 * entered (stages[0]). Written for this project; twin of
 * TrainingScene_ApplyPhaseChange (src/game/scenes/scene_09_controller.cpp).
 *
 * OUTPUT-SHAPING (each is required for the match; the ablations are listed in
 * docs/known-issues-c051-exam-controller-r2.md):
 * - One local `flag` is zero before the second switch. Case 1 passes it to
 *   any_saved_selection_pairs (the value returned when nothing is found) and
 *   case 2 passes it, still zero, as the last argument of func_0017365c; case 2
 *   then reuses it as its second show flag (controls 4). A literal 0 in either
 *   call, or a separate second show flag, mismatches. No source-level reason
 *   for the reuse is claimed: the original keeps the zero and that show flag
 *   in different registers (r7, r5).
 * - In case 15 `category` is declared before the row loop, `sel` is reused
 *   for the selected category, and the second read of data_0023ecf4 has its
 *   own variable (`set2`).
 * - The five statistics are written by show_category_numbers, and the result
 *   icons are shown or hidden by set_exam_slots_visible (three call sites), not
 *   by inline calls.
 * - any_saved_selection_pairs takes the value it returns when nothing is
 *   found (the scratch flag), not a constant.
 * - Case 3 of the first switch leaves with a goto, see there. */

/* [INFERENCE] Writes the selected category's statistics into number slots
 * 0x1c..0x20 (OUTPUT-SHAPING, see the file comment). */
static void show_category_numbers(struct ExamScene *scene, int category, int cleared,
                                  int total, int third, int fourth)
{
    func_0017a034(scene->numbers, 0x1c, cleared);
    func_0017a034(scene->numbers, 0x1d, total);
    func_0017a034(scene->numbers, 0x1e, third);
    func_0017a034(scene->numbers, 0x1f, fourth);
    func_0017a034(scene->numbers, 0x20, category);
}

/* [INFERENCE] Shows or hides the three result icons and the footer badge; when
 * showing, only on the result stage (14). OUTPUT-SHAPING, see the file comment:
 * the original keeps `visible` in one register across the four calls. */
static void set_exam_slots_visible(struct ExamScene *scene, int visible)
{
    if (visible == 0 || scene->stages[0] == 14) {
        func_00173dac(scene->selection_slots, 0, visible);
        func_00173dac(scene->selection_slots, 1, visible);
        func_00173dac(scene->selection_slots, 2, visible);
        func_00173d90(scene->footer_slots, 0, visible);
    }
}

/* Returns 1 when some category i (0..11) has a filled pair in row i of the
 * selection table chosen by the `extra` half of secondary pair (i, 0)
 * (func_001dc844: 0 primary, otherwise secondary); else `otherwise`
 * (OUTPUT-SHAPING, see the file comment). */
static int any_saved_selection_pairs(int otherwise)
{
    int extra, value;
    for (int i = 0; i <= 11; ++i) {
        func_00173748(1, i, 0, &value, &extra);
        if (func_001dc844(extra, i) != 0) {
            return 1;
        }
    }
    return otherwise;
}

extern "C" void func_00178154(struct ExamScene *scene, int reset)
{
    if (reset != 0) {
        if (scene->secondary_selection != 0 && scene->secondary_selection != 3) {
            func_001795cc(scene->navigation, 0, -1);
            func_00170e50(scene->navigation, 1);
            func_00174078(scene->statistics);
            func_00179600(scene->controls, 7, 1);
        } else {
            func_0017a6f4(scene->buttons, 0);
            func_001795cc(scene->navigation, 0, 1);
            func_00179600(scene->controls, 0, 1);
        }
        func_00173fb4(scene->numbers);
    }

    switch (scene->previous_stages[0]) {
    case 1:
        func_00179600(scene->controls, 1, 0);
        break;
    case 2:
        func_00179600(scene->controls, 2, 0);
        func_00179600(scene->controls, 3, 0);
        func_00179600(scene->controls, 4, 0);
        func_00179600(scene->controls, 5, 0);
        func_00179600(scene->controls, 9, 0);
        func_00179600(scene->controls, 10, 0);
        func_00173fb4(scene->numbers);
        func_00173f9c(scene->transition, 1);
        break;
    case 3:
        func_00179600(scene->controls, 6, 0);
        /* Not `break`: with `break` the compiler shares this call with the
         * last case's, as it does for case 1, and the function is 8 bytes
         * shorter. [INFERENCE] The original left this case by another route
         * than the other cases. */
        goto enter_stage;
    case 4:
        func_00173ef4(scene->optional_panel);
        func_00173fb4(scene->numbers);
        func_00179d48(scene->controls, 0, 1, 0);
        func_0017a0e0(scene->display, 0, 0);
        func_00173e48(scene->subpanel, 0);
        break;
    case 14:
        func_00173ef4(scene->optional_panel);
        func_00173fb4(scene->numbers);
        func_00179600(scene->controls, 7, 0);
        func_0017a0e0(scene->display, 0, 0);
        set_exam_slots_visible(scene, 0);
        func_00173e48(scene->subpanel, 0);
        break;
    case 15:
        func_001795bc();
        func_00174078(scene->statistics);
        func_00173fb4(scene->numbers);
        func_00179600(scene->controls, 8, 0);
        break;
    }

enter_stage:
    /* Scratch flag, see the file comment. */
    int flag = 0;
    switch (scene->stages[0]) {
    case 1: {
        int sel = func_00174444();
        scene->selected = sel;
        if (sel == -1) {
            if (func_00174430() == 0) {
                func_00174210(scene->selector, 7);
            } else if (func_00174470() == -1) {
                func_00174210(scene->selector, 0);
            } else {
                func_00174210(scene->selector, 1);
            }
        } else if (sel == 0) {
            func_00174210(scene->selector, 8);
        } else if (sel == 1) {
            func_00174210(scene->selector, 9);
        }
        func_00173d8c(scene->handle_panel, 0);
        func_00179600(scene->controls, 1, 1);
        func_00178e98(scene->controls, 1);
        func_001780c4(scene->controls, 1, 1, any_saved_selection_pairs(flag));
        break;
    }
    case 2: {
        func_00163488(scene, 0);
        func_00173d8c(scene->handle_panel, 1);
        func_001795cc(scene->navigation, 1, -1);
        func_00179600(scene->controls, 2, 1);
        func_00178e98(scene->controls, 2);
        func_00178e98(scene->controls, 3);
        func_00178e98(scene->controls, 4);
        func_00178e98(scene->controls, 5);
        for (int i = 4; i <= 15; ++i) {
            func_0017a034(scene->numbers, i, func_001dc4a4(i - 4));
        }
        func_0017365c(scene->controls, 2, 7, 1, 1, flag); /* flag is still 0 */
        func_00173630(scene->controls, 1, 7);
        int show_grades = 1;
        unsigned mask = func_0017418c();
        if (func_00174470() == -1) show_grades = 0;
        if (func_00174444() == 1) show_grades = 0;
        if (func_00174430() == 0) show_grades = 0;
        func_00179600(scene->controls, 3, show_grades);
        if (show_grades) {
            for (int i = 0; i < 12; ++i) {
                if ((mask & (1u << i)) != 0) {
                    func_00179d48(scene->controls, 3, i, show_grades);
                } else {
                    func_00179d48(scene->controls, 3, i, 0);
                }
            }
        }
        flag = 1; /* the scratch flag reused as the second show flag */
        func_0017418c();
        if (func_00174470() == -1) flag = 0;
        func_00179600(scene->controls, 4, flag);
        if (flag) {
            for (int i = 0; i < 12; ++i) {
                func_00179d48(scene->controls, 4, i, func_001dbaac(i));
            }
        }
        func_00179600(scene->controls, 5, 1);
        if (func_00174444() == 1) {
            int extra, value;
            for (int i = 0; i <= 11; ++i) {
                func_00173748(1, i, 0, &value, &extra);
                if (func_001dc844(extra, i) != 0) {
                    func_001780c4(scene->controls, 2, i, 1);
                } else {
                    func_001780c4(scene->controls, 2, i, 0);
                }
            }
        } else {
            for (int i = 0; i <= 11; ++i) {
                func_001780c4(scene->controls, 2, i, 1);
            }
        }
        func_0016337c(scene, 0);
        func_00173f9c(scene->transition, 0);
        break;
    }
    case 3: {
        int mode = func_00173620();
        scene->selected = mode;
        switch (mode) {
        case -1:
            func_00174210(scene->selector, 2);
            break;
        case 0:
        case 1:
            func_00174210(scene->selector, 0x10);
            break;
        default:
            func_00174210(scene->selector, 0x11);
            break;
        }
        func_00173d8c(scene->handle_panel, 2);
        func_001795cc(scene->navigation, 1, -1);
        func_00179600(scene->controls, 6, 1);
        func_00178e98(scene->controls, 6);
        switch (func_001795bc()) {
        case 9:
        case 10:
        case 11:
            func_00179d48(scene->controls, 6, 0, 1);
            func_00179d48(scene->controls, 6, 1, 0);
            func_00179d48(scene->controls, 6, 2, 1);
            func_00179d48(scene->controls, 6, 3, 0);
            func_00179d48(scene->controls, 6, 4, 0);
            break;
        case 0:
        case 1:
            func_00179d48(scene->controls, 6, 0, 0);
            func_00179d48(scene->controls, 6, 1, 1);
            func_00179d48(scene->controls, 6, 2, 0);
            func_00179d48(scene->controls, 6, 3, 0);
            func_00179d48(scene->controls, 6, 4, 1);
            break;
        default:
            func_00179d48(scene->controls, 6, 0, 0);
            func_00179d48(scene->controls, 6, 1, 1);
            func_00179d48(scene->controls, 6, 2, 0);
            func_00179d48(scene->controls, 6, 3, 1);
            func_00179d48(scene->controls, 6, 4, 0);
            break;
        }
        break;
    }
    case 4: {
        unsigned available = func_0017418c();
        int sel = func_001795bc();
        /* ORIGINAL BUG: sel is not range-checked against [0, 31] before
         * 1u << sel. func_001795bc returns a signed global that the program
         * also sets to -1 (for example ExamScene_Enter at 0x001a05a4 and
         * func_00163770 at 0x00163b54); when func_00174444() != 1 and
         * func_00174430() != 0, a value outside [0, 31] reaches the shift,
         * which is undefined in C (the original's register shift uses the low
         * byte: -1 gives 0 and selects resource 3). [INFERENCE] Callers are not
         * expected to supply it: the stage machine func_00163770 stores a list
         * index it has tested against -1 (0x0016392c-0x00163938) before it
         * moves on. Same label as the twin test in func_00163488. */
        if (func_00174444() == 1 || func_00174430() == 0 || (available & (1u << sel)) == 0) {
            func_00174210(scene->selector, 3);
        } else {
            func_00174210(scene->selector, 0x12);
        }
        func_00173d8c(scene->handle_panel, 3);
        func_00170e50(scene->navigation, 1);
        func_001b472c(scene->optional_panel, 0);
        func_0017a034(scene->numbers, 0, func_00174470());
        func_0017a034(scene->numbers, 1, func_001795bc());
        func_0017a034(scene->numbers, 2, func_00173620());
        func_0017a0e0(scene->display, 0, 1);
        func_00166eac(scene->display, 0, -100.0f, -33.0f);
        func_00179600(scene->controls, 0, 1);
        func_00179d48(scene->controls, 0, 0, 1);
        func_00179d48(scene->controls, 0, 1, 1);
        if (func_00173608()) {
            func_00173408(scene->subpanel, 1);
        }
        break;
    }
    case 9:
        if (func_00173608()) {
            func_00173350(3);
        }
        /* fall through: stage 9 shares the result panel setup below; only
         * stage 14 restores the stored panel state. */
    case 14: {
        if (scene->stages[0] == 14) {
            /* ORIGINAL BUG: data_0023ecf4 (allocated with the non-throwing
             * tagged startup allocator) is passed unchecked to func_001743d8,
             * which reads list->pages ([INFERENCE] failure reachability
             * unproved). */
            scene->field_b8 = func_001743d8(data_0023ecf4);
            func_001732b4(scene);
        }
        func_00173d8c(scene->handle_panel, 4);
        func_001b472c(scene->optional_panel, 1);
        func_0017a0e0(scene->display, 0, 1);
        func_00166eac(scene->display, 0, -100.0f, -56.0f);
        func_00179600(scene->controls, 7, 1);
        func_001642ec(scene);
        set_exam_slots_visible(scene, 1);
        TransformEntry *entry = func_00174454(7, 0);
        if ((entry->flags & 0x1000) != 0) {
            func_001c1ddc(scene->footer_slots, 0, -27.0f, -32.0f);
        }
        if ((entry->flags & 0x2000) != 0) {
            func_00173160(scene->selection_slots, 0, 0, 65.0f, 4.0f);
        }
        if ((entry->flags & 0x4000) != 0) {
            func_00173160(scene->selection_slots, 1, 1, 105.0f, -60.0f);
        }
        if ((entry->flags & 0x8000) != 0) {
            func_00173160(scene->selection_slots, 2, 1, 105.0f, -60.0f);
        }
        if (func_00173608()) {
            func_00173408(scene->subpanel, 2);
        }
        break;
    }
    case 15: {
        func_00174210(scene->selector, 0x19);
        func_00173d8c(scene->handle_panel, 5);
        func_00173ef4(scene->optional_panel);
        func_00179600(scene->controls, 8, 1);
        int sel = func_001795bc();
        /* ORIGINAL BUG: data_0023ecf4 (allocated with the non-throwing tagged
         * startup allocator) is passed unchecked, as `set` and `set2`, to
         * func_001730ec, func_00173078, func_001e5d38 and func_001dd4f8, each of
         * which dereferences it ([INFERENCE] failure reachability unproved). */
        ItemPageSet *set = data_0023ecf4;
        CategorySummaryEntry rows[12];
        int count = func_001dd388(sel);
        int category;
        /* ORIGINAL BUG: count, the selected category's group count, is not
         * checked against the 12 rows, and sel (func_001795bc, a signed global
         * the program also sets to -1) is not range-checked before
         * func_001dd388 and func_001dd364 index the twelve-entry category table
         * bss_00290120 with it: a count above 12 writes past rows[], and a sel
         * outside [0, 11] reads a count and categories outside the table.
         * [INFERENCE] Not expected: every group count is a constant of at most
         * 9 (func_00190d0c's twelve calls in question_bank_init_categories.c),
         * and stage 15 is not expected to be entered without a category
         * selected (unproved). */
        for (int i = 0; i < count; ++i) {
            category = func_001dd364(sel, i);
            rows[i].category = category;
            rows[i].total = func_001730ec(set, category);
            rows[i].cleared = func_00173078(set, category);
        }
        func_001ae75c(scene->statistics, sel, rows, 1);
        ItemPageSet *set2 = data_0023ecf4;
        sel = func_001ada74(scene->statistics);
        int cleared = func_00173078(set2, sel);
        int total = func_001730ec(set2, sel);
        int third = func_001e5d38(set2, sel);
        int fourth = func_001dd4f8(set2, sel);
        show_category_numbers(scene, sel, cleared, total, third, fourth);
        set_exam_slots_visible(scene, 0);
        break;
    }
    }

    func_00178e98(scene->controls, 0);
    func_00178e98(scene->controls, 7);
    func_00178e98(scene->controls, 8);
}
