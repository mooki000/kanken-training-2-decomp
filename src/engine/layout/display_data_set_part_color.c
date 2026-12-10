#include "game/screen.h"

/* [INFERENCE] Colour counterpart of func_0015e96c (display_data_set_part_alpha.c): records
 * the part's RGBA and pushes the stored colour to its text surface. */
void func_0015e998(struct DisplayData *object, int index, unsigned char red,
                   unsigned char green, unsigned char blue, unsigned char alpha)
{
    struct DisplayPart *part = object->parts[index];
    part->red = red;
    part->green = green;
    part->blue = blue;
    part->alpha = alpha;
    func_0015e3f4(part->surface, part->red, part->green, part->blue, part->alpha);
}
