#ifndef GAME_SCENE_CLASSES_H
#define GAME_SCENE_CLASSES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "game/resource_runtime.h"

struct W17SmallCollection;
struct W6DisplayCollection;
struct W17WideCollection;
struct W18DisplayCollection;
struct L044TrainingFrame;
struct L041PromptTable;

struct UserProfileDraft {
    wchar_t name[24];                  /* +0x00..+0x2f */
    unsigned short reserved30;         /* +0x30 */
    unsigned short code;               /* +0x32 */
    unsigned char flag34;              /* +0x34 */
    unsigned char flag35;              /* +0x35 */
};

#ifdef __cplusplus
/* Key-function convention across all 21 concrete scenes:
 * slot07() is VFE-null (0x00000000) in every derived vtable and is never defined.
 * Declaring `virtual void slot07();` first makes slot07() the Itanium/ARM ABI
 * key function while keeping vtable slot order fixed by CallbackTarget:
 *   [0] D1, [1] D0, [2] onEnter, [3] onInit, [4] onUpdate,
 *   [5] onExit, [6] onSubUpdate, [7] slot07, [8] onFinish.
 * Thus compiling ctors, dtors, or any virtual override emits zero _ZTV/_ZTI/_ZTS. */
#define SCENE_CLASS_MEMBERS(ClassName)     virtual void slot07();                 ClassName();                           virtual ~ClassName();                  virtual void onEnter();                virtual void onInit();                 virtual void onUpdate();               virtual void onExit();                 virtual void onSubUpdate();
#endif

/* Scene 00: bss_0028d9a4 (0x0ac B), vtable 0x002237b4 (_ZTV 0x002237ac) */
#ifdef __cplusplus
struct TitleSplashScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(TitleSplashScene)
#else
struct TitleSplashScene {
    struct ScreenResourceManager base;
#endif
    int phase;                         /* +0x90 */
    float remaining;                   /* +0x94 */
    int sound;                         /* +0x98 */
    int page;                          /* +0x9c */
    int question;                      /* +0xa0 */
    struct MenuOptionGroup *first_options;    /* +0xa4 */
    struct TitleBottomLogoGroup *second_options;   /* +0xa8 */
};

/* Scene 01: bss_0028da50 (0x0dc B), vtable 0x00223890 (_ZTV 0x00223888) */
#ifdef __cplusplus
struct TitleScreenScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(TitleScreenScene)
#else
struct TitleScreenScene {
    struct ScreenResourceManager base;
#endif
    int mode;                          /* +0x90 */
    float elapsed;                     /* +0x94 */
    int selected;                      /* +0x98 */
    int count;                         /* +0x9c */
    struct MenuOptionGroup *first_options;    /* +0xa0 */
    struct TitleBottomLogoGroup *second_options;   /* +0xa4 */
    struct MotionState animation;             /* +0xa8..+0xdb */
};

/* Scene 02: bss_0028db2c (0x250 B), vtable 0x002236b8 (_ZTV 0x002236b0) */
#ifdef __cplusplus
struct UserSelectScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(UserSelectScene)
#else
struct UserSelectScene {
    struct ScreenResourceManager base;
#endif
    int state;                         /* +0x90 */
    float elapsed;                     /* +0x94 */
    int menu_index;                    /* +0x98 */
    int mode;                          /* +0x9c */
    int active;                        /* +0xa0 */
    int review_index;                  /* +0xa4 */
    unsigned reserveda8;               /* +0xa8 */
    unsigned char enabled;             /* +0xac */
    unsigned char flag_ad;             /* +0xad */
    struct UserProfileDraft profile;          /* +0xae..+0xe3 */
    unsigned char reservede4[0x10];    /* +0xe4..+0xf3 */
    struct ResourceEvent *first_asset;        /* +0xf4 */
    unsigned char reservedf8[0xc0];
    struct ResourceEvent *second_asset;       /* +0x1b8 */
    unsigned char reserved1bc[0x20];
    struct MotionState motion;                /* +0x1dc..+0x20f */
    struct AssetSlot **slots19;               /* +0x210 */
    struct AssetSlot **slots18;               /* +0x214 */
    unsigned char reserved218[0x1c];
    struct UserSelectTopSlots *slots3;        /* +0x234 */
    struct UserSelectBottomSlots *slots5;     /* +0x238 */
    struct TransformTarget **geometry;      /* +0x23c */
    int entry;                         /* +0x240 */
    int16_t ranges[4];                 /* +0x244..+0x24b */
    float progress;                    /* +0x24c */
};

