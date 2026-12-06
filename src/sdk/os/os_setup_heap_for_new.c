#include "game/memory_arena.h"
#include "game/sdk_init.h"

extern struct MappedMemoryBlock bss_004b2038;
extern void func_0010ccac(void *address, unsigned size);

void func_00106fbc(unsigned size)
{
    void *addr;
    func_0011073c(&bss_004b2038, size);
    addr = bss_004b2038.address;
    __schedule_barrier();
    func_0010ccac(addr, size);
}
