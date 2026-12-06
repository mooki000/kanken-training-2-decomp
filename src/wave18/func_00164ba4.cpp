#include "game/resource_descriptors.h"

ResourceDescriptor::ResourceDescriptor(int category, int resource, const char *name)
    : kind(0)
{
    this->category = category;
    this->identifier = resource;
    this->name = name;
}
