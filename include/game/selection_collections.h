#ifndef GAME_SELECTION_COLLECTIONS_H
#define GAME_SELECTION_COLLECTIONS_H
#include "game/runtime.h"

struct ResourceEvent;

/* [INFERENCE] Allocation-backed owner names. Null initialization and the
 * actual cleanup endpoint establish ResourceEvent pointers here; these small
 * allocations are not aliases of the larger DisplayHandle or WidgetSlot. */
struct SelectionCell {
    struct ResourceEvent *object;
#ifdef __cplusplus
    SelectionCell() : object(0) {}
#endif
};
struct SelectionSet2 {
    int bits_per_word, word_count;
    unsigned masks[1];
    struct SelectionCell *cells[2];
};
struct W6HandlePanel10 {
    int bits_per_word, word_count;
    unsigned masks[2];
    struct SelectionCell *slots[10];
};
#ifdef __cplusplus
struct MaskDimensions {
    int bits_per_word, word_count;
    unsigned mask[1];
    MaskDimensions(int width) {
        bits_per_word = width;
        word_count = (width + 31) / 32;
        for (int i = 0; i < word_count; ++i)
            mask[i] = 0;
    }
};
struct PairHandle {
    ResourceEvent *object;
    unsigned reserved;
    PairHandle() : object(0) {}
};
struct ScalarHandle {
    ResourceEvent *object;
    ScalarHandle() : object(0) {}
};
struct ChoiceDisplayHandle {
    ResourceEvent *object;
    unsigned short selected;
    bool active;
    ChoiceDisplayHandle() : object(0), selected(0xffff), active(false) {}
};
template<class Handle, int Count>
struct HandleCollection : MaskDimensions {
    Handle *entries[Count];
    HandleCollection() : MaskDimensions(32) {
        for (int i = 0; i < Count; ++i)
            if (!entries[i])
                entries[i] = new (data_002232d5) Handle;
    }
};
struct PairCollection : HandleCollection<PairHandle, 10> {
#else
struct PairCollection {
    unsigned char reserved00[0x34];
#endif
    unsigned char active;
    unsigned char paused;
    unsigned char complete;
    unsigned char reserved37;
    float elapsed;
    float duration;
    int mode;
#ifdef __cplusplus
    ~PairCollection();
#endif
};

#ifdef __cplusplus
struct ScalarCollection : HandleCollection<ScalarHandle, 20> { ~ScalarCollection(); };
struct ChoiceCollection : HandleCollection<ChoiceDisplayHandle, 55> {};
typedef char assert_pair_collection_size[sizeof(struct PairCollection) == 0x44 ? 1 : -1];
extern "C" {
extern void func_00183208(struct ResourceEvent *event);
SelectionSet2 *func_001aced0(SelectionSet2 *state);
W6HandlePanel10 *func_001ad288(W6HandlePanel10 *controller);
PairCollection *func_001b6400(void);
ScalarCollection *func_001b695c(void);
void func_0016de90(struct ScalarCollection *collection, int index);
ChoiceCollection *func_001b7cf8(ChoiceCollection *collection);
}
#else
struct ScalarCollection;
struct ChoiceCollection;
extern void func_00183208(struct ResourceEvent *event);
extern struct SelectionSet2 *func_001aced0(struct SelectionSet2 *state);
extern struct W6HandlePanel10 *func_001ad288(struct W6HandlePanel10 *controller);
extern struct PairCollection *func_001b6400(void);
extern struct ScalarCollection *func_001b695c(void);
extern void func_0016de90(struct ScalarCollection *collection, int index);
extern struct ChoiceCollection *func_001b7cf8(struct ChoiceCollection *collection);
#endif

#endif