/* Scene 03: bss_0028dd7c (0x228 B), vtable 0x0022374c (_ZTV 0x00223744) */
#ifdef __cplusplus
struct UserSetupScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(UserSetupScene)
#else
struct UserSetupScene {
    struct ScreenResourceManager base;
#endif
    int state;                         /* +0x90 */
    float elapsed;                     /* +0x94 */
    int previous_state;                /* +0x98 */
    int mode;                          /* +0x9c */
    int name_state;                    /* +0xa0 */
    unsigned char flag_a4;             /* +0xa4 */
    unsigned char reserveda5[3];       /* +0xa5..+0xa7 */
    int field_a8;                      /* +0xa8 */
    int field_ac;                      /* +0xac */
    int drawing_state;                 /* +0xb0 */
    int text_length;                   /* +0xb4 */
    unsigned option;                   /* +0xb8 (written through func_001db964's unsigned *) */
    struct UserProfileDraft profile;          /* +0xbc..+0xf1 */
    unsigned short reservedf2;         /* +0xf2 */
    struct ResourceEvent *first_asset;        /* +0xf4 */
    unsigned short name_text_buf[96];  /* +0xf8..+0x1b7 */
    struct ResourceEvent *second_asset;       /* +0x1b8 */
    unsigned short cursor_text_buf[16];/* +0x1bc..+0x1db */
    struct MotionState motion;                /* +0x1dc..+0x20f */
    struct UserSetupTopSlots *slots19;        /* +0x210 */
    struct UserSetupBottomSlots *slots18;     /* +0x214 */
    int field_218;                     /* +0x218 */
    short field_21c;                   /* +0x21c */
    short field_21e;                   /* +0x21e */
    short field_220;                   /* +0x220 */
    short field_222;                   /* +0x222 */
    float field_224;                   /* +0x224 */
};

/* Scene 04: bss_0028dfa4 (0x23c B), vtable 0x0022360c (_ZTV 0x00223604) */
#ifdef __cplusplus
struct MainMenuScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(MainMenuScene)
#else
struct MainMenuScene {
    struct ScreenResourceManager base;
#endif
    int state;                         /* +0x90 */
    float elapsed;                     /* +0x94 */
    int menu_index;                    /* +0x98 */
    int mode;                          /* +0x9c */
    int previous;                      /* +0xa0 */
    int active;                        /* +0xa4 */
    int selected;                      /* +0xa8 */
    unsigned reservedac[2];
    unsigned char enabled;             /* +0xb4 */
    unsigned char visible;             /* +0xb5 */
    unsigned char reservedb6[2];
    int year;                          /* +0xb8 */
    int month;                         /* +0xbc */
    int current_year;                  /* +0xc0 */
    int current_month;                 /* +0xc4 */
    unsigned char reservedc8[0x158];
    struct W17SmallCollection *small;         /* +0x220 */
    struct W6DisplayCollection *display_view; /* +0x224 */
    struct W17WideCollection *wide;           /* +0x228 */
    int entry;                         /* +0x22c */
    int16_t ranges[4];                 /* +0x230 */
    float progress;                    /* +0x238 */
};

/* Scene 05: bss_0028e1e0 (0x09c B), vtable 0x00223908 (_ZTV 0x00223900) */
#ifdef __cplusplus
struct DevStub05Scene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(DevStub05Scene)
#else
struct DevStub05Scene {
    struct ScreenResourceManager base;
#endif
    int phase;                         /* +0x90 */
    float progress;                    /* +0x94 */
    int previous_phase;                /* +0x98 */
};

/* Scene 06: bss_0028e27c (0x09c B), vtable 0x00223638 (_ZTV 0x00223630) */
#ifdef __cplusplus
struct CreditsScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(CreditsScene)
#else
struct CreditsScene {
    struct ScreenResourceManager base;
#endif
    int phase;                         /* +0x90 */
    float elapsed;                     /* +0x94 */
    int previous_phase;                /* +0x98 */
};

