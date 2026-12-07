/* C++ so the device-memory range comes from the native nn::os::GetDeviceMemoryAddress and
 * nn::os::GetDeviceMemorySize (include/nn/os.h); the prototype stays extern "C" (game/functions.h). */
#include <preinclude.h>
#include "nn/os.h"
#include "game/functions.h"
#include "game/sdk_init.h"

static int ContainsRange(unsigned base, unsigned size, unsigned start, unsigned end)
{
    unsigned limit = base + size;
    return base <= start && start <= limit &&
           base <= end && end <= limit && start < end;
}

extern "C" unsigned func_00182b5c(unsigned address, unsigned size)
{
    unsigned end = address + size;
    unsigned base = nn::os::GetDeviceMemoryAddress();
    unsigned span_size = nn::os::GetDeviceMemorySize();
    if (ContainsRange(base, span_size, address, end))
        return data_00243798.second + address;
    return 0;
}
