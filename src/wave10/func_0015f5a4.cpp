#include "game/property_descriptor.h"

void ResourceDescriptor::set_identity(int category, int identifier, const char *name)
{
    this->category = category;
    this->identifier = identifier;
    this->name = name;
}