/* Scene 07: bss_0028e318 (0x0ec B), vtable 0x00223544 (_ZTV 0x0022353c) */
#ifdef __cplusplus
struct ExamScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(ExamScene)
#else
struct ExamScene {
    struct ScreenResourceManager base;
#endif
    int depth;                         /* +0x90 */
    int stages[3];                     /* +0x94..+0x9f, indexed by depth */
    int previous_stages[3];            /* +0xa0..+0xab [INFERENCE] stage saved before it is replaced
                                        * (depth-indexed copy +0x94 -> +0xa0 in func_00163770);
                                        * onInit stores -1 to each word */
    float elapsed;                     /* +0xac [INFERENCE] cleared by onInit (vstr; MyKankenScene layout) */
    int selected;                      /* +0xb0 (onSubUpdate 0x001632ac resets it to -1) */
    int secondary_selection;           /* +0xb4 [INFERENCE] name from the MyKankenScene/TrainingScene twin
                                        * field; onInit 0x001a0250 reads it (0x001a0280) to pick its stage */
    int field_b8;                      /* +0xb8 [INFERENCE] role unknown; word cleared by onInit 0x001a0250;
                                        * func_00178154 stores func_001743d8(data_0023ecf4), the page set's
                                        * item total, on entering stage 14 */
    int resource;                      /* +0xbc */
    int first;                         /* +0xc0 */
    int first_value;                   /* +0xc4 */
    int second;                        /* +0xc8 */
    int second_value;                  /* +0xcc */
    float first_position[2];           /* +0xd0..+0xd7 */
    float second_position[2];          /* +0xd8..+0xdf */
    struct ExamResultIconSlots *selection_slots;      /* +0xe0 */
    struct DisplayRegistration **footer_slots;         /* +0xe4 */
    unsigned reservede8;               /* +0xe8 */
#ifdef __cplusplus
    /* Output-shaping member helper used by onInit (0x001a0250): direct stores
     * or a static helper schedule the secondary_selection load earlier. */
    void set_stage(int layer, int stage)
    {
        depth = layer;
        stages[layer] = stage;
    }
#endif
};

/* Scene 08: bss_0028e404 (0x38c B), vtable 0x0022359c (_ZTV 0x00223594) */
#ifdef __cplusplus
struct MyKankenScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(MyKankenScene)
#else
struct MyKankenScene {
    struct ScreenResourceManager base;
#endif
    int mode;                          /* +0x90 */
    int phases[3];                     /* +0x94..+0x9f */
    int previous_phases[3];            /* +0xa0..+0xab */
    float elapsed;                     /* +0xac */
    int selection;                     /* +0xb0 */
    int secondary_selection;           /* +0xb4 */
    unsigned char reservedb8[0x2d0];
    int active_flag;                   /* +0x388 */
};

/* Scene 09: bss_0028e790 (0x0b8 B), vtable 0x00223570 (_ZTV 0x00223568) */
#ifdef __cplusplus
struct TrainingScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(TrainingScene)
#else
struct TrainingScene {
    struct ScreenResourceManager base;
#endif
    int mode;                          /* +0x90 */
    int phases[3];                     /* +0x94..+0x9f */
    int previous_phases[3];            /* +0xa0..+0xab */
    float elapsed;                     /* +0xac [INFERENCE] cleared to 0.0f by onInit (vstr; MyKankenScene twin layout) */
    int selection;                     /* +0xb0 */
    int secondary_selection;           /* +0xb4 */
};

/* Scene 10: bss_0028e848 (0x0b8 B), vtable 0x002235c8 (_ZTV 0x002235c0) */
#ifdef __cplusplus
struct AbilityIntroScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(AbilityIntroScene)
#else
struct AbilityIntroScene {
    struct ScreenResourceManager base;
#endif
    int stack_index;                   /* +0x90 */
    int modes[2];                      /* +0x94 */
    int previous_modes[2];             /* +0x9c */
    float elapsed;                     /* +0xa4 */
    int selected;                      /* +0xa8 */
    int flow_mode;                     /* +0xac */
    int entry_index;                   /* +0xb0 */
    struct W18DisplayCollection *objects;     /* +0xb4 */
};

