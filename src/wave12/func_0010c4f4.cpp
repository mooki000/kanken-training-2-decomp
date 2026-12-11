#include "game/input_device.h"
#include "game/sized_buffer.h"
/* The initializer consumes a glyph count and returns its incoming buffer pointer.
 * [INFERENCE] The original constructor spelling and object name are unrecovered. */
ResetStateData *func_0010c4f4(ResetStateData *buffer, unsigned count)
{
    if (buffer)
        return func_0011481c(buffer, count);
    return buffer;
}
