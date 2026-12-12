#ifndef GAME_MESSAGES_H
#define GAME_MESSAGES_H
#include <stdbool.h>
#include <stddef.h>
#include "game/screen.h"
#include "game/text_choices.h"
#include "game/packed_records.h"

struct MessageEntry {
    struct ResourceEvent *object;
    unsigned short *output;
    float width, spacing, x, y, animation_x, animation_y;
};
struct MessageLayout {
    struct MessageEntry *entries[3];
    float x, y;
    unsigned position;
    int texture_slot;
    /* [INFERENCE] The shared +0x78 receiver in 001b8908 reaches both the text
     * assignment family and 00177b84; the latter updates this word at +0x1c.
     * Its preceding bytes are not seven independently evidenced handle slots. */
    int activity_state;
    int lines;
    unsigned char ready;
    unsigned char reserved25[3];
    unsigned short *text;
    void *buffer;
};
struct W11TextEntry {
    int text_offset;
    unsigned reserved04;
    int attributes_offset;
    unsigned reserved0c;
};
struct W11TextResource {
    unsigned char reserved00[0x0c];
    int state;
    const struct W11TextEntry *entries;
    int count;
};

#ifdef __cplusplus
extern "C" {
#endif
/* [INFERENCE] Candidate-only one-store setter of MessageLayout::ready, inlined
 * by armlink into IdiomDictionaryScene::onInit (0x001bc5ac). */
extern void set_message_layout_ready(struct MessageLayout *layout, unsigned char ready);
extern struct W11TextResource *func_001dca5c(void);
extern int func_00177160(struct W11TextResource *state);
extern void func_001772dc(struct W11TextResource *state, int value);
extern int func_001771fc(struct W11TextResource *state, const unsigned short *text,
                         short *indices, int count, int start);
extern void func_001dcdd0(struct W11TextResource *list);
extern bool func_001dcae0(const struct W11TextResource *state);
extern const unsigned short *func_00170c00(const struct W11TextResource *resource, int index);
extern int func_001dd3a4(int category, int kind);
/* [INFERENCE] The secondary relative pointer is forwarded through the same
 * UTF-16 pointer contract as MessageLayout's existing assignment routine;
 * its author-proposed attribute semantics are not independently recovered. */
extern const unsigned short *func_001dcbd4(const struct W11TextResource *resource, int index);
extern void func_0017a43c(struct MessageLayout *layout, const wchar_t *left,
                          const wchar_t *right, int index);
extern float func_0017a424(const struct MessageLayout *layout);
extern void func_00177198(struct MessageLayout *layout, const struct W11TextResource *archive, int index);
extern void func_00177354(struct MessageLayout *layout, int character);
extern void func_001773cc(struct MessageLayout *layout, struct PackedRecordSet *list, int character);
extern void func_00177520(struct MessageLayout *layout);
extern void func_00177598(struct MessageLayout *layout, float x, float y);
extern void func_001775e0(struct MessageLayout *layout);
extern void func_0017771c(struct MessageLayout *layout, unsigned audio_id);
extern void func_001757dc(struct MessageLayout *state);
extern void func_001ad3c8(struct MessageLayout *layout, int index,
                          const wchar_t *left, const wchar_t *right);
extern void func_001ad5a8(struct MessageLayout *layout, int index);
extern void func_001ad848(struct MessageLayout *layout, int index);
/* These helpers receive the same layout object, not an unrelated handle-array
 * owner. The original forwards its first address, without a receiver cast. */
extern void func_00170dc0(struct MessageLayout *layout, int index, int enabled);
extern int func_00181aac(int selection);
extern void func_0015e780(struct BoundDisplayObject *widget, unsigned value);
extern void func_0015e824(struct BoundDisplayObject *widget, unsigned value);
extern void func_00170db4(struct MessageLayout *layout, int enabled);
extern void func_00177b84(struct MessageLayout *layout, int enabled);
extern void func_001ad6d0(struct MessageLayout *layout, int first, int second);
extern void func_001ad6ec(struct MessageLayout *layout, struct WidgetPosition position);
extern const unsigned short data_002276bc[];
#ifdef __cplusplus
}
#endif

#endif
