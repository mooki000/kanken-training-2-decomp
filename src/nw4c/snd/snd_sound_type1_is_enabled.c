#include "game/sound_format.h"

unsigned func_00140c98(const struct SoundType1Details *details)
{
    unsigned value;
    if (!func_0018279c(&details->option_flags, &value, 1))
        return 1;
    return (unsigned char)(value >> 8) != 0;
}
