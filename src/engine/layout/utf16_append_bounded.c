/* [INFERENCE] Bounded UTF-16 string append taking destination byte capacity and
 * maximum source character count (sibling of src/engine/layout/utf16_copy_bounded.c). */

static __inline unsigned utf16_capacity_from_bytes(unsigned byte_size)
{
    unsigned units = byte_size >> 1;
    return units;
}

static __inline unsigned short *utf16_advance_end(unsigned short *destination,
                                                  unsigned *out_length)
{
    unsigned short *scan = destination;
    unsigned length = 0;

    for (;;) {
        if (*scan == 0)
            break;
        ++scan;
        ++length;
    }
    *out_length = length;
    return destination + length;
}

unsigned short *func_00177bf4(unsigned short *destination, unsigned destination_bytes,
                              const unsigned short *source, unsigned max_chars)
{
    unsigned capacity = utf16_capacity_from_bytes(destination_bytes);
    unsigned length;
    unsigned short *cursor = utf16_advance_end(destination, &length);

    /* ORIGINAL BUG: destination and source are not checked for null;
     * capacity - length wraps unsigned if destination already holds more units
     * than destination_bytes / 2; and the trailing NUL write lands one unit
     * past the buffer when remaining reaches zero. */
    length = capacity - length;

    while (*source != 0 && length != 0 && max_chars != 0) {
        const unsigned short character = *source++;
        --max_chars;
        --length;
        *cursor++ = character;
    }
    *cursor = 0;
    return destination;
}
