#include "game/hwr_runtime.h"

/* [INFERENCE] Recursive radical-tree stroke partition evaluator for PUX HWR 2.0.1.
 * Leaf-list presence uses the original (const struct RecognitionCandidate *)-1
 * sentinel convention. */
unsigned short func_0017d214(const struct HwrCharBucket *node,
                             unsigned short first_stroke,
                             unsigned short stroke_count)
{
    unsigned short best = 0x7f;
    unsigned short s1, s2, score;
    unsigned int geom;
    const struct HwrCharBucket *left;
    const struct HwrCharBucket *right;
    unsigned short k;

    /* ORIGINAL BUG: node, node->left, node->right, and data_0024385c are not
     * null-checked, and first_stroke + k is not bounds-checked against
     * HwrWorkspace.offsets or bss_004dffdc. */
    if (stroke_count >= 2 && node->split_flags != 0) {
        left = node->left;
        right = node->right;

        for (k = 1; k < stroke_count; ++k) {
            if (data_0024385c->offsets[first_stroke + k - 1] ==
                data_0024385c->offsets[first_stroke + k])
                continue;

            if ((bss_004dffdc[first_stroke + k] & node->split_flags) &&
                left->min_strokes <= k &&
                right->min_strokes <= stroke_count - k &&
                left->max_strokes >= k &&
                right->max_strokes >= stroke_count - k) {
                geom = func_001576d4(node, first_stroke, k,
                                     (unsigned short)(first_stroke + k),
                                     (unsigned short)(stroke_count - k));
                if (first_stroke == 0) {
                    data_00243838 = 0x20;
                    s2 = func_0017d214(left, first_stroke, k);
                    data_00243838 = 0x0a;
                    if (s2 != 0x7f) {
                        s1 = func_0017d214(right, k, (unsigned short)(stroke_count - k));
                        score = (unsigned short)((s1 + s2) >> 1);
                        if (geom == 0)
                            score += 10;
                        if (score < best)
                            best = score;
                    }
                } else if (stroke_count - k > k) {
                    s2 = func_0017d214(left, first_stroke, k);
                    if (s2 != 0x7f) {
                        s1 = func_0017d214(right, (unsigned short)(first_stroke + k),
                                           (unsigned short)(stroke_count - k));
                        if (s1 != 0x7f) {
                            score = (unsigned short)((s1 + s2) >> 1);
                            if (geom == 0)
                                score += 10;
                            if (score < best)
                                best = score;
                        }
                    }
                } else {
                    s1 = func_0017d214(right, (unsigned short)(first_stroke + k),
                                       (unsigned short)(stroke_count - k));
                    if (s1 != 0x7f) {
                        s2 = func_0017d214(left, first_stroke, k);
                        if (s2 != 0x7f) {
                            score = (unsigned short)((s1 + s2) >> 1);
                            if (geom == 0)
                                score += 10;
                            if (score < best)
                                best = score;
                        }
                    }
                }
            }

            if (node->split_flags == 0x7e &&
                (bss_004dffdc[first_stroke + k] & 0x7e) &&
                left->min_strokes <= stroke_count - k &&
                right->min_strokes <= k &&
                left->max_strokes >= stroke_count - k &&
                right->max_strokes >= k) {
                geom = func_001576d4(node, (unsigned short)(first_stroke + k),
                                     (unsigned short)(stroke_count - k),
                                     first_stroke, k);
                if (first_stroke == 0) {
                    data_00243838 = 0x20;
                    s1 = func_0017d214(right, first_stroke, k);
                    data_00243838 = 0x0a;
                    if (s1 != 0x7f) {
                        s2 = func_0017d214(left, k, (unsigned short)(stroke_count - k));
                        score = (unsigned short)((s1 + s2) >> 1);
                        if (geom == 0)
                            score += 10;
                        if (score < best)
                            best = score;
                    }
                } else if (stroke_count - k > k) {
                    s2 = func_0017d214(right, first_stroke, k);
                    if (s2 != 0x7f) {
                        s1 = func_0017d214(left, (unsigned short)(first_stroke + k),
                                           (unsigned short)(stroke_count - k));
                        if (s1 != 0x7f) {
                            score = (unsigned short)((s1 + s2) >> 1);
                            if (geom == 0)
                                score += 10;
                            if (score < best)
                                best = score;
                        }
                    }
                } else {
                    s2 = func_0017d214(left, (unsigned short)(first_stroke + k),
                                       (unsigned short)(stroke_count - k));
                    if (s2 != 0x7f) {
                        s1 = func_0017d214(right, first_stroke, k);
                        if (s1 != 0x7f) {
                            score = (unsigned short)((s1 + s2) >> 1);
                            if (geom == 0)
                                score += 10;
                            if (score < best)
                                best = score;
                        }
                    }
                }
            }
        }
    }

    if (node->head != (const struct RecognitionCandidate *)-1) {
        best = func_001580f4(node->head, first_stroke, stroke_count, best);
    }
    return best;
}
