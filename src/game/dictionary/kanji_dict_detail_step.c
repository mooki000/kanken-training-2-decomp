#include "game/animation.h"
#include "game/controller_transitions.h"
#include "game/functions.h"
#include "game/messages.h"
#include "game/packed_records.h"
#include "game/playback_screen.h"
#include "game/scene_classes.h"
#include "game/selection.h"
#include "game/training_screen.h"
#include "game/w11_control.h"

/* [INFERENCE] Not yet matched: re-pages the kanji result grid and clamps
 * item_index to the visible page. */
extern void func_0016df0c(struct KanjiDictionaryScene *screen);

static __forceinline void set_state(struct KanjiDictionaryScene *screen, int state)
{
    screen->states[screen->layer] = state;
    screen->initialized = 0;
}

static __forceinline void change_layer(struct KanjiDictionaryScene *screen, int layer, int state)
{
    screen->previous_layer = screen->layer;
    screen->layer = layer;
    screen->states[layer] = state;
}

/* ORIGINAL BUG: a negative item_count bypasses the upper-bound check against
 * item_count, and a negative item_index is not rejected before entries[] is
 * read. */
static int get_entry_id(struct KanjiDictionaryScene *screen)
{
    if (screen->item_count == 0)
        return -1;
    if (screen->item_count > 0 && screen->item_index >= screen->item_count)
        return -1;
    return func_0017749c(screen->base.secondary, screen->entries[screen->item_index]);
}

/* ORIGINAL BUG: same unchecked negative item_count / item_index as
 * get_entry_id before entries[] is read. */
static void apply_current_entry(struct KanjiDictionaryScene *screen)
{
    if (screen->item_count == 0)
        return;
    if (screen->item_count > 0 && screen->item_index >= screen->item_count)
        return;
    func_001773cc(screen->base.message, screen->base.secondary, screen->entries[screen->item_index]);
    func_0017a258(screen->base.animation, func_0017a424(screen->base.message), 260.0f);
    func_0016d554(screen->rows, func_0017a210(screen->base.animation));
}

/* [INFERENCE] Kanji-dictionary detail step: shows the selected entry's audio
 * and reading, pages through results (15 per page) and returns to layer 0.
 * ORIGINAL BUG: the current layer is not bounds-checked against states[3],
 * and states 7 and 10 read entries[item_index] without bounds checks. */
void func_001b8424(struct KanjiDictionaryScene *screen)
{
    int prev_idx;
    switch (screen->states[screen->layer]) {
    case 6:
        if (func_00177124(7) == 0) {
            screen->item_index = 0;
            func_0016d6dc(screen, 1);
            func_001770cc(screen->base.controls, 3, 0);
            func_001770cc(screen->base.controls, 6, 0);
            {
                int entry = get_entry_id(screen);
                if (entry != -1) {
                    func_0017771c(screen->base.message, (unsigned)entry);
                    func_00186598();
                    set_state(screen, 7);
                    break;
                }
            }
            func_00181b68(7, 0, 1);
            set_state(screen, 8);
        }
        break;
    case 7:
        if (func_0019efd0() == 0) {
            if (screen->initialized == 0) {
                screen->initialized = 1;
                func_00177354(screen->base.message, screen->entries[screen->item_index]);
            } else {
                apply_current_entry(screen);
                func_00181b68(7, 0, 1);
                set_state(screen, 8);
            }
        }
        break;
    case 8:
        if (func_00177124(7) == 0)
            set_state(screen, 9);
        break;
    case 9:
        if (screen->initialized == 0) {
            screen->initialized = 1;
            func_001770cc(screen->base.controls, 3, 1);
            func_001770cc(screen->base.controls, 6, 1);
        }
        if (func_0017710c(screen->base.controls, 3) == 0) {
            set_state(screen, 11);
        } else {
            switch (func_00178f84(screen->base.controls, 6)) {
            case 0:
                if (screen->page < screen->last_page) {
                    prev_idx = screen->item_index;
                    screen->page++;
                    func_0016df0c(screen);
                    if (screen->item_index != prev_idx) {
                        int entry = get_entry_id(screen);
                        if (entry != -1) {
                            func_0017771c(screen->base.message, (unsigned)entry);
                            func_00186598();
                            set_state(screen, 10);
                            return;
                        }
                    }
                }
                break;
            case 1:
                if (screen->page > 0) {
                    prev_idx = screen->item_index;
                    screen->page--;
                    func_0016df0c(screen);
                    if (screen->item_index != prev_idx) {
                        int entry = get_entry_id(screen);
                        if (entry != -1) {
                            func_0017771c(screen->base.message, (unsigned)entry);
                            func_00186598();
                            set_state(screen, 10);
                            return;
                        }
                    }
                }
                break;
            }
            /* [INFERENCE] callee identity: tier4_menu_row_selected is the
             * armlink-inlined and removed W11ControlScreen selection getter
             * (src/game/common/menu_row_accessors.c). */
            if (tier4_menu_row_selected(screen->rows) != -1) {
                screen->item_index = tier4_menu_row_selected(screen->rows) + screen->page * 15;
                {
                    int entry = get_entry_id(screen);
                    if (entry != -1) {
                        func_0017771c(screen->base.message, (unsigned)entry);
                        func_00186598();
                        set_state(screen, 10);
                    }
                }
            } else {
                func_00177598(screen->base.message, func_001775a4(screen->base.animation), 0.0f);
            }
        }
        break;
    case 10:
        if (func_0019efd0() == 0) {
            if (screen->initialized == 0) {
                screen->initialized = 1;
                func_00177354(screen->base.message, screen->entries[screen->item_index]);
            } else {
                apply_current_entry(screen);
                set_state(screen, 9);
            }
        }
        break;
    case 11:
        func_001770cc(screen->base.controls, 3, 0);
        func_001770cc(screen->base.controls, 6, 0);
        func_00181b68(7, 1, 1);
        {
            int layer = 0;
            change_layer(screen, layer, 2);
        }
        break;
    }
}
