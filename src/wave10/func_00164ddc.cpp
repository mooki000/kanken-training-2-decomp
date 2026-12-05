#include "game/property_descriptor.h"

FloatPropertyDescriptor::FloatPropertyDescriptor(int category, int identifier, const char *name,
                                                 float x, float y, float z, int count, ...)
    : NameTable()
{
    va_list arguments;
    set_identity(category, identifier, name);
    va_start(arguments, count);
    func_001b7d50(this, count, arguments);
    this->x = x;
    this->y = y;
    this->z = z;
    va_end(arguments);
}
