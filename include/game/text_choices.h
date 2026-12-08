#ifndef GAME_TEXT_CHOICES_H
#define GAME_TEXT_CHOICES_H

#include <stddef.h>
#include "game/runtime.h"

struct L041PromptTable;

/* [INFERENCE] Counted, owned UTF-16 choices; the constructor and both indexed
 * consumers share the skipped count word and the twelve entry slots. */
struct TextChoices {
    int count;
    unsigned short *entries[12];
#ifdef __cplusplus
    TextChoices(int count, ...) throw();
#endif
};
#ifdef __cplusplus
extern "C" {
#endif
extern struct TextChoices *bss_00290ec4[12];
void func_00203a68(void);
/* [INFERENCE] Prompt lookups into bss_00290ec4; the unused first argument is the
 * scene's prompt table (QuestionHandwritingScene/QuestionChoiceScene::prompts). */
const unsigned short *func_00177bcc(const struct L041PromptTable *prompts, int category, int kind);
const unsigned short *func_001ebe04(const struct L041PromptTable *prompts, unsigned group, unsigned index);
#ifdef __cplusplus
}
#endif

#endif
