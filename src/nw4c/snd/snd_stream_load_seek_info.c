#include "game/memory.h"

struct SeekInfoPacket {
    unsigned int field00;
    unsigned int field04;
    unsigned short triples[41][3];
    unsigned short pad;
};

struct StreamBlockInfo {
    unsigned int reserved00[4];
    unsigned int default_size;
};

struct StreamSeekTriple {
    unsigned short a;
    unsigned short b;
    unsigned short c;
};

struct StreamSeekLoader {
    struct PackedRecordSource source;
    unsigned char reserved10[8];
    const struct StreamBlockInfo *info;
    unsigned int reserved1c;
    unsigned int channel_count;
    unsigned char reserved24[0x38];
    unsigned int field5c;
    unsigned int field60;
    unsigned char reserved64[0xb30];
    unsigned char format;
    unsigned char reservedb95[0x163];
    unsigned int fieldcf8;
    struct StreamSeekTriple adpcm[8];
};

void func_00169fb0(struct StreamSeekLoader *loader, unsigned int index)
{
    struct SeekInfoPacket packet;

    if (!func_001f281c(&loader->source, &packet, index)) {
        loader->field5c = 0;
        loader->field60 = loader->info->default_size;
        return;
    }

    loader->field5c = packet.field00;
    loader->field60 = packet.field04;
    if (loader->format == 3) {
        unsigned int i;
        /* ORIGINAL BUG: loader->channel_count is not bounds-checked against
         * loader->adpcm[8] (or packet.triples[41]). */
        for (i = 0; i < loader->channel_count; ++i) {
            loader->adpcm[i].a = packet.triples[i][0];
            loader->adpcm[i].b = packet.triples[i][1];
            loader->adpcm[i].c = packet.triples[i][2];
        }
        loader->fieldcf8 = packet.field00;
    }
}
