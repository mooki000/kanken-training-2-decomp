#include "game/screen.h"
#include "game/property_descriptor.h"

/* [INFERENCE] Receives UserSetupScene::slots19->handles: nineteen four-byte
 * AssetSlots allocated by getter 0x001c37b8; only the event pointer is read. */
void func_001c3988(struct AssetSlot *const *slots, int index, int value)
{
    if (slots[index] != 0)
        func_0017a968(slots[index]->asset ? &slots[index]->asset->bound.base : 0,
                     bss_002910b4[index], value, 1);
}
