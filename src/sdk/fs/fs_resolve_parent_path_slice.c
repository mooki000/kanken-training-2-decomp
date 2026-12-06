#include "game/rom_filesystem.h"

unsigned func_001c5424(struct PathSlice *output, const struct PathSlice *component,
                       const unsigned short *root)
{
    struct PathSlice slice = *component;
    /* ORIGINAL BUG: zero-length slice wraps (unsigned)slice.length - 1u. */
    const unsigned short *end = slice.text + ((unsigned)slice.length - 1u);
    int skip = 1;

    if (slice.length == 2 && slice.text[0] == '.' && slice.text[1] == '.')
        skip = 2;

    if (slice.text > root) {
        const unsigned short *cursor = slice.text - 1;
        int seg_len = 0;

        while (cursor >= root) {
            if (*cursor == '/') {
                if (seg_len == 1) {
                    if (cursor[1] == '.')
                        skip += 1;
                } else if (seg_len == 2) {
                    if (cursor[1] == '.' && cursor[2] == '.')
                        skip += 2;
                }
                if (skip == 0) {
                    slice.text = cursor + 1;
                    goto done;
                }
                /* ORIGINAL BUG: `*--cursor` does not check `cursor > root`, so even a
                 * single leading '/' (e.g. "/a" with cursor == root) reads `root[-1]` and
                 * continues rewinding before `root`; the loop-bottom `--cursor` can likewise
                 * form a pointer before `root` ([INFERENCE] gameplay reachability unproved). */
                while (*--cursor == '/') {
                }
                end = cursor;
                seg_len = 0;
                --skip;
            }
            --cursor;
            ++seg_len;
        }
        if (skip != 0)
            return 0xe0e046c9u;
    done:
        if (cursor == root)
            slice.text = root + 1;
    }

    if (root >= end) {
        output->length = 0;
        output->text = root;
    } else {
        output->length = (int)(end - slice.text) + 1;
        output->text = slice.text;
    }
    return 0;
}
