#include <stdint.h>
#include "game/hwr_runtime.h"

void func_0017b4ac(struct RecognitionList *candidates, short first, short last)
{
    short i, j;
    unsigned short pivot_score;
    const struct RecognitionCandidate *pivot_candidate;
    struct RecognitionEntry *entries = candidates->entries;
    struct RecognitionEntry tmp;

    pivot_score = entries[(first + last) / 2].score;
    pivot_candidate = entries[(first + last) / 2].candidate;
    i = first;
    j = last;

    while (i <= j) {
        while (entries[i].score < pivot_score ||
               (entries[i].score == pivot_score &&
                (uintptr_t)entries[i].candidate < (uintptr_t)pivot_candidate)) {
            i++;
        }
        while (entries[j].score > pivot_score ||
               (entries[j].score == pivot_score &&
                (uintptr_t)entries[j].candidate > (uintptr_t)pivot_candidate)) {
            j--;
        }
        if (i <= j) {
            tmp = entries[i];
            entries[i] = entries[j];
            entries[j] = tmp;
            i++;
            j--;
        }
    }
    if (first < j)
        func_0017b4ac(candidates, first, j);
    if (i < last)
        func_0017b4ac(candidates, i, last);
}
