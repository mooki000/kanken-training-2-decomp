/* [INFERENCE] Reorders one 8x8 tile of packed 24-bit pixels for APT's
 * framebuffer capture. The caller supplies the four 4x4 quadrant offsets
 * in reverse traversal order, with a spare word at offsets[0]. Both the
 * stride and these offsets are measured in words, not pixels or bytes. */
void func_0014b358(unsigned *destination, const unsigned *source,
                   unsigned stride, const unsigned *offsets)
{
    int quadrant;
    for (quadrant = 4; quadrant > 0; --quadrant) {
        const unsigned *even = source + offsets[quadrant];
        int pair;
        for (pair = 0; pair < 2; ++pair) {
            const unsigned *odd = even + stride;
            /* Four pixels per source row occupy three words. Emit the
             * left 2x2 square before the right 2x2 square. */
            *destination++ = even[0];
            *destination++ = (even[1] & 0xffffu) | (odd[0] << 16);
            *destination++ = (odd[0] >> 16) | (odd[1] << 16);
            *destination++ = (even[1] >> 16) | (even[2] << 16);
            /* Output-shaping: mask both halves of the fifth word explicitly;
             * ARMCC recognizes this as a packed halfword transfer. */
            *destination++ = ((even[2] >> 16) & 0xffffu) | (odd[1] & 0xffff0000u);
            *destination++ = odd[2];
            even += 2 * stride;
        }
    }
}
