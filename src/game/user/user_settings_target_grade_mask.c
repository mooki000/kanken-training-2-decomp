#include "game/selection.h"
#include "game/notification.h"

/* [INFERENCE] Bit `grade` of the twelve-bit mask is set when the working save's target grade
 * (the short read by func_00174470) is above it; a target grade of -1 sets all
 * twelve bits.
 * Output-shaping: the single-bit step is a helper and the bit value 1 is passed
 * down as a parameter through a second helper; the same logic written as one
 * flat body with the literal 1u compiles to 0xb8 bytes (image: 0x6c), measured
 * in this checkout. */
static unsigned int add_grade_below_target(int bit, int target, unsigned int mask,
                                           unsigned int one)
{
    if (target > bit)
        mask |= one << bit;
    return mask;
}

static unsigned int target_grade_mask(unsigned int mask, const struct SavedNotification *save,
                                      unsigned int one)
{
    int target = (short)save->payload.storage.text[0x18];
    int bit;
    if (target == -1) {
        for (bit = 0; bit < 12; ++bit)
            mask |= one << (11 - bit);
    } else {
        bit = 11;
        for (;;) {
            mask = add_grade_below_target(bit, target, mask, one);
            --bit;
            if (bit < 0)
                break;
        }
    }
    return mask;
}

unsigned func_0017418c(void)
{
    return target_grade_mask(0, &bss_00280af0, 1u);
}
