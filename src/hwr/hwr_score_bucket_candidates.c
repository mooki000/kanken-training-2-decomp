#include "game/hwr_runtime.h"

void func_0015c734(unsigned int unused_mode, unsigned short mode)
{
    uint16_t min_x, min_y, max_x, max_y;
    unsigned short i = 0;

    (void)unused_mode;

    func_0017d67c(bss_004e071c.first_stroke, bss_004e071c.stroke_count,
                  &min_x, &min_y, &max_x, &max_y);

    for (; i < data_0024389e; ++i) {
        const struct RecognitionCandidate *cand;
        if (bss_004e001c[i] != (struct HwrCharBucket *)0xffff) {
            cand = bss_004e001c[i]->head;
            while (cand != (const struct RecognitionCandidate *)-1) {
                unsigned short tol_a, tol_b;
                const struct HwrCharBucket *bucket = bss_004e001c[i];
                const struct HwrCharBucket *owner = cand->owner;

                if (bucket != owner)
                    break;

                if (cand->strict_flag != 0) {
                    tol_a = 0;
                    tol_b = 0;
                } else {
                    tol_a = bss_004bfce0.limit_b;
                    tol_b = bss_004bfce0.limit_a;
                }

                if (cand->min_strokes <= bss_004e071c.stroke_count + tol_a &&
                    bss_004e071c.stroke_count <= cand->max_strokes + tol_b) {
                    unsigned char lo = cand->pattern->min_pts;
                    unsigned char hi = cand->pattern->max_pts;
                    if (lo <= (unsigned char)bss_004e071c.point_count &&
                        (unsigned char)bss_004e071c.point_count <= hi) {
                        unsigned int score1 = func_0017cc9c(bss_004e1e04.align,
                                                            cand->directions,
                                                            cand->direction_count,
                                                            0x7f);
                        if (score1 != 0xff &&
                            score1 < bss_004e071c.candidates->worst_score) {
                            unsigned int score2 = func_0017b5b4(cand->pattern,
                                                                bss_004e071c.first_stroke,
                                                                bss_004e071c.stroke_count,
                                                                0, 0);
                            unsigned short total = (unsigned short)(score2 + score1);
                            if (total < bss_004e071c.candidates->worst_score) {
                                func_0017b260(bss_004e071c.candidates,
                                              cand,
                                              total,
                                              bss_004e071c.first_stroke,
                                              bss_004e071c.stroke_count,
                                              0, mode);
                            }
                        }
                    }
                }
                cand = cand->next_in_bucket;
            }
        }
    }
}
