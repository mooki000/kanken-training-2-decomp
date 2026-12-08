#ifndef GAME_TEXT_FLOW_H
#define GAME_TEXT_FLOW_H
struct RichTagProcessor;
struct PlainTagProcessor;

#ifdef __cplusplus
#include <nn/Assert.h>
#include <GLES2/gl2extern.h>
#include <nw/font/font_WideTextWriter.h>
#include <nw/ut/ut_Rect.h>
/* [INFERENCE] Common state layout of the two wide tag processors. The
 * virtual handlers pass this receiver separately from their print context. */
struct TextFlowState : nw::font::TagProcessorBase<wchar_t> {
    /* The digit collector clears bit 0 with a word update; the positioning
     * routines test bit 1 with byte loads. Field spellings are inferred. */
    unsigned collecting_digit : 1;
    bool scaled_advance : 1;
    unsigned reserved_flags : 30;
    int remaining;
    unsigned reserved0c;
    float fixed_width, height;
    unsigned reserved18[2];
    float multiplier;
    nn::math::VEC2 origin, position;
    unsigned char reserved34[8];
    float advance_x, advance_y, line_limit;
    float resetY() const { return origin.y; }
};
/* [INFERENCE] Two distinct wide tag processors. Their vtables override
 * Process and CalcRect, preserving the native address-point order. Declaring
 * Process first keeps the undefined override as each class's key function. */
struct RichTagProcessor : TextFlowState {
    Operation Process(u16, nw::font::PrintContext<wchar_t> *);
    Operation CalcRect(nw::ut::Rect *, u16, nw::font::PrintContext<wchar_t> *);
    RichTagProcessor();
    virtual ~RichTagProcessor();
    unsigned char reserved48[0x28];
};
struct PlainTagProcessor : TextFlowState {
    Operation Process(u16, nw::font::PrintContext<wchar_t> *);
    Operation CalcRect(nw::ut::Rect *, u16, nw::font::PrintContext<wchar_t> *);
    PlainTagProcessor();
    virtual ~PlainTagProcessor();
    unsigned char reserved48[0x1c];
};
typedef char assert_tag_flow_prefix_size[sizeof(TextFlowState) == 0x48 ? 1 : -1];
typedef char assert_rich_processor_extent[sizeof(RichTagProcessor) == 0x70 ? 1 : -1];
typedef char assert_plain_processor_extent[sizeof(PlainTagProcessor) == 0x64 ? 1 : -1];
extern "C" {
float func_0017a6c8(const nw::font::CharWriter *writer);
float func_0017a690(const nw::font::WideTextWriter *writer);
unsigned char func_001af644(TextFlowState *state, unsigned short code,
                            nw::font::PrintContext<wchar_t> *context);
void func_0017a5f0(TextFlowState *state,
                  nw::font::PrintContext<wchar_t> *receiver,
                  nw::ut::Rect *bounds, float multiplier);
void func_001af59c(TextFlowState *state,
                  nw::font::PrintContext<wchar_t> *receiver,
                  nw::ut::Rect *bounds);
#endif
extern struct RichTagProcessor bss_0049daa4;
extern struct PlainTagProcessor bss_0049db14;
int func_0015ecf4(const struct RichTagProcessor *self, unsigned short *dst,
                  const unsigned short *src, float char_width, float char_step,
                  float char_height, float max_width);
int func_001af7ec(const struct PlainTagProcessor *self, unsigned short *dst,
                  const unsigned short *src, float char_width, float char_step,
                  float char_height, float max_width);
#ifdef __cplusplus
}
#endif
#endif
