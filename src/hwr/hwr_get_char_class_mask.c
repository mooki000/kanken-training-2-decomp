#include "game/hwr_image.h"

/* [INFERENCE] Dictionary image entry header and lookup returning the
 * character-class bitmask for a target character code in the PUX HWR library. */
struct HwrDictEntry {
    unsigned short code;
    unsigned char flags;
    unsigned char reserved03[5];
    unsigned short word_count;
};

struct HwrDictTable;

struct HwrImage {
    unsigned short count;
    unsigned char reserved02[0x22];
    const unsigned char *entries;
    unsigned char reserved28[0x08];
    struct HwrDictTable *table;
};

unsigned short func_0017b178(unsigned short code)
{
    unsigned short result = 0;
    int i;
    const unsigned char *p = data_00243854->entries;

    for (i = 0; i < (int)data_00243854->count; ++i) {
        const struct HwrDictEntry *e = (const struct HwrDictEntry *)p;
        if (e->code == code) {
            /* ORIGINAL BUG: if (e->flags & 0x7f) is 0 or > 31, shifting by bit is UB. */
            int bit = (e->flags & 0x7f) - 1;
            result = (unsigned short)(1 << bit);
        }
        p += 0x18 + (e->word_count << 2);
    }

    switch (code) {
    case 'A':
    case 'B':
    case 'E':
    case 'H':
    case 'I':
    case 'K':
    case 'M':
    case 'N':
    case 'O':
    case 'P':
    case 'T':
    case 'X':
    case 'Z':
        result |= 0x40;
        break;
    }

    return result;
}
