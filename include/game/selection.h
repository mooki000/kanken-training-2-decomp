#ifndef GAME_SELECTION_H
#define GAME_SELECTION_H

struct CategoryPattern;
struct Screen;
struct SelectionSet2;
struct W8DisplaySet;
struct R41169OptionalPanel;
struct ExamScene;
struct MyKankenScene;
struct TrainingScene;
struct AbilityDetourScene;
struct ParameterValue;
struct ScalarCollection;

#include "game/category_pattern.h"
#include "game/list_controller.h"
#include "game/w11_control.h"
#include "game/runtime.h"

#include <stdint.h>

/* Selection state at 0x0028c1f0; accessed selections are signed halfwords. */
struct SelectionState {
    unsigned char reserved00[0x4c];
    short selection4c;
    short previous;                     /* 0x4e; also queried as limit kind */
    short category;                     /* 0x50 */
    short selection;
    short mode;
    unsigned char reserved56[2];
    short attempts;
    short successes;
};

struct W6CategoryItem { int kind; short values[2][2]; };

struct W6Category {
    short identifier, group_count, count, value;
    struct CategoryPattern patterns[9];
    unsigned char reserved62[2];
    struct W6CategoryItem items[12];
};

/* [INFERENCE] Allocation and replacement use an eight-byte selector reference,
 * distinct from the four-byte generic DisplayHandle. */
struct SelectorReference {
    struct ResourceEvent *object;
    unsigned reserved04;
#ifdef __cplusplus
    /* [INFERENCE] The selector constructor clears only the event pointer. */
    SelectorReference() : object(0) {}
#endif
};
struct W6Selector {
    /* [INFERENCE] Mask prefix written by the constructor inlined into
     * func_001af370: 32 bits per word and five mask words, all cleared. */
    int bits_per_word;                              /* +0x00 */
    int word_count;                                 /* +0x04 */
    unsigned masks[5];                              /* +0x08 */
    struct SelectorReference *handle;               /* +0x1c */
    const struct NameTable *const *resources;       /* +0x20 */
#ifdef __cplusplus
    /* OUTPUT-SHAPING (fable-lane3 probes, game profile): the word count is
     * written as mask bits over the stored width; a plain constant 5 or a
     * parameter-only expression puts the loop zero in another register
     * (2-5 rows). */
    void reset_masks(int width)
    {
        bits_per_word = width;
        word_count = sizeof(masks) * 8 / bits_per_word;
        for (int i = 0; i < word_count; ++i)
            masks[i] = 0;
    }
    W6Selector()
    {
        reset_masks(32);
        if (!handle)
            handle = new (data_002232d5) SelectorReference;
        resources = 0;
    }
    /* 0x001af554: registered for the function-local static of func_001af370. */
    ~W6Selector();
#endif
};
struct W6HandlePanel10;

struct GlyphRecord {
    unsigned reserved00[7];
    unsigned char reserved1c;
    signed char kind;
    unsigned char reserved1e[6];
};

struct RecordSet {
    int state;
    int resource_index;
    const struct GlyphRecord *records;
};

struct MetadataHeader {
    short year;
    short identifier;
    short width;
    short height;
};