/* Scene 11: bss_0028e900 (0x3f4 B), vtable 0x00223788 (_ZTV 0x00223780) */
#ifdef __cplusplus
struct QuestionHandwritingScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(QuestionHandwritingScene)
#else
struct QuestionHandwritingScene {
    struct ScreenResourceManager base;
#endif
    int current;                       /* +0x90 (depth) */
    int previous;                      /* +0x94 (previous_depth) */
    int states[8];                     /* +0x98..+0xb7 */
    int phase;                         /* +0xb8 */
    float elapsed;                     /* +0xbc */
    int selected;                      /* +0xc0 */
    int mode;                          /* +0xc4 */
    int count;                         /* +0xc8 */
    int item;                          /* +0xcc (item_index) */
    int page_count;                    /* +0xd0 */
    int page;                          /* +0xd4 (page_index) */
    int answer_index;                  /* +0xd8 */
    int audio_mode;                    /* +0xdc */
    int char_limit;                    /* +0xe0 (last answer cell index) */
    int display_mode;                  /* +0xe4 (control_mode) */
    int audio_id;                      /* +0xe8 */
    int audio_phase;                   /* +0xec (scroll_shown) */
    int character_index;               /* +0xf0 */
    int duration;                      /* +0xf4 */
    int action;                        /* +0xf8 */
    int control_index;                 /* +0xfc */
    unsigned reserved100;
    int selected_part;                 /* +0x104 (active_view) */
    int lesson_view;                   /* +0x108 */
    int kind;                          /* +0x10c */
    unsigned char changed;             /* +0x110 */
    unsigned char reserved111[3];
    int practice_requested;            /* +0x114 [INFERENCE] row copied to practice_selected
                                        * by func_001dfe88 when the selection changes */
    int practice_selected;             /* +0x118 */
    unsigned char reserved11c[0xa0];
    unsigned char suppress_results;    /* +0x1bc */
    signed char flag1bd;               /* +0x1bd [INFERENCE] failure, including suppressed answers;
                                        * cleared by func_001dfe88. Signed access in func_001df9d0. */
    unsigned char alternate;           /* +0x1be */
    unsigned char flag1bf;             /* +0x1bf */
    unsigned char showing_link;        /* +0x1c0 */
    unsigned char reserved1c1;         /* +0x1c1 */
    unsigned short text[128];          /* +0x1c2..+0x2c1 (text[0] also receives the
                                        * recognized handwriting character, func_001e30a0) */
    unsigned short character;          /* +0x2c2 */
    unsigned char reserved2c4[0x100];
    unsigned char alpha;               /* +0x3c4 [INFERENCE] row fade in func_001dfe88 */
    unsigned char reserved3c5[3];
    float progress;                    /* +0x3c8 */
    int score;                         /* +0x3cc */
    int drawing_state;                 /* +0x3d0 (0 idle, 1 drawing, 2 recognized) */
    struct L041PromptTable *prompts;          /* +0x3d4 (auxiliary) */
    unsigned char reserved3d8;
    unsigned char ready;               /* +0x3d9 */
    unsigned char reserved3da[2];
    int repeat;                        /* +0x3dc */
    unsigned char choices[4];          /* +0x3e0 */
    int choice_count;                  /* +0x3e4 */
    int attempts;                      /* +0x3e8 */
    signed char first_flag;            /* +0x3ec [INFERENCE] signed: func_001690a8 forms r4+0x300
                                        * before its 8-bit-offset byte load (ldrsb range); every
                                        * original access is one byte (strb in func_001de638 and
                                        * func_001e0afc, ldrb in func_001dfe88 for == 1) */
    bool free_mode;                    /* +0x3ed */
    unsigned char reserved3ee[2];
    int identifier;                    /* +0x3f0 */
#ifdef __cplusplus
    void set_entry(unsigned idx, unsigned value)
    {
        states[idx] = value;
    }
#endif
};

