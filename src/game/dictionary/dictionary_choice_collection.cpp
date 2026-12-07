#include "game/selection_collections.h"

/* [INFERENCE] Ten-entry ChoiceDisplayHandle collection shared by the kanji and
 * idiom dictionary scenes (the getter's two callers); descriptive class
 * identity. Its destructor is the uncredited 0x001b064c (names.json D1/D2). */
struct DictionaryChoiceCollection : HandleCollection<ChoiceDisplayHandle, 10> {
    ~DictionaryChoiceCollection();
};

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static retains the actual C++ lifetime semantics
 * (same shape as func_001b6400 in src/checkpoint11/pair_collection.cpp). */
extern "C" DictionaryChoiceCollection *func_001aff94()
{
    static DictionaryChoiceCollection bss_00290cb8;
    return &bss_00290cb8;
}
