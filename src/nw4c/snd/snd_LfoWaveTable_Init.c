#include "game/audio_voice.h"
#include "game/functions.h"
extern void func_0019cecc(void *destination, unsigned int size);

void func_00147478(void)
{
    func_0019cecc(&bss_004b8440, 0x200);
    bss_004b8440.entries[0] = func_00149428;
    bss_004b8440.entries[1] = func_001493c4;
    bss_004b8440.entries[2] = func_00149424;
    bss_004b8440.entries[3] = func_001493a8;
    bss_004b8440.entries[4] = func_00149388;
}