/* Scene 12: bss_0028ecf4 (0x38c B), vtable 0x00223518 (_ZTV 0x00223510) */
#ifdef __cplusplus
struct QuestionChoiceScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(QuestionChoiceScene)
#else
struct QuestionChoiceScene {
    struct ScreenResourceManager base;
#endif
    int current;                       /* +0x90 */
    int previous;                      /* +0x94 */
    int states[3];                     /* +0x98..+0xa3 (per-layer state) */
    int phase;                         /* +0xa4 */
    float elapsed;                     /* +0xa8 [INFERENCE] QuestionHandwritingScene twin name; vstr 0.0f in onInit 0x001616f8 */
    int selected;                      /* +0xac [INFERENCE] QuestionHandwritingScene twin name; -1 in onInit 0x001616f8 */
    int selection;                     /* +0xb0 */
    int item;                          /* +0xb4 */
    int page_count;                    /* +0xb8 */
    int page;                          /* +0xbc */
    int audio_mode;                    /* +0xc0 */
    int field_c4;                      /* +0xc4 [INFERENCE] role unknown; word cleared by onInit 0x001616f8 */
    int display_mode;                  /* +0xc8 */
    int side;                          /* +0xcc */
    int audio_id;                      /* +0xd0 (prompt audio of the current item) */
    int overlay_active;                /* +0xd4 */
    int text_index;                    /* +0xd8 [INFERENCE] index of the answer character shown (func_001608b4) */
    unsigned char reserveddc[0xa4];
    unsigned char has_link;            /* +0x180 */
    unsigned char flag181;             /* +0x181 [INFERENCE] role unknown; byte cleared by onInit 0x001616f8 */
    unsigned char restart;             /* +0x182 [INFERENCE] set when the answer item asks for a replay (func_001608b4) */
    unsigned char reserved183;         /* +0x183 */
    unsigned short text[128];          /* +0x184..+0x283 */
    unsigned short character;          /* +0x284 [INFERENCE] answer character being drawn (func_001608b4, strh) */
    unsigned char reserved286[0x102];
    struct L041PromptTable *prompts;          /* +0x388 prompt table: stored from func_001ebda4 by onEnter
                                        * 0x00161ad0 as QuestionHandwritingScene::prompts (+0x3d4) is by
                                        * 0x001e11c8; the context argument of func_00177bcc/func_001ebe04 */
};

/* Scene 13: bss_0028f080 (0x180 B), vtable 0x00223934 (_ZTV 0x0022392c) */
#ifdef __cplusplus
struct RecordScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(RecordScene)
#else
struct RecordScene {
    struct ScreenResourceManager base;
#endif
    int active_layer;                  /* +0x90 */
    int states[2];                     /* +0x94 */
    int previous_states[2];            /* +0x9c */
    int phase;                         /* +0xa4 */
    float elapsed;                     /* +0xa8 */
    int transition_state;              /* +0xac */
    int mode;                          /* +0xb0 */
    int category;                      /* +0xb4 */
    int previous_category;             /* +0xb8 */
    int category_values[12];           /* +0xbc */
    int count_phase;                   /* +0xec */
    int attempted[12];                 /* +0xf0 */
    int correct[12];                   /* +0x120 */
    int selected_category;             /* +0x150 */
    bool show_category;                /* +0x154 */
    unsigned char reserved155[3];
    int previous_modes[2];             /* +0x158 */
    int previous_levels[2];            /* +0x160 */
    int previous_values[2];            /* +0x168 */
    int target_value;                  /* +0x170 */
    int level_capacity;                /* +0x174 */
    int total_value;                   /* +0x178 */
    struct L044TrainingFrame *frame;          /* +0x17c */
};

/* Scene 14: bss_0028f200 (0x1d8 B), vtable 0x002237e0 (_ZTV 0x002237d8) */
#ifdef __cplusplus
struct NameEditScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(NameEditScene)
#else
struct NameEditScene {
    struct ScreenResourceManager base;
#endif
    int mode;                          /* +0x90 */
    int phases[2];                     /* +0x94..+0x9b (phases[0] = primary state) */
    int previous_phases[2];            /* +0x9c..+0xa3 */
    int initialized;                   /* +0xa4 */
    unsigned char reserveda8[0x08];
    int text_length;                   /* +0xb0 */
    unsigned char reservedb4[0x04];
    signed char flag_b8;               /* +0xb8 */
    unsigned char reservedb9[0x03];
    int phase;                         /* +0xbc */
    unsigned short text[25];           /* +0xc0..+0xf1 */
    unsigned char reservedf2[0x8e];
    struct ResourceEvent *display_object;     /* +0x180 */
    unsigned char reserved184[0x20];
    struct MotionState motion;                /* +0x1a4..+0x1d7 */
};

