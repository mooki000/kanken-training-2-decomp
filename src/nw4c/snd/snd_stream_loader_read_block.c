/* [INFERENCE] nw::snd stream block reader and loop/seek state machine. */

struct StreamIo;
/* [INFERENCE] Vtable layout corresponds to nw::io::FileStream (GetSize at slot 15,
 * Seek(s32 offset, u32 origin) at slot 16, GetPosition at slot 21). */
struct StreamIoVtable {
    void *slots[15];
    unsigned (*get_size)(struct StreamIo *self);
    void (*seek)(struct StreamIo *self, int offset, unsigned origin);
    void *slots2[4];
    unsigned (*get_position)(struct StreamIo *self);
};
struct StreamIo {
    const struct StreamIoVtable *vtable;
};

struct StreamDecoder;
struct StreamDecoderVtable {
    void *slots[3];
    void (*skip_block)(struct StreamDecoder *self, struct StreamIo *stream);
    int (*decode_block)(struct StreamDecoder *self, struct StreamIo *stream,
                        unsigned channel_count, void **buffers);
};
struct StreamDecoder {
    const struct StreamDecoderVtable *vtable;
};

struct StreamInfoView {
    unsigned char reserved00[8];
    unsigned char loop_flag;
    unsigned char reserved09[3];
    unsigned loop_start;
    unsigned reserved10[3];
    unsigned block_samples;
    unsigned reserved20[2];
    unsigned last_block_samples;
};

struct StreamLoaderView {
    unsigned reserved00[5];
    struct StreamIo *stream;
    const struct StreamInfoView *info;
    unsigned reserved1c;
    unsigned channel_count;
    unsigned char reserved24[3];
    unsigned char auto_loop;
    unsigned reserved28[4];
    unsigned cur_block;
    unsigned last_block;
    unsigned loop_start_block;
    unsigned reserved44;
    unsigned loop_start_file_pos;
    unsigned loop_skip_samples;
    unsigned char is_loop_block;
    unsigned char is_end;
    unsigned char reserved52[6];
    unsigned cur_sample;
};

struct StreamBlockOut {
    unsigned block_index;
    unsigned sample_count;
    unsigned sample_pos;
    unsigned skip_samples;
    unsigned char flag10;
    unsigned char reserved11[0x33];
    unsigned seek_out;
    unsigned char is_end;
};

struct StreamTaskOut {
    unsigned reserved00[6];
    struct StreamBlockOut block;
};

extern struct StreamDecoder *data_00243804;
extern int func_001d6690(struct StreamLoaderView *self, unsigned seek_sample, unsigned *out_flag);

static void check_loop_start(struct StreamLoaderView *self, unsigned block)
{
    if (self->loop_start_block != 0 && self->loop_start_block - 1 == block) {
        self->loop_start_file_pos = self->stream->vtable->get_position(self->stream);
    }
}

static void seek_to_current_sample(struct StreamLoaderView *self)
{
    unsigned i;
    self->cur_block = self->cur_sample / self->info->block_samples;
    self->stream->vtable->seek(self->stream, 0, 0);
    for (i = 0; i < self->cur_block; ++i) {
        check_loop_start(self, i);
        data_00243804->vtable->skip_block(data_00243804, self->stream);
    }
}

static int decode_cur_block(struct StreamLoaderView *self, void *const *buffers)
{
    void *local_bufs[8];
    unsigned i;
    /* ORIGINAL BUG: self->channel_count is not bounds-checked against local_bufs[8],
     * and the global decoder pointer data_00243804 is dereferenced without a null check. */
    for (i = 0; i < self->channel_count; ++i) {
        local_bufs[i] = buffers[i];
    }
    return data_00243804->vtable->decode_block(data_00243804, self->stream,
                                               self->channel_count, local_bufs);
}

int func_001d7318(struct StreamLoaderView *self, struct StreamTaskOut *task,
                  void *const *buffers, unsigned block_index, unsigned seek_sample)
{
    struct StreamBlockOut *out = &task->block;
    unsigned seek_out = 0;
    unsigned skip_samples = 0;
    unsigned start_sample;
    unsigned samples;

    if (self->cur_block > self->last_block && self->info->loop_flag) {
        self->cur_block = self->loop_start_block;
        self->stream->vtable->seek(self->stream, (int)self->loop_start_file_pos, 0u);
        if (self->loop_start_block != 0) {
            if (!decode_cur_block(self, buffers)) {
                return 0;
            }
        }
        self->cur_sample = self->info->loop_start;
        self->is_loop_block = 1;
    }

    if (seek_sample != 0) {
        if (!func_001d6690(self, seek_sample, &seek_out)) {
            out->sample_count = 0;
            return 1;
        }
        seek_to_current_sample(self);
        skip_samples = self->cur_sample - self->cur_block * self->info->block_samples;
    } else if (self->is_loop_block) {
        skip_samples = self->loop_skip_samples;
    }

    {
        unsigned cur = self->cur_block;
        check_loop_start(self, cur);
    }

    start_sample = self->cur_sample;
    if (self->cur_block != self->last_block) {
        samples = self->info->block_samples;
    } else {
        samples = self->info->last_block_samples;
    }

    if (self->stream->vtable->get_position(self->stream) >= self->stream->vtable->get_size(self->stream)) {
        samples = 0;
    } else if (samples != 0) {
        if (!decode_cur_block(self, buffers)) {
            return 0;
        }
        if (self->stream->vtable->get_position(self->stream) >= self->stream->vtable->get_size(self->stream)) {
            self->last_block = self->cur_block;
        }
    }

    self->is_loop_block = 0;
    self->cur_sample += samples;
    self->cur_block++;
    if (self->cur_block > self->last_block) {
        if (self->auto_loop) {
            self->cur_sample = 0;
            seek_to_current_sample(self);
        } else if (!self->info->loop_flag) {
            self->is_end = 1;
        }
    }

    out->flag10 = 0;
    out->block_index = block_index;
    out->sample_count = samples;
    out->sample_pos = start_sample;
    out->skip_samples = skip_samples;
    out->seek_out = seek_out;
    out->is_end = self->is_end;
    return 1;
}
