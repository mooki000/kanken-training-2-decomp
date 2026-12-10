#define NW_RELEASE
#include "game/text_flow.h"

/* Neither the native base nor the two coordinate pairs initialize data here:
 * the static initializers only install the final vptr. The empty inline
 * TagProcessorBase constructor/destructor and the no-work VEC2 constructor in
 * the shared headers let ARMCC discard the intermediate base vptr store. */
RichTagProcessor::RichTagProcessor() {}
RichTagProcessor::~RichTagProcessor() {}
PlainTagProcessor::PlainTagProcessor() {}
PlainTagProcessor::~PlainTagProcessor() {}
