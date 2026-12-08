#include "game/playback_screen.h"
#include "game/property_descriptor.h"
#include "game/screen.h"

static __inline void set_handle_active(struct AssetSlot *handle, int active)
{
    struct DisplayObject *display = handle->asset ? &handle->asset->bound.base : 0;
    if (display == 0)
        return;
    switch (func_0017a9a0(display, 0)) {
    case 3: func_00195a08(display, 0, active); break;
    case 6: func_001826fc(display, active); break;
    case 5: func_0015e948(display, active); break;
    }
}

static __inline void set_logo_active(struct TitleBottomLogoGroup *options, int index, int active)
{
    struct AssetSlot *handle = options->handles[index];
    if (handle != 0) {
        set_handle_active(handle, active);
        if (handle->asset != 0) {
            const struct NameTable *table = bss_00290d28[index];
            /* An initialized logo requires the matching descriptor table. */
            if (table->count > 0)
                func_0017a968(&handle->asset->bound.base, table, 0, 1);
        }
    }
}

static __inline void set_all_logos(struct TitleBottomLogoGroup *options, int active)
{
    int i = 0;
    while (1) {
        set_logo_active(options, i, active);
        ++i;
        if (i >= 4)
            break;
    }
}

/* [INFERENCE] TitleBottomLogo_Select: hides all 4 bottom-screen title logos
 * and activates the selected entry if in range [0, 4). */
void func_00167f7c(struct TitleBottomLogoGroup *options, int selection)
{
    set_all_logos(options, 0);
    if (selection >= 0) {
        if (selection < 4)
            set_logo_active(options, selection, 1);
    }
}
