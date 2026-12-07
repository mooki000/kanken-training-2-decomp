#include "ctr/svc.h"
#include "game/framebuffer.h"
#include "game/memory_arena.h"
#include "game/reset_reference.h"
#include "game/result.h"
#include "game/service_protocol.h"

extern void func_00180a4c(void *dst, const struct DisplayFramebuffer *displays,
                          const struct DisplayMemoryLayout *layout);

static long long display_timeout(void)
{
    return data_00242a40.nanoseconds;
}

static int send_display_layout(unsigned channel, unsigned command,
                               const struct DisplayMemoryLayout *layout)
{
    return func_00185fc0(channel, command, layout, sizeof(*layout),
                         data_00242a34, display_timeout());
}

static void init_mapped_block(struct MappedMemoryBlock *block)
{
    block->next = 0;
    block->previous = 0;
    block->address = 0;
    block->size = 0;
    block->read_only = 0;
    block->handle = 0;
    block->mapped = 0;
}

static struct Result close_mapped_block(struct MappedMemoryBlock *block)
{
    struct Result r;
    r.value = 0;
    func_00182198(block);
    if (block->handle != 0) {
        svcCloseHandle(block->handle);
        block->handle = 0;
    }
    return r;
}

struct Result func_00142a58(unsigned channel)
{
    struct DisplayFramebufferPair pair;
    struct DisplayFramebuffer *current = pair.display;
    struct MappedMemoryBlock block;
    CtrHandle handle;
    CtrHandle block_handle;

    __aeabi_vec_ctor_nocookie_nodtor(current, func_00142a54,
                                     sizeof(*current), 2);
    func_00142b8c(&pair);
    func_00142bf0(channel, display_timeout());
    bss_0049ee8c.lower_format = current[0].format;
    bss_0049ee8c.upper_format = current[1].format;
    if (current[0].left != current[0].right)
        bss_0049ee8c.stereo = 1;
    else
        bss_0049ee8c.stereo = 0;
    func_00142e70(&bss_0049ee8c);
    init_mapped_block(&block);
    send_display_layout(channel, 2, &bss_0049ee8c);
    handle = 0;
    /* ORIGINAL BUG: the results of func_00142bf0 (wait), func_00142d74 (handle
     * receive) and func_00146664 (map) are ignored. If the map fails (for
     * example a size that is not 4 KiB aligned, where func_00147f68 returns
     * before touching the block, or an invalid handle), block.address is still
     * 0 and func_00180a4c copies both framebuffers to the layout offsets from
     * it; the function still reports success. */
    func_00142d74(channel, &handle);
    block_handle = handle;
    func_00146664(&block, block_handle, bss_0049ee8c.size, 3);
    func_00180a4c(block.address, pair.display, &bss_0049ee8c);
    func_00182198(&block);
    func_00142fa4(&bss_0049ee8c, sizeof(bss_0049ee8c));
    return close_mapped_block(&block);
}
