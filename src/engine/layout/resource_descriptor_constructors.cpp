#include "game/resource_descriptors.h"

ResourceDescriptor::ResourceDescriptor()
    : kind(0), category(-1), identifier(-1), name(0)
{
}

/* The original inlines the default base constructor above (base stores precede the
 * NameTable vtable store), which ARMCC only does when that definition is in the same
 * unit; `kind` then switches the table to its named-entry mode. */
NameTable::NameTable() : count(0), names(0)
{
    kind = 1;
}