/* Scene 15: bss_0028f3d8 (0x478 B), vtable 0x0022368c (_ZTV 0x00223684) */
#ifdef __cplusplus
struct KanjiDictionaryScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(KanjiDictionaryScene)
#else
struct KanjiDictionaryScene {
    struct ScreenResourceManager base;
#endif
    int layer;                         /* +0x90 */
    int previous_layer;                /* +0x94 */
    int states[3];                     /* +0x98 */
    int initialized;                   /* +0xa4 */
    float elapsed;                     /* +0xa8 */
    int fieldac;                       /* +0xac */
    int selected;                      /* +0xb0 */
    int character_limit;               /* +0xb4 */
    int mode;                          /* +0xb8 */
    int page;                          /* +0xbc */
    int last_page;                     /* +0xc0 */
    int item_count;                    /* +0xc4 */
    int item_index;                    /* +0xc8 */
    unsigned short entries[450];       /* +0xcc..+0x44f (search results; capacity 450) */
    int drawing_state;                 /* +0x450 */
    /* [INFERENCE] The static scene supplies the initial zero in query[7].
     * The panel fills at most seven units. Recognition uses query[0];
     * grid display reuses query[0..1] only after lookup or on reset. */
    unsigned short query[8];           /* +0x454 */
    unsigned char reserved464[0x10];
    struct DictionaryChoiceCollection *rows;  /* +0x474 */
};

/* Scene 16: bss_0028f850 (0x4d4 B), vtable 0x002236f4 (_ZTV 0x002236ec) */
#ifdef __cplusplus
struct IdiomDictionaryScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(IdiomDictionaryScene)
#else
struct IdiomDictionaryScene {
    struct ScreenResourceManager base;
#endif
    int mode;                          /* +0x90 (layer) */
    int previous_mode;                 /* +0x94 (previous_layer) */
    int states[3];                     /* +0x98 */
    int counter;                       /* +0xa4 (initialized) */
    float elapsed;                     /* +0xa8 (vstr 0.0f in onInit 0x001bc5ac; KanjiDictionaryScene twin) */
    int fieldac;                       /* +0xac (-1 in onInit 0x001bc5ac; KanjiDictionaryScene twin) */
    int selected;                      /* +0xb0 */
    int count;                         /* +0xb4 (character_limit) */
    int input_mode;                    /* +0xb8 */
    int page;                          /* +0xbc */
    int last_page;                     /* +0xc0 */
    int item_count;                    /* +0xc4 */
    int item_index;                    /* +0xc8 */
    short indices[495];                /* +0xcc..+0x4a9 */
    unsigned char reserved4aa[2];
    int phase;                         /* +0x4ac */
    /* +0x4b0..+0x4bf: search text read back from the character panel
     * (func_001bbc50); query[0] also receives the last recognized
     * handwriting character (func_001bd68c). */
    unsigned short query[8];
    unsigned char reserved4c0[0x10];
    struct DictionaryChoiceCollection *rows;  /* +0x4d0 */
#ifdef __cplusplus
    void set_state(int state)
    {
        states[mode] = state;
        counter = 0;
    }
#endif
};

/* Scene 17: bss_0028fd24 (0x0b0 B), vtable 0x00223720 (_ZTV 0x00223718) */
#ifdef __cplusplus
struct AbilityDetourScene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(AbilityDetourScene)
#else
struct AbilityDetourScene {
    struct ScreenResourceManager base;
#endif
    int stack_index;                   /* +0x90 */
    int modes[2];                      /* +0x94 */
    int previous_modes[2];             /* +0x9c */
    float elapsed;                     /* +0xa4 */
    int selected;                      /* +0xa8 */
    struct W18DisplayCollection *objects;     /* +0xac */
};

/* Scene 18: bss_0028fdd4 (0x09c B), vtable 0x0022380c (_ZTV 0x00223804) */
#ifdef __cplusplus
struct DevStub18Scene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(DevStub18Scene)
#else
struct DevStub18Scene {
    struct ScreenResourceManager base;
#endif
    int phase;                         /* +0x90 */
    float progress;                    /* +0x94 */
    int previous_phase;                /* +0x98 */
};

