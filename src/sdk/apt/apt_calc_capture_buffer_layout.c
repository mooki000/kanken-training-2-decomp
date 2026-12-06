#include "game/framebuffer.h"

static unsigned format_bytes_per_pixel(unsigned format)
{
    unsigned bpp = 0;
    switch (format) {
    case 0:
        bpp = 4;
        break;
    case 1:
        bpp = 3;
        break;
    case 2:
    case 3:
    case 4:
        bpp = 2;
        break;
    }
    return bpp;
}

static unsigned clamped_bpp(unsigned bpp)
{
    return bpp > 3u ? 3u : bpp;
}

void func_00142e70(struct DisplayMemoryLayout *layout)
{
    unsigned offset;
    unsigned upper_bpp;
    unsigned lower_bpp;

    upper_bpp = clamped_bpp(format_bytes_per_pixel(layout->upper_format));
    layout->reserved18 = 0;
    layout->reserved14 = 0;
    offset = upper_bpp * 0x14000u;

    lower_bpp = format_bytes_per_pixel(layout->lower_format);
    layout->right_offset = offset;
    layout->left_offset = offset;
    offset += clamped_bpp(lower_bpp) * 0x19000u;

    if (layout->stereo != 0) {
        unsigned right_bpp = format_bytes_per_pixel(layout->lower_format);
        layout->right_offset = offset;
        offset += clamped_bpp(right_bpp) * 0x19000u;
        lower_bpp = right_bpp;
    }

    layout->size = offset + clamped_bpp(lower_bpp) * 0x7000u;
}
