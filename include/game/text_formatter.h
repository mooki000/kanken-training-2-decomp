#ifndef GAME_TEXT_FORMATTER_H
#define GAME_TEXT_FORMATTER_H

/* [INFERENCE] Text layout formatters bss_0049daa4 (rich text, func_0015ecf4)
 * and bss_0049db14 (func_001af7ec). Only the maximum line width at +0x44 is
 * evidenced: func_0017060c stores it into both objects (vstr at 0x00170684 and
 * 0x00170748) and func_00170c20 reads it from bss_0049daa4. The rest of each
 * object (next referenced symbols at +0x70 and +0x64) is not modelled; no unit
 * defines either object, and neither formatter function reads its receiver. */
struct TextFormatter {
    unsigned char reserved00[0x44];
    float max_width;                        /* +0x44 */
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct TextFormatter bss_0049daa4;
extern struct TextFormatter bss_0049db14;
/* [INFERENCE] Convert UTF-16 text into the layout tag stream and return the
 * wrapped line count (func_0015ecf4: rich text; func_001af7ec: plain text). */
int func_0015ecf4(const struct TextFormatter *self, unsigned short *dst,
                  const unsigned short *src, float char_width, float char_step,
                  float char_height, float max_width);
int func_001af7ec(const struct TextFormatter *self, unsigned short *dst,
                  const unsigned short *src, float char_width, float char_step,
                  float char_height, float max_width);
#ifdef __cplusplus
}
#endif

#endif
