#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include "game/sound_runtime.h"
#include "game/object_manager.h"

struct W24eSoundLayer {
    unsigned reserved00;
    const nw::snd::SoundArchive *archive;
};
struct W24eSoundChannel {
    const void *vtable;
    const struct W24eSoundLayer *layer;
};
struct W24eBankRecord { unsigned fields[4]; };
struct W24eNoteRecord { unsigned fields[3]; };
struct W24eInstrumentSource {
    unsigned char reserved00[0xf4];
    struct W24eBankRecord banks[4];
    /* Struct hack: indexed past its declared bound. The accepted .c unit declared a C99
       flexible array member (notes[]), which C++ lacks; the layout is unchanged. */
    struct W24eNoteRecord notes[1];
};
struct W24eVoiceParameters;
extern "C" struct SoundInstance *func_001f2f60(struct SoundHandle *handle,
    const struct W24eNoteRecord *note, const struct W24eBankRecord *bank,
    const struct W24eVoiceParameters *parameters);

extern "C" struct SoundInstance *func_001d1c10(const struct W24eSoundChannel *channel,
    const struct W24eInstrumentSource *source, int index,
    const struct W24eVoiceParameters *parameters)
{
    if (channel->layer->archive && channel->layer->archive->IsAvailable()) {
        const struct W24eNoteRecord *note = &source->notes[index];
        struct SoundHandle handle;
        struct SoundInstance *sound;
        struct ObjectManager *manager;
        /* [INFERENCE] callee identity: inlined by armlink */
        func_00125b54(&handle);
        sound = func_001f2f60(&handle, note, &source->banks[index], parameters);
        manager = func_00185d1c();
        ++manager->voice_requests;
        /* [INFERENCE] callee identity: inlined by armlink */
        func_00125b54(&handle);
        return sound;
    }
    return 0;
}
