#include "game/resource_descriptors.h"
#include "game/screen.h"
#include "game/screen_operations.h"
#include "game/selection_collections.h"

/* This factory wrapper retains the matching register assignment at the creation site. */
static ResourceEvent *create_scalar_object(const ResourceDescriptor *descriptor,
                                                         float depth)
{
    return func_0017a818(descriptor, 4, 0, 0.0f, 0.0f, depth);
}

/* [INFERENCE] Creates the display object of every selected, still empty scalar
 * handle from the shared descriptor table (at most 13 handles). */
extern "C" void func_00172b38(ScalarCollection *dialog)
{
    int index = 0;
    int row;
    /* The 13-handle limit only ends the column loop; the collection is built
     * with one 32-bit mask word (MaskDimensions(32): word_count 1), so only row
     * 0 occurs and at most 13 of the 20 handles are visited. */
    for (row = 0; row < dialog->word_count; ++row) {
        unsigned column;
        for (column = 0; (int)column < dialog->bits_per_word; ++column) {
            if (dialog->mask[row] & (1u << column)) {
                ScalarHandle *handle = dialog->entries[index];
                if (handle && !handle->object)
                    handle->object = create_scalar_object(bss_002471f8[index], 1.2f);
            }
            if (++index >= 13)
                break;
        }
    }
}