struct MetadataEntry {
    const struct MetadataHeader *header;
    uintptr_t resource;
    int index;
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct SelectionState bss_0028c1f0;
extern struct W6Category bss_00290120[];
extern const struct MetadataEntry data_0023fce4[];
/* Exam archive-entry lookup (src/game/exam/exam_metadata_queries.c): the
 * data_0023fce4 index of (identifier, year), -1 when absent. */
extern int func_00168670(int identifier, int year);
extern int func_001678c0(const struct RecordSet *set, int index);
extern int func_001698f4(int identifier, int year);
extern int func_00169920(int group, int index, int value);
extern int func_001718ec(struct MyKankenScene *screen);
extern int func_00171c7c(struct TrainingScene *screen);
extern int func_00171c58(int category, int item);
extern int func_00171d24(int category);
extern int func_00174160(const struct W6ListController *controller, int list, int item);
extern void func_00174210(struct W6Selector *selector, int resource);
extern void func_001780c4(struct W6ListController *controller, int list, int item, int enabled);
extern int func_00178144(void);
extern void func_00178e98(struct W6ListController *controller, int index);
extern int func_00178f84(struct W6ListController *controller, int index);
extern void func_00179068(struct W6ListController *control, int index, int enabled);
extern void func_00177b28(struct W6ListController *control, int enabled);
extern void func_00175a5c(struct W6ListController *owner, int index,
                          float x, float y, float width, float height);
extern void func_00179e40(struct W6ListController *owner, int index,
                          float x, float y, float width, float height);
extern void func_0016f930(const struct W6ListController *owner, int index);
extern void func_00175a90(struct W6ListController *owner, int index, int active);
extern void func_00179d48(struct W6ListController *owner, int panel_index, int element_index, int enabled);
extern int func_00179148(void);
extern int func_001795bc(void);
extern void func_001e8934(struct W6ListController *controller, int index);
extern void func_001e89e8(struct W6ListController *controller, int group_index, int item_index, int label, int mode);
extern void func_001e96b4(struct W6ListController *controller, int index);
extern void func_001e9944(struct W6ListController *controller);
extern void func_001e9950(struct W6ListController *controller);
extern void func_00179600(struct W6ListController *controller, int index, int active);
extern void func_001e9818(struct W6ListController *controller, int index, int first, int second);
extern void func_001e981c(struct W6ListController *controller, int group_index, int index, int value);
extern void func_00173d8c(struct W6HandlePanel10 *panel, int resource);
extern void func_0016f888(struct W6HandlePanel10 *panel);
extern struct ParameterValue *func_00172988(struct ParameterValue *parameter);
extern struct ParameterValue *func_0017280c(struct ParameterValue *parameter);
extern struct ParameterValue *func_001725e8(struct ParameterValue *parameter);
extern void func_00172818(struct W6Selector *target, struct ParameterValue *const *parameters);
extern void func_001725f4(struct W6HandlePanel10 *target, struct ParameterValue *const *parameters);
extern void func_0017245c(struct ScalarCollection *target, struct ParameterValue *const *parameters);
extern void func_00190b1c(int category, int kind, int x, int y, int width, int height);
extern void func_00190c1c(int category, int kind, int count, ...);
extern void func_00190d0c(int category, int count, ...);
extern void func_00190d68(int category, int count, ...);
extern void func_00181b58(unsigned short screen);
extern int func_001674e4(int category, int kind, int mode);
extern int func_00167590(int category, int member);
extern int func_001dd44c(int category, int kind, int mode);
extern int func_001dd61c(int category);
extern void func_00190dc0(int category);
extern int func_00171bf0(int category, int kind);
extern void func_00173350(int sound);
extern void func_00173408(struct SelectionSet2 *panel, int state);
extern int func_00173608(void);
extern int func_00172994(int channel);
extern void func_00173630(struct W6ListController *controller, int list, int resource);
extern void func_0017365c(struct W6ListController *controller, int list, int resource,
                          unsigned preserve, int source_list, int select);
extern void func_00173e48(struct SelectionSet2 *panel, int active);
extern void func_00173ef4(struct R41169OptionalPanel *panel);
extern int func_00174444(void);
extern int func_00174470(void);
/* [INFERENCE] Not yet credited: a twelve-bit category mask from the working
 * save (g_active_user_save): the bits below its short at +0x38, all twelve
 * when that short is -1. Takes no argument. */
extern unsigned func_0017418c(void);
extern void func_0017a034(struct W11jVisualOwner *owner, int index, int value);
struct R41169OptionalPanel;
extern void func_001b472c(struct R41169OptionalPanel *panel, int index);
extern void func_001b4730(struct R41169OptionalPanel *panel, int index);
extern int func_001dc150(void);
extern int func_001dc160(void);
extern void func_00171a98(struct TrainingScene *screen, int use_active);
extern void func_001a78a4(struct MyKankenScene *screen, int use_active);
extern void func_001a2a78(struct TrainingScene *screen, int from_list);
extern void func_001a7494(struct MyKankenScene *screen, int from_list);
extern void func_00163488(struct ExamScene *screen, int from_list);
extern void func_001a00f8(struct ExamScene *screen);
/* [INFERENCE] Not yet credited; the body reads only the scene argument. */
extern void func_001642ec(struct ExamScene *screen);
extern void func_001732b4(struct ExamScene *state);
extern void func_0016c55c(struct AbilityDetourScene *state);
extern void func_001bdb70(struct AbilityDetourScene *state);
extern void func_001bda14(struct AbilityDetourScene *state);
extern void func_001bd9f0(struct AbilityDetourScene *state);
extern void func_00173068(int category);
extern void func_00173058(int selection);
extern void func_00172fdc(int previous);
extern void func_00172f38(struct RecordSet *records);
extern bool func_00172f28(const struct RecordSet *records);
extern void func_00172e60(struct RecordSet *records);
extern void func_001dc204(int mode);
extern int func_00175838(void);
extern void func_001dc580(int index, int *year, int *month, int *day);
extern int func_001dc318(int index);
extern void func_001db964(int group, int index, unsigned *value, float *x, float *y);
extern void func_0015d6bc(int question);
extern void func_0015e260(void);
extern int func_001682b4(void);
extern void func_0015d770(void);
#ifdef __cplusplus
}
#endif

#endif
