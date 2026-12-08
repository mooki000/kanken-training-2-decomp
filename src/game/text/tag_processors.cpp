#define NW_RELEASE
#include "game/text_flow.h"

/* Neither the native base nor the two coordinate pairs initialize data here:
 * the static initializers only install the final vptr. Keeping these no-work
 * constructions visible also lets ARMCC discard the intermediate base vptr. */
template<> inline nw::font::TagProcessorBase<wchar_t>::TagProcessorBase() {}
template<> inline nw::font::TagProcessorBase<wchar_t>::~TagProcessorBase() {}
inline nn::math::VEC2::VEC2() {}

RichTagProcessor::RichTagProcessor() {}
RichTagProcessor::~RichTagProcessor() {}
PlainTagProcessor::PlainTagProcessor() {}
PlainTagProcessor::~PlainTagProcessor() {}
