#include "game/input_device.h"
#include "game/sized_buffer.h"

/* Plain static helpers: the frozen middleware profile expands them (static
 * __inline gives the same bytes; no extension is used). */
static unsigned round_up(unsigned value, unsigned alignment)
{
    return (value + alignment - 1) & ~(alignment - 1);
}

/* The glyph records follow the 0x20-byte header. */
static struct DisplayGlyphRecord *glyph_records(struct ResetStateData *buffer)
{
    return (struct DisplayGlyphRecord *)(buffer + 1);
}

/* Lays out a text display buffer for count glyphs in caller-provided storage:
 * the header, count glyph records, the draw bitmap (one bit per glyph, rounded
 * up to a word) and the command words, whose capacity func_00122350 gives.
 * Written for this project. [INFERENCE] The object is the CTR-SDK font
 * library's display-string buffer; names are descriptive only.
 *
 * Source shape recorded as a qualification: the layout arithmetic reads the
 * capacity member that was just stored and only the capacity query takes the
 * parameter, and the record cursor is formed before the bitmap size. With the
 * parameter in all three places the capacity store sinks below the other
 * stores (10 rows); with the bitmap size first, 4 rows. */
struct ResetStateData *func_0011481c(struct ResetStateData *buffer, unsigned count)
{
    unsigned char *cursor;
    unsigned bitmap_bytes;

    buffer->capacity = count;
    cursor = (unsigned char *)(glyph_records(buffer) + buffer->capacity);
    buffer->draw_flags = cursor;
    bitmap_bytes = round_up(buffer->capacity, 8) / 8;
    buffer->value = 0;
    buffer->command_size = 0;
    buffer->text_color_offset = 0;
    buffer->draw_count = 0xffff;
    buffer->enabled = 0;
    cursor += round_up(bitmap_bytes, sizeof(unsigned));
    buffer->commands = (unsigned *)cursor;
    buffer->command_capacity = (unsigned)func_00122350((int)count);
    return buffer;
}
