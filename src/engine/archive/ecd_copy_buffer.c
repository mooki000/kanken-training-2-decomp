#include "game/exp_heap.h"
#include "game/runtime.h"

/* [INFERENCE] Synchronous ECD decode/copy helper (EcdCopyWorker_EnqueueCopy
 * in config/names.json). Copies raw bytes or decodes an 'ECD'-prefixed payload
 * into destination, decompressing via func_00192c20 into either a temporary
 * heap buffer (use_temp_buffer != 0) or bss_002d4270.buffer. */
static void copy_ecd_bytes(unsigned char *destination, const unsigned char *source,
                           int size, int use_temp_buffer)
{
    unsigned char *temp = 0;
    const unsigned char *read_ptr;
    int i;

    /* ORIGINAL BUG: destination and source are not null-checked, source header
     * bytes [0..15] are read without checking size >= 16, and decoded header
     * length is copied without checking destination capacity. */
    if (source[0] == 'E' && source[1] == 'C' && source[2] == 'D') {
        const unsigned char *header = source;
        size = (header[13] << 16) + (header[14] << 8) + header[15];
        if (source[3] == 0) {
            read_ptr = source + 16;
        } else if (use_temp_buffer != 0) {
            /* ORIGINAL BUG: func_0019d798 return is not checked for NULL
             * before passing to func_00192c20 and reading from temp. */
            temp = (unsigned char *)func_0019d798(1, 4, (unsigned int)size);
            func_00192c20(source, temp);
            read_ptr = temp;
        } else {
            /* ORIGINAL BUG: bss_002d4270.buffer is not checked for NULL before
             * decompressing into it and reading back. */
            func_00192c20(source, bss_002d4270.buffer);
            read_ptr = bss_002d4270.buffer;
        }
    } else {
        read_ptr = source;
    }

    for (i = 0; i < size; ++i) {
        destination[i] = read_ptr[i];
    }

    if (temp != 0) {
        func_0019dc20(temp);
    }
}

void func_00111114(void *destination, const void *source,
                   unsigned size, int use_temp_buffer)
{
    copy_ecd_bytes((unsigned char *)destination, (const unsigned char *)source,
                   (int)size, use_temp_buffer);
}
