#ifndef GAME_SELECTION_COLLECTIONS_H
#define GAME_SELECTION_COLLECTIONS_H
#include "game/runtime.h"

struct ResourceEvent;
struct ResourceDescriptor;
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
#ifdef __cplusplus
    /* [INFERENCE] Inlined into the singleton getter func_001acc88.
     * OUTPUT-SHAPING (fable-lane3 probes, game profile): two sibling inline
     * steps, as the MaskDimensions / HandleCollection constructor pair below
     * (one flat body, a helper calling a helper, or one base class: 7 rows);
     * and the word count reduced from the width by `/ 32` (a literal 1, a
     * constant expression or sizeof merges three stores into one stm, other
     * size). */
    void reset_masks(int width)
    {
        bits_per_word = width;
        word_count = (width + 31) / 32;
        for (int i = 0; i < word_count; ++i)
            masks[i] = 0;
    }
    void allocate_cells()
    {
        for (int i = 0; i < 2; ++i)
            if (!cells[i])
                cells[i] = new (data_002232d5) SelectionCell;
    }
    SelectionSet2()
    {
        reset_masks(32);
        allocate_cells();
    }
    /* 0x001aced0: registered for the function-local static of func_001acc88. */
    ~SelectionSet2();
#endif
};
struct W6HandlePanel10 {
    int bits_per_word, word_count;
    unsigned masks[2];
    struct SelectionCell *slots[10];
#ifdef __cplusplus
    /* [INFERENCE] Inlined into the singleton getter func_001acf28; the image
     * stores 32 bits per word and two words.
     * OUTPUT-SHAPING (fable-lane3 probes, game profile): a constant word count
     * with the slot loop in the constructor body; a count derived from the
     * width (10-11 rows) or the slot loop in a second helper (other size)
     * does not reproduce the stores. */
    void reset_masks(int width)
    {
        bits_per_word = width;
        word_count = 2;
        for (int i = 0; i < word_count; ++i)
            masks[i] = 0;
    }
    W6HandlePanel10()
    {
        reset_masks(32);
        for (int i = 0; i < 10; ++i)
            if (!slots[i])
                slots[i] = new (data_002232d5) SelectionCell;
    }
    /* 0x001ad288: registered for the function-local static of func_001acf28. */
    ~W6HandlePanel10();
#endif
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
    int active;  /* +4: tested by the exam action and visibility paths. */
#ifdef __cplusplus
    PairHandle() : object(0) {}
#endif
};
/* [INFERENCE] The exam icon singleton allocates three eight-byte handles. */
struct ExamResultIconSlots {
    struct PairHandle *slots[3];
#ifdef __cplusplus
    inline ExamResultIconSlots();       /* [INFERENCE] inlined into the singleton getter func_001c0ec0 */
    ~ExamResultIconSlots();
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
/* [INFERENCE] ScreenResourceManager::optional_panel (+0x68): the function-local
 * static bss_00246710 of func_001b44fc (0x38 bytes; the next symbol is
 * bss_00246748). The getter builds the 32-bit mask dimensions and ten 4-byte
 * handles with a null object. +0x34 holds the descriptor table chosen by
 * func_001721e4 (bss_00246790 or bss_0024680c; str at 0x00172268) and read by
 * func_001b45ac (0x001b4660, 0x001b46a4) and func_001b4730 (0x001b47d4).
 * C units keep the incomplete type. */
struct R41169OptionalPanel : HandleCollection<ScalarHandle, 10> {
    struct ResourceDescriptor **descriptors;    /* +0x34 */
    ~R41169OptionalPanel();
};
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
#ifdef __cplusplus
    /* 0x001b7cf8: registered for the function-local static of func_001b7360. */
    ~ChoiceCollection();
#endif
};
#ifdef __cplusplus
typedef char assert_pair_collection_size[sizeof(struct PairCollection) == 0x44 ? 1 : -1];
typedef char assert_choice_handle_size[sizeof(struct ChoiceDisplayHandle) == 0x08 ? 1 : -1];
typedef char assert_choice_collection_size[sizeof(struct ChoiceCollection) == 0x1e8 ? 1 : -1];
typedef char assert_optional_panel_size[sizeof(struct R41169OptionalPanel) == 0x38 ? 1 : -1];
extern "C" {
#endif
extern int func_001c0e7c(const struct ExamResultIconSlots *icons, int index);
extern void func_00173dac(struct ExamResultIconSlots *icons, int index, int active);
/* [INFERENCE] Shows and places one of the three result icons: the body rejects
 * index >= 3, reads icons->slots[index] and its object, and takes a mode word
 * and two float coordinates. Not yet credited. */
extern void func_00173160(struct ExamResultIconSlots *icons, int index, int mode, float x, float y);
extern void func_001c1068(struct ExamResultIconSlots *icons);
extern void func_00183208(struct ResourceEvent *event);
extern struct PairCollection *func_001b6400(void);
extern struct ScalarCollection *func_001b695c(void);
extern void func_0016de90(struct ScalarCollection *collection, int index);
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
