#include <stdint.h>
#include "game/archive.h"
#include "game/sound_loader.h"
#include "game/stream_manager.h"

/* [INFERENCE] File table and SoundDataManager layout for nw::snd::SoundDataManager::Initialize
 * (func_00143710); matches SoundLoaderState + m_pFileTable (+0x218) and uses an inline_insn
 * linker rewrite on func_001d4174 (`str r1, [r0, #4]`). */
struct FileTable {
    unsigned int count;
    void *entries[1];
};

struct SoundDataManager {
    unsigned char reserved00[0x0c];
    SoundLoaderState loader;
    struct FileTable *file_table;
};

static __forceinline StreamEvent *alloc_cmd(StreamManager *mgr, unsigned words)
{
    /* ORIGINAL BUG: func_0019147c allocator return value is dereferenced without a null check. */
    StreamEvent *ev = static_cast<StreamEvent *>(func_0019147c(mgr, words));
    ev->start = mgr->write_index;
    return ev;
}

static __forceinline void *round_up_ptr(void *x, unsigned int base)
{
    intptr_t value = (intptr_t)x;
    intptr_t rounded = (value + (base - 1)) & ~(base - 1);
    return (void *)rounded;
}

static __forceinline bool alloc_from_buf(void **cursor, const void *end, unsigned int size, FileTable **out)
{
    void *next = round_up_ptr((unsigned char *)*cursor + size, 4);
    if ((intptr_t)next - (intptr_t)end > 0)
        return false;
    void *ptr = *cursor;
    *cursor = next;
    *out = (FileTable *)ptr;
    return true;
}

/* [INFERENCE] nw::snd::SoundDataManager::Initialize; func_001d4174 is inlined/rewritten
 * (`str r1, [r0, #4]`) under armlink5-inline-branchnop-v6. */
extern "C" bool func_00143710(SoundDataManager *self, const SoundArchive *archive, void *buffer, unsigned int size)
{
    void *cur = buffer;
    void *end = (unsigned char *)buffer + size;
    unsigned int table_size = 4u + 4u * func_0014a35c(archive);
    FileTable *table;
    if (!alloc_from_buf(&cur, end, table_size, &table))
        return false;

    self->file_table = table;
    self->file_table->count = func_0014a35c(archive);
    for (unsigned int i = 0; i < self->file_table->count; ++i)
        self->file_table->entries[i] = 0;

    func_001d4174(&self->loader, archive);

    StreamManager *mgr = func_001916e8();
    StreamEvent *ev = alloc_cmd(mgr, 5);
    ev->opcode = 0x32;
    ev->object = self;
    func_00191458(mgr, ev);
    return true;
}
