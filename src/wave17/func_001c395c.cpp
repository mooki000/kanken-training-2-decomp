#include "game/display_groups.h"
#include "game/scene_enter_decls.h"

/* func_001be68c passes UserSetupScene slots table at +0x210 (struct AssetSlot **, see scene_enter_decls.h).
 * [INFERENCE] The group name; the table argument is unused and no return is consumed. */

extern "C" void func_001c395c(struct AssetSlot **slots)
{
    func_0017a7e4(bss_002910b4, -1, 3, 128);
}
