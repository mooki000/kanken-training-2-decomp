/* [INFERENCE] Audio manager tag-stack release routine; clears all or pops tags
 * via RegionHeapOwner. */
#include "game/runtime.h"
#include "game/scheduler.h"
#include "game/screen.h"
#include "game/task_runtime.h"

void func_0012d1d8(int count, int preserve)
{
    if (bss_0029f540.active == 0)
        return;
    if (count == 0) {
        func_00138cdc(bss_0029f540.heap);
        bss_0029f540.tag_count = 0;
        /* Clears all 64 int slots (0x100 bytes) of TaskRuntime::tags. */
        func_0019cecc(bss_0029f540.tags, 0x100);
        return;
    }
    if (preserve == 0) {
        int i;
        /* ORIGINAL BUG: bss_0029f540.tag_count is not upper-bounds-checked
         * against the 64-slot tags array before indexing tags[tag_count]. */
        for (i = 0; i < count; ++i) {
            bss_0029f540.tag_count--;
            if (bss_0029f540.tag_count <= 0)
                bss_0029f540.tag_count = 0;
            func_00138d30(bss_0029f540.heap, bss_0029f540.tags[bss_0029f540.tag_count]);
            bss_0029f540.tags[bss_0029f540.tag_count] = 0;
        }
        return;
    }
    /* ORIGINAL BUG: when preserve != 0 and count < 0, tag_count clamps at 0
     * so tag_count <= count is never satisfied, causing a nonterminating loop;
     * tag_count is also not upper-bounds-checked against the 64-slot tags array. */
    for (;;) {
        if (bss_0029f540.tag_count <= count)
            break;
        bss_0029f540.tag_count--;
        if (bss_0029f540.tag_count <= 0)
            bss_0029f540.tag_count = 0;
        func_00138d30(bss_0029f540.heap, bss_0029f540.tags[bss_0029f540.tag_count]);
        bss_0029f540.tags[bss_0029f540.tag_count] = 0;
    }
}
