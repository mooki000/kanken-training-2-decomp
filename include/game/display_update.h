#ifndef GAME_DISPLAY_UPDATE_H
#define GAME_DISPLAY_UPDATE_H
#include "game/functions.h"
#include "game/screen.h"
#include "game/selection_components.h"

struct W11TextResource;
struct PackedRecordSet;
struct RecordSet;
struct W11jItemController;
struct W11jVisualOwner;
struct W8DisplaySet;
struct W6HandlePanel10;
struct ScalarCollection;
struct R41169OptionalPanel;
struct SelectionSet2;
struct AnimationState;
struct Component001ad7a0;
struct W24ExtendedWidgetScreen;
struct SoundResourceCache;
struct ChoiceCollection;
struct PairCollection;
struct DisplayUpdateEntry4c {
    struct DisplayObject *object;
    unsigned char reserved04[0x48];
};
struct DisplayUpdateEntry50 {
    struct DisplayObject *object;
    unsigned char reserved04[0x4c];
};
/* The third update vector has the exact 0x6c stride and fields consumed by
 * func_001ebca0; its first argument is typed as struct DisplayUpdateManager *. */
struct DisplayUpdateManager {
    unsigned reserved00[2];
    struct DisplayUpdateEntry4c *entries4c;
    struct DisplayUpdateEntry50 *entries50;
    struct PendingDisplayUpdate *entries6c;
    unsigned reserved14[3];
    int count4c, count50, count6c;
    unsigned reserved2c[3];
    struct PackedRecordSet *component38;
    struct W11TextResource *component3c;
    struct RecordSet *component40;
    struct W11jItemController *component44;
    struct W11jVisualOwner *component48;
    struct Component001e9e7c *component4c;
    struct W8DisplaySet *component50;
    struct WidgetController *component54;
    void *component58;
    struct W6HandlePanel10 *component5c;
    struct Screen *component60;
    struct ScalarCollection *component64;
    struct R41169OptionalPanel *component68;
    struct AnimationState *component6c;
    struct Screen *component70;
    struct SelectionSet2 *component74;
    struct Component001ad7a0 *component78;
    struct W24ExtendedWidgetScreen *component7c;
    struct SoundResourceCache *component80;
    struct ChoiceCollection *component84;
    struct W19SelectionPanel *component88;
    struct PairCollection *component8c;
};
#ifdef __cplusplus
extern "C" {
#endif
extern void func_001b4310(struct AnimationState *component);
extern void func_001ad7a0(struct Component001ad7a0 *component);
extern void func_001b6098(struct W24ExtendedWidgetScreen *component);
extern void func_001b4d58(struct SoundResourceCache *component);
extern int func_001b6604(struct PairCollection *group);
extern void func_001ebb14(struct DisplayUpdateManager *manager, struct DisplayUpdateEntry4c *entry);
extern void func_001eb95c(struct DisplayUpdateManager *manager, struct DisplayUpdateEntry50 *entry);
#ifdef __cplusplus
}
#endif
#endif
