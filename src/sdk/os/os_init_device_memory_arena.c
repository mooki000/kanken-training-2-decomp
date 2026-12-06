#include "game/memory_arena.h"
#include "game/service_availability.h"

struct QueryMemoryInfo {
    unsigned int base;
    unsigned int size;
    unsigned int permission;
    unsigned int state;
};
struct PageInfo {
    unsigned int flags;
};

extern struct MemoryArena bss_004b96f8;
extern unsigned int func_001109cc(struct QueryMemoryInfo *mem, struct PageInfo *page, unsigned int address);

static unsigned int find_device_memory_end(void)
{
    struct QueryMemoryInfo mem;
    struct PageInfo page[2];
    unsigned int address = 0x10000000u;
    do {
        unsigned int result;
        address -= 0x1000u;
        result = func_001109cc(&mem, &page[0], address);
        switch (result >> 31) {
        case 0: break;
        default: return address;
        }
        if (mem.state == 0)
            break;
        address = mem.base;
    } while (address > 0x0e000000u);
    return address;
}

void func_0010bef8(void)
{
    unsigned int address = find_device_memory_end();
    if (address < 0x0e000000u)
        address = 0x0e000000u;
    func_001927b8(&bss_004b96f8, (void *)0x0e000000u, address - 0x0e000000u);
}
