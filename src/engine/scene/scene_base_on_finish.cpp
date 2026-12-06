#include "game/functions.h"
#include "game/resource_runtime.h"

void ScreenResourceManager::onFinish()
{
    int i;
    if (secondary != 0) func_001dcf4c(secondary);
    if (primary != 0) func_001dcdd0(primary);
    if (records != 0) func_001e358c(records);
    if (items != 0) func_001b3564(items);
    if (numbers != 0) func_001eaaac(numbers);
    if (controls != 0) func_001e9e7c(controls);
    if (display != 0) func_001eaf70(display);
    if (buttons != 0) func_0015eb90(buttons);
    /* [INFERENCE] callee identity: inlined by armlink; empty component update. */
    if (selector != 0) func_001acc18(selector);
    if (handle_panel != 0) func_001ad134(handle_panel);
    if (navigation != 0) func_001acc1c(navigation);
    if (scalar != 0) func_001b6b88(scalar);
    if (optional_panel != 0) func_001b4718(optional_panel);
    if (animation != 0) func_001b4310(animation);
    if (progress != 0) func_001af244(progress);
    if (subpanel != 0) func_001acebc(subpanel);
    if (message != 0) func_001ad7a0(message);
    if (characters != 0) func_001b6098(characters);
    if (handwriting != 0) func_001b4d58(handwriting);
    if (indicators != 0) func_001b7c88(indicators);
    if (statistics != 0) func_001adff8(statistics);
    if (transition != 0) func_001b6604(transition);
    if (first_count > 0) {
        i = 0;
        do {
            func_001ebb14(this, &first[i]);
            ++i;
        } while (i < first_count);
    }
    if (second_count > 0) {
        i = 0;
        do {
            func_001eb95c(this, &second[i]);
            ++i;
        } while (i < second_count);
    }
    if (third_count > 0) {
        i = 0;
        do {
            func_001ebca0(this, &third[i]);
            ++i;
        } while (i < third_count);
    }
}
