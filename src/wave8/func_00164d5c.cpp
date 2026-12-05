#include "game/property_descriptor.h"

static __forceinline void populate_names(NameTable *table, int count, va_list args)
{
    int i;
    if (count > 0) {
        table->kind = 1;
        table->names = static_cast<const char **>(
            func_00193110(count * sizeof(*table->names), data_002232d5));
        /* ORIGINAL BUG: allocation failure is not checked before the table is filled. */
        for (i = 0; i < count; ++i)
            table->names[i] = va_arg(args, const char *);
        table->count = count;
    }
}

NameTable::NameTable(int category, int identifier, const char *name, int count, ...)
    : ResourceDescriptor(RawInit()), count(0), names(0)
{
    va_list args;
    this->category = category;
    this->identifier = identifier;
    this->name = name;
    va_start(args, count);
    populate_names(this, count, args);
    va_end(args);
}
