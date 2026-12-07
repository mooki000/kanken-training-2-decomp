/* nn::os::GetDeviceMemorySize: size of the device (linear) memory state that the
 * setup functions fill (data_00242d68). Native adoption of the former C provider. */
#include <preinclude.h>
#include "nn/os.h"
#include "game/memory_arena.h"

namespace nn {
namespace os {

size_t GetDeviceMemorySize()
{
    return data_00242d68.size;
}

} // namespace os
} // namespace nn
