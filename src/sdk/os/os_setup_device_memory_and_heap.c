/* [INFERENCE] Semantic name: OS_SetupDeviceMemoryAndHeap; sibling of
 * src/sdk/os/os_setup_device_memory.c. */
#include "game/sdk_init.h"
#include "game/memory_arena.h"
#include "game/command_group.h"
#include "game/waitable_handle.h"

static int setup_device_memory(unsigned size)
{
    unsigned address;
    unsigned current;
    int result;
    if (size & 0xfff)
        return (int)0xe0e01bf2;
    current = data_00242d68.linear_size;
    if (size > current) {
        unsigned start = current + 0x08000000;
        unsigned length = size - current;
        result = func_00195cd8(&address, start, 0, length, 3, 3);
        if ((int)((unsigned)result & 0x80000000) >= 0)
            data_00242d68.linear_size = size;
    } else {
        unsigned start = size + 0x08000000;
        unsigned length = current - size;
        result = func_00195cd8(&address, start, 0, length, 1, 0);
        if ((int)((unsigned)result & 0x80000000) >= 0)
            data_00242d68.linear_size = size;
    }
    return result;
}

void func_00106f00(unsigned size)
{
    int result = setup_device_memory(size);
    switch ((unsigned)result >> 31) {
    case 0: break;
    default: func_0019dfbc(result); break;
    }
    func_0010be94((void *)0x08000000u, data_00242d68.linear_size);
    func_0010bec8();
}
