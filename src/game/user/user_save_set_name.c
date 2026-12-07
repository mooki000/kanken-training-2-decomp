#include <string.h>
#include "game/notification.h"

void func_001dc258(int index, const unsigned short *name)
{
    unsigned *destination;
    if (index == -1)
        destination = bss_00280af8.storage.words;
    else
        destination = bss_002476b0[index].storage.words;
    memcpy(destination, name, 20);
}