/* Scene 19: bss_0028fe70 (0x0a0 B), vtable 0x00223838 (_ZTV 0x00223830) */
#ifdef __cplusplus
struct DevStub19Scene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(DevStub19Scene)
#else
struct DevStub19Scene {
    struct ScreenResourceManager base;
#endif
    int selection;                     /* +0x90 (state / next_scene / phase) */
    float progress;                    /* +0x94 */
    int previous_phase;                /* +0x98 */
    int field9c;                       /* +0x9c */
};

/* Scene 20: bss_0028ff10 (0x09c B), vtable 0x00223864 (_ZTV 0x0022385c) */
#ifdef __cplusplus
struct DevStub20Scene : ScreenResourceManager {
    SCENE_CLASS_MEMBERS(DevStub20Scene)
#else
struct DevStub20Scene {
    struct ScreenResourceManager base;
#endif
    int phase;                         /* +0x90 */
    float progress;                    /* +0x94 */
    int previous_phase;                /* +0x98 */
};

#ifdef __cplusplus
#undef SCENE_CLASS_MEMBERS

/* Exact compile-time BSS size verification against contiguous bss_0028d9a4..bss_0028ff10 layout */
typedef char assert_size_s00[sizeof(TitleSplashScene)         == 0x0ac ? 1 : -1];
typedef char assert_size_s01[sizeof(TitleScreenScene)         == 0x0dc ? 1 : -1];
typedef char assert_size_s02[sizeof(UserSelectScene)          == 0x250 ? 1 : -1];
typedef char assert_size_s03[sizeof(UserSetupScene)           == 0x228 ? 1 : -1];
typedef char assert_size_s04[sizeof(MainMenuScene)            == 0x23c ? 1 : -1];
typedef char assert_size_s05[sizeof(DevStub05Scene)           == 0x09c ? 1 : -1];
typedef char assert_size_s06[sizeof(CreditsScene)             == 0x09c ? 1 : -1];
typedef char assert_size_s07[sizeof(ExamScene)                == 0x0ec ? 1 : -1];
typedef char assert_size_s08[sizeof(MyKankenScene)            == 0x38c ? 1 : -1];
typedef char assert_size_s09[sizeof(TrainingScene)            == 0x0b8 ? 1 : -1];
typedef char assert_size_s10[sizeof(AbilityIntroScene)        == 0x0b8 ? 1 : -1];
typedef char assert_size_s11[sizeof(QuestionHandwritingScene) == 0x3f4 ? 1 : -1];
typedef char assert_size_s12[sizeof(QuestionChoiceScene)      == 0x38c ? 1 : -1];
typedef char assert_size_s13[sizeof(RecordScene)              == 0x180 ? 1 : -1];
typedef char assert_size_s14[sizeof(NameEditScene)            == 0x1d8 ? 1 : -1];
typedef char assert_size_s15[sizeof(KanjiDictionaryScene)     == 0x478 ? 1 : -1];
typedef char assert_size_s16[sizeof(IdiomDictionaryScene)     == 0x4d4 ? 1 : -1];
typedef char assert_size_s17[sizeof(AbilityDetourScene)       == 0x0b0 ? 1 : -1];
typedef char assert_size_s18[sizeof(DevStub18Scene)           == 0x09c ? 1 : -1];
typedef char assert_size_s19[sizeof(DevStub19Scene)           == 0x0a0 ? 1 : -1];
typedef char assert_size_s20[sizeof(DevStub20Scene)           == 0x09c ? 1 : -1];
#endif

#ifdef __cplusplus
extern "C" {
#endif
extern void func_00160694(struct QuestionChoiceScene *scene);
extern void func_00161240(struct QuestionChoiceScene *scene);
extern void func_0015fae4(struct QuestionChoiceScene *state);
extern void func_00160298(struct QuestionChoiceScene *screen);
extern int func_001601bc(struct QuestionChoiceScene *state, int step);
extern void func_001608b4(struct QuestionChoiceScene *scene);
/* [INFERENCE] Tears down the panels of previous_stages[0], then sets up those
 * of stages[0]. onInit passes reset = 1, which first resets the navigation,
 * control and number panels; onSubUpdate passes 0. Twin of func_001a2fc4. */
extern void func_00178154(struct ExamScene *scene, int reset);
#ifdef __cplusplus
}
#endif

#endif
