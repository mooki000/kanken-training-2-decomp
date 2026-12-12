/* Project-written. LayoutDescriptor's twelve-argument constructor
 * (0x00164b14), called by the descriptor table initializers (for example
 * src/game/common/descriptors_windows.cpp): stores the category, the
 * resource, four options and six coordinates; the first word is left as it
 * is. [INFERENCE] role names follow include/game/resource_descriptors.h. */
#include "game/resource_descriptors.h"

LayoutDescriptor::LayoutDescriptor(int category, int resource, int option0, int option1, int option2, int option3,
                                   float x0, float x1, float x2, float x3, float x4, float x5)
{
    this->category = category;
    this->resource = resource;
    options[0] = option0;
    options[1] = option1;
    options[2] = option2;
    options[3] = option3;
    coordinates[0] = x0;
    coordinates[1] = x1;
    coordinates[2] = x2;
    coordinates[3] = x3;
    coordinates[4] = x4;
    coordinates[5] = x5;
}
