/* [INFERENCE] nw::snd::internal::SeqPlayer::SetTrackBankIndex, SetTrackAuxSend,
 * and SetTrackParam (middleware build). */

struct SeqTrack;

struct SeqPlayer {
    unsigned char reserved00[0x90];
    SeqTrack *tracks[16];

    SeqTrack *GetTrack(int trackNo)
    {
        if (trackNo > 15) {
            return 0;
        }
        return tracks[trackNo];
    }

    template <typename T1, typename T2>
    void SetTrackParam(unsigned mask, void (SeqTrack::*callback)(T1, T2), T1 arg1, T2 arg2)
    {
        for (int i = 0; i < 16 && mask != 0; i++, mask >>= 1) {
            if ((mask & 1) == 0) {
                continue;
            }
            SeqTrack *track = GetTrack(i);
            if (track == 0) {
                continue;
            }
            (track->*callback)(arg1, arg2);
        }
    }
};

struct SeqTrackCallbackTable {
    unsigned char reserved00[8];
    void (SeqTrack::*bank_index_fn)(int, int);
    unsigned char reserved10[0x28];
    void (SeqTrack::*aux_send_fn)(int, float);
};


extern "C" const SeqTrackCallbackTable data_0021df3c;

extern "C" void func_001512fc(SeqPlayer *player, unsigned mask, int arg1, int arg2)
{
    player->SetTrackParam(mask, data_0021df3c.bank_index_fn, arg1, arg2);
}

extern "C" void func_001514f4(SeqPlayer *player, unsigned int mask, int arg1, float arg2)
{
    int i = 0;
    float value = arg2;
    void (SeqTrack::*callback)(int, float) = data_0021df3c.aux_send_fn;
    for (; i < 16; ++i) {
        if (mask == 0)
            break;
        if (mask & 1) {
            SeqTrack *target = player->GetTrack(i);
            if (target == 0) {
                mask >>= 1;
                continue;
            }
            (target->*callback)(arg1, value);
        }
        mask >>= 1;
    }
}

extern "C" void func_0017e3d8(SeqPlayer *player, unsigned int trackBitFlag,
                              void (SeqTrack::*func)(float), float value)
{
    for (int i = 0; i < 16 && trackBitFlag != 0; i++, trackBitFlag >>= 1) {
        if (trackBitFlag & 1) {
            SeqTrack *track = player->GetTrack(i);
            if (track != 0) {
                (track->*func)(value);
            }
        }
    }
}
