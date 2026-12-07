#ifndef GAME_SELECTION_COLLECTIONS_H
#define GAME_SELECTION_COLLECTIONS_H
#include "game/runtime.h"

struct ResourceEvent;
struct NameTable;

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
struct ChoiceDisplayHandle {
    struct ResourceEvent *object;
    short selected;
    unsigned char active;
    unsigned char reserved07;
#ifdef __cplusplus
    ChoiceDisplayHandle() : object(0), selected(-1), active(0) {}
    void set_active(int enabled);
#endif
};
struct PairHandle {
    struct ResourceEvent *object;
    unsigned reserved;
#ifdef __cplusplus
    PairHandle() : object(0) {}
#endif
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
struct ScalarHandle {
    ResourceEvent *object;
    ScalarHandle() : object(0) {}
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
    int bits_per_word, word_count;
    unsigned mask[1];
    struct PairHandle *entries[10];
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
struct ChoiceCollection : HandleCollection<ChoiceDisplayHandle, 55> {
#else
struct ScalarCollection;
struct ChoiceCollection {
    int bits_per_word, word_count;
    unsigned mask[1];
    struct ChoiceDisplayHandle *entries[55];
#endif
    int selected;                           /* 0x0e8 */
    int count;                              /* 0x0ec */
    int mode;                               /* 0x0f0 */
    unsigned char reservedf4[0xf0];
    const struct NameTable *const *labels;  /* 0x1e4 */
};
#ifdef __cplusplus
typedef char assert_pair_collection_size[sizeof(struct PairCollection) == 0x44 ? 1 : -1];
typedef char assert_choice_handle_size[sizeof(struct ChoiceDisplayHandle) == 0x08 ? 1 : -1];
typedef char assert_choice_collection_size[sizeof(struct ChoiceCollection) == 0x1e8 ? 1 : -1];
extern "C" {
#endif
extern void func_00183208(struct ResourceEvent *event);
extern struct SelectionSet2 *func_001aced0(struct SelectionSet2 *state);
extern struct W6HandlePanel10 *func_001ad288(struct W6HandlePanel10 *controller);
extern struct PairCollection *func_001b6400(void);
extern struct ScalarCollection *func_001b695c(void);
extern void func_0016de90(struct ScalarCollection *collection, int index);
extern struct ChoiceCollection *func_001b7cf8(struct ChoiceCollection *collection);
extern void func_0016e1d0(struct ChoiceCollection *screen, int index, int enabled);
extern void func_001b7c9c(struct ChoiceCollection *screen, int index, int value,
                          const struct NameTable *const *labels);
extern void func_001b7424(struct ChoiceCollection *screen, int selected);
extern void func_001b7598(struct ChoiceCollection *screen);
extern void func_001b7530(struct ChoiceCollection *screen, int enabled, int first, int second);
extern void func_0017a164(struct ChoiceCollection *screen, int state);
extern void func_0016e1c8(struct ChoiceCollection *screen, int index, int enabled);
extern void func_001762ac(struct ChoiceCollection *screen, int mode);
#ifdef __cplusplus
}
#endif

#endif
