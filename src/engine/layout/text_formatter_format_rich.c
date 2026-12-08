#include "game/runtime.h"
#include "game/text_flow.h"

/* [INFERENCE] The receiver (bss_0049daa4, passed by func_0017060c and
 * func_00170c20) is not read by this formatter. */

struct CharSubstitute {
    unsigned short from;
    unsigned short to;
};

/* [INFERENCE] Zero-terminated character substitution table (from, to). */
extern const struct CharSubstitute data_002182cc[44];

static void write_digits(unsigned short *dst, float w, float h)
{
    dst[1] = (unsigned short)w / 10 + 1;
    dst[2] = (unsigned short)w % 10 + 1;
    dst[3] = (unsigned short)h / 10 + 1;
    dst[4] = (unsigned short)h % 10 + 1;
}
/* Factoring this update and dispatching on src[in_idx] rather than a cached
 * character retain the two matching register lifetimes. */
static void advance_line(float *line_x, int *lines, float step, float max_w)
{
    *line_x += step;
    if (*line_x > max_w) {
        *line_x = 0.0f;
        (*lines)++;
    }
}
/* [INFERENCE] Converts UTF-16 rich text into the layout tag stream: a size header
 * (two digits each for width and height), line-break, colour (C + two letters),
 * L/H/N markers, punctuation spacing and substituted characters, while counting
 * wrapped lines against max_width. Returns the line count. */
int func_0015ecf4(const struct RichTagProcessor *self, unsigned short *dst,
                  const unsigned short *src, float char_width,
                  float char_step, float char_height, float max_width)
{
    int in_idx = 0;
    int out_idx;
    float line_x;
    int lines = 0;
    unsigned short ch;

    (void)self;
    line_x = 0.0f;
    if (max_width <= 0.0f)
        max_width = 240.0f;
    dst[0] = 1;
    out_idx = 5;
    if (char_width == 0.0f)
        char_width = 33.0f;

    write_digits(dst, char_width, char_height);

    while (1) {
        if (src[in_idx] == 0)
            break;
        ch = src[in_idx];
        switch (src[in_idx]) {
        case 0x000a:
            dst[out_idx++] = 4;
            line_x = 0.0f;
            lines++;
            break;
        case 0x0043: {
            unsigned short c1 = src[++in_idx];
            unsigned short c2 = src[++in_idx];
            int code = 0x10;
            if (c1 == 'R') {
                if (c2 == 'D')
                    code = 0x0c;
                else if (c2 == 'H')
                    code = 0x13;
            } else if (c1 == 'G') {
                if (c2 == 'R')
                    code = 0x0d;
            } else if (c1 == 'B') {
                if (c2 == 'L')
                    code = 0x0e;
                else if (c2 == 'H')
                    code = 0x12;
            }
            dst[out_idx++] = (unsigned short)code;
            break;
        }
        case 0x004c:
            dst[out_idx++] = 0x0f;
            dst[out_idx++] = 3;
            break;
        case 0x0048:
            dst[out_idx++] = 5;
            dst[out_idx++] = 3;
            break;
        case 0x004e:
            dst[out_idx++] = 3;
            break;
        case 0x3001:
        case 0x3002:
            line_x += char_step;
            if (line_x > max_width) {
                line_x = 0.0f;
                lines++;
            }
            dst[out_idx++] = 0x11;
            dst[out_idx++] = src[in_idx];
            dst[out_idx++] = 3;
            break;
        default: {
            struct CharSubstitute table[44];
            int j;
            unsigned short out_ch;

            advance_line(&line_x, &lines, char_step, max_width);
            func_00192720(table, data_002182cc, sizeof(table));
            out_ch = ch;
            j = 0;
            while (1) {
                if (table[j].from == 0)
                    break;
                if (table[j].from == out_ch) {
                    out_ch = table[j].to;
                    break;
                }
                j++;
            }
            if (out_ch == 6) {
                line_x -= char_step * 0.5f;
                dst[out_idx++] = 0x3000;
                dst[out_idx++] = 7;
            } else {
                dst[out_idx++] = out_ch;
                dst[out_idx++] = 3;
            }
            break;
        }
        }
        in_idx++;
        if (ch != 0x000a && line_x == 0.0f && src[in_idx] == 0x000a)
            in_idx++;
    }

    dst[out_idx++] = 2;
    dst[out_idx] = 0;
    return lines + 1;
}
