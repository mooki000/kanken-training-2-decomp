#include "game/selection_collections.h"

/* [INFERENCE] Ten-entry ChoiceDisplayHandle collection shared by the kanji and
 * idiom dictionary scenes (the getter's two callers); descriptive class
 * identity. Its destructor is the uncredited 0x001b064c (names.json D1/D2).
 * The object is 0x40 bytes (the next symbol, bss_00290cf8, is at +0x40). The
 * three trailing words carry the names of the accepted C view of the same
 * object, W11ControlScreen (game/w11_control.h: layout +0x34, active +0x38,
 * selection +0x3c; the scenes' rows pointer): func_001b03fc, called on the
 * getter's result by both callers, stores layout and clears active; the
 * accepted func_001b0600 reads active/layout and writes selection. This unit
 * reads none of them; HandleCollection's constructor leaves them as the static
 * storage's zero. */
struct DictionaryChoiceCollection : HandleCollection<ChoiceDisplayHandle, 10> {
    int layout;     /* +0x34 */
    int active;     /* +0x38 */
    int selection;  /* +0x3c */
    ~DictionaryChoiceCollection();
};
typedef char assert_dictionary_choice_collection_size[
    sizeof(DictionaryChoiceCollection) == 0x40 ? 1 : -1];

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static retains the actual C++ lifetime semantics
 * (same shape as func_001b6400 in src/checkpoint11/pair_collection.cpp). */
extern "C" DictionaryChoiceCollection *func_001aff94()
{
    static DictionaryChoiceCollection bss_00290cb8;
    return &bss_00290cb8;
}
