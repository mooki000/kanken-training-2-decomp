#include "game/property_text.h"

struct ItemCodeInfo {
    unsigned int id;
    char code[32];
};

struct ItemNode {
    unsigned char pad00[0x10];
    const unsigned int *ids;
    unsigned int id_count;
    const AttributeMapping *entries;
    unsigned int entry_count;
};

struct ItemNodeRef {
    const ItemNode *node;
};

namespace {

struct ItemLookup {
    explicit ItemLookup(const ItemNode *n) : node(n) {}
    const ItemNode *node;
    const char *find(const char *name) const
    {
        unsigned int count = node->entry_count;
        for (unsigned int i = 0; count > i; ++i)
            if (func_0018f860(node->entries[i].name, name, 0x40) == 0)
                return node->entries[i].value;
        return 0;
    }
};

static ItemCodeInfo read_item_code(const ItemNode *node)
{
    ItemCodeInfo result = {0, {0}};
    if (node->id_count != 0) {
        result.id = node->ids[0];
        const char *text = ItemLookup(node).find("sys.ItemCode");
        /* ORIGINAL BUG: passes text to func_0018f7f4 without checking for NULL
         * if "sys.ItemCode" is absent from node->entries. */
        func_0018f7f4(result.code, text, sizeof(result.code));
        result.code[sizeof(result.code) - 1] = '\0';
    }
    return result;
}

} // namespace

extern "C" ItemCodeInfo func_00117bb4(const ItemNodeRef *ref)
{
    return read_item_code(ref->node);
}
