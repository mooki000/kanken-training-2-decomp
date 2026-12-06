#ifndef GAME_HWR_CANDIDATES_H
#define GAME_HWR_CANDIDATES_H

/* [INFERENCE] Descriptive recognition-list and template identities. */
struct W11StrokeTemplate;
struct W11StrokeCandidate {
    struct W11StrokeTemplate *entry;
    unsigned short score;
    unsigned short first_stroke;
    unsigned short stroke_count;
    unsigned short auxiliary;
};
struct W11CandidateList {
    struct W11StrokeCandidate *items;
    unsigned short capacity;
    unsigned short count;
    unsigned short threshold;
    unsigned short worst_index;
};
struct W11IndexRecord {
    unsigned char reserved00[6];
    unsigned short position;
    unsigned char reserved08[4];
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct W11CandidateList bss_004dffd0;
void func_00157500(int source_index, unsigned first, unsigned cost);
#ifdef __cplusplus
}
#endif

#endif
