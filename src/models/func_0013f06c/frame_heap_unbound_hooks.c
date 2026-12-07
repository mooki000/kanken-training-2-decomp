#include "game/region_heap.h"

/* [INFERENCE] Empty release-mode heap hooks were inlined by armlink and
 * removed by --remove. The original sites establish neither identity nor
 * original address. The opaque FrameHeap pointer (nw::ut::FrameHeap * in C++)
 * is forwarded by the caller; neither candidate hook accesses it. */
void frame_heap_release_lock(struct FrameHeap *heap)
{
    (void)heap;
}

void frame_heap_release_unlock(struct FrameHeap *heap)
{
    (void)heap;
}
