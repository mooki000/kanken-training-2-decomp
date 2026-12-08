#ifndef GAME_COMMAND_STATE_H
#define GAME_COMMAND_STATE_H

#include <stddef.h>
#include <stdint.h>
#include "game/property_descriptor.h"
#include "game/runtime.h"

/* [INFERENCE] Command/parameter roles; the fields and constructor stores are
 * evidenced. Distinct object identities are not equated just for sharing offsets. */
struct W11HandleA { int id; };
struct W11HandleB { int id; };
struct ArrayOwner { int index, count; void *elements; };
struct W11ControlState { unsigned char reserved00[8]; int status08; int status0c; };
struct ParameterValue { int value; };
struct VectorParameter { int kind, first, second; float x, y, z; const wchar_t *extra; };
struct ParameterRecord { int kind, first, second, third; float x, y, z; };

struct AssetSlot;
struct RecordSet;
struct TransformTarget;
#ifdef __cplusplus
extern "C" {
#endif
/* [INFERENCE] The wrappers forward sentinel-terminated NameTable pointer tables
 * to the common dispatcher. A negative count selects its sentinel-limited scan.
 * Descriptor category/identifier words are read; wrappers ignore the result. */
extern void func_0017a7e4(const struct NameTable *const *table, int count,
                          int mode, unsigned flags);
extern void func_0017a938(const struct NameTable *const *table, int count,
                          unsigned option);
extern void func_001670ec(int operation, const struct NameTable *const *table,
                          int count, int selection, int transition, unsigned option);
extern void *func_0019d788(unsigned size);
extern struct ParameterValue *func_00172450(struct ParameterValue *parameter);
extern struct ParameterRecord *func_00175108(struct ParameterRecord *parameter);
extern struct ParameterRecord *func_00175114(struct ParameterRecord *parameter,
                                             int kind, int first, int second, int third,
                                             float x, float y, float z);
extern void func_001c32c8(struct AssetSlot **slots);
extern void func_001c3730(struct AssetSlot **slots);
extern void func_001c3ce0(struct TransformTarget **geometry);
#ifdef __cplusplus
}
#endif
#ifdef __cplusplus
struct W11BaseCommand {
    W11BaseCommand();
    virtual ~W11BaseCommand();
    /* [INFERENCE] Non-throwing allocation/placement wrappers matching global operator new (0x0019d788)
     * without conflicting with ARMCC <new>'s throwing ::operator new declaration. */
    static __forceinline void *operator new(size_t size) throw() { return func_0019d788(size); }
    static __forceinline void *operator new(size_t, void *p) throw() { return p; }
};
struct W11PositionCommand : W11BaseCommand {
    W11PositionCommand();
    W11PositionCommand(unsigned short resource, unsigned short kind, float x, float y, float z, unsigned option = 0);
    virtual ~W11PositionCommand();
    short resource;
    short kind;
    unsigned short flags;
    unsigned short reserved0a;
    float position[3];
    unsigned option;
};
extern "C" {
#endif
extern struct W11HandleA *func_001721d8(struct W11HandleA *object);
extern struct W11HandleB *func_001748ac(struct W11HandleB *object);
extern struct ArrayOwner *func_00174cb0(struct ArrayOwner *object);
extern void func_00186598(void);
extern void func_001811b8(void);
/* [INFERENCE] Archive_RequestLoadRange: the first argument is the archive resource
 * identifier, the uintptr_t value that MetadataEntry.resource, func_001971a0 and
 * func_0019d95c carry (the accepted callers pass the literal archive numbers 1,
 * 14 and 15, or a uintptr_t resource). */
extern void func_00181a4c(uintptr_t resource, int first, int second, int value, unsigned flags);
/* [INFERENCE] Same bound content receiver used by status/reset consumers;
 * category and enabled are full words even though the parent stores a byte. */
extern void func_00171a34(struct RecordSet *content, int category,
                        int index, int enabled);
#ifdef __cplusplus
}
#endif
#endif
