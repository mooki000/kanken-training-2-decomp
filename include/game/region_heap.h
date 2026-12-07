#ifndef GAME_REGION_HEAP_H
#define GAME_REGION_HEAP_H

#ifdef __cplusplus
#include <preinclude.h>
#include <nw/ut/ut_FrameHeap.h>
#endif

struct FrameHeap;
struct HeapLink;
struct HeapList;
struct PoolLink;
struct PoolList;
struct StreamMutex;

#include "game/pool_list.h"

#include "game/stream_manager.h"

struct FreeLink {
    struct FreeLink *next;
};

struct RegionList {
    unsigned reserved00[2];
    struct FreeLink *head;
};

/* C++ uses native nw::ut::FrameHeap directly; C holds only an opaque pointer
 * (zero C files define or dereference FrameHeap fields). */
struct HeapStorage {
#ifdef __cplusplus
    nw::ut::FrameHeap *heap;
#else
    struct FrameHeap *heap;
#endif
    struct PoolList pending;
#ifdef __cplusplus
    ~HeapStorage();
    int initialize(void *memory, unsigned size);
    void clear();
#endif
};

struct RegionHeapOwner {
    const void *vtable;
    struct StreamMutex lock;
    struct HeapStorage storage;
};


#ifdef __cplusplus
extern "C" {
#endif
/* [INFERENCE] Candidate-only release hooks; no historical identity/address is proved.
 * C uses opaque incomplete struct FrameHeap *; C++ passes native nw::ut::FrameHeap *. */
#ifdef __cplusplus
void frame_heap_release_lock(nw::ut::FrameHeap *heap);
void frame_heap_release_unlock(nw::ut::FrameHeap *heap);
#else
void frame_heap_release_lock(struct FrameHeap *heap);
void frame_heap_release_unlock(struct FrameHeap *heap);
#endif
extern int func_00125a5c(struct HeapStorage *storage);
extern int func_00116ce8(struct RegionHeapOwner *owner);
extern void func_0017f4f4(struct FreeLink **head, struct FreeLink *node);
#ifdef __cplusplus
/* Native FrameHeap::Free(int) and every recovered consumer discard r0.
 * The operation has no pointer result; the wrapper retains the full mode word. */
extern void func_00146758(nw::ut::FrameHeap *heap, unsigned flags);
/* [INFERENCE] The return-only hook's callers retain the heap owner input,
 * although erased v2 calls do not establish the original helper's identity. */
extern void func_001467e4(nw::ut::FrameHeap *heap);
extern nw::ut::FrameHeap *func_00148b08(void *memory, unsigned size, unsigned options);
#endif
extern void func_001834b8(struct HeapStorage *storage);
extern int func_001855d8(struct HeapStorage *storage);
/* Call sites 0x00125a7c and 0x00147644 consume r0; signed spelling [INFERENCE]. */
extern int func_001855fc(struct HeapStorage *storage, int count);
extern int func_001856d8(struct HeapStorage *storage);
extern void func_00183724(struct FreeLink **head, void *storage, unsigned size);
#ifdef __cplusplus
}
#endif


struct HeapLink {
    struct HeapLink *next;
    struct HeapLink *previous;
};

struct HeapList {
    unsigned count;
    struct HeapLink root;
};

#endif
