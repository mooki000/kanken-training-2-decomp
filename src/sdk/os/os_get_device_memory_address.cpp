/* nn::os::GetDeviceMemoryAddress: base of the device (linear) memory state that the
 * setup functions fill (data_00242d68). Native adoption of the former C provider. */
#include <preinclude.h>
#include "nn/os.h"
#include "game/memory_arena.h"

namespace nn {
namespace os {

uptr GetDeviceMemoryAddress()
{
    return data_00242d68.base;
}

} // namespace os
} // namespace nn
