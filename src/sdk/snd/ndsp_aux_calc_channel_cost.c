/* [INFERENCE] Descriptive NDSP aux cost structure; field offsets and weights
 * (10000 and 40000 per active unit) follow the matched computation. */
struct NdspAuxCostState {
    unsigned reserved00;
    unsigned char enabled[2][2];
    signed char count[2][2];
};

static int active_count(const struct NdspAuxCostState *state, int group, signed char channel)
{
    return state->enabled[group][channel] ? state->count[group][channel] : 0;
}

int func_00154004(const struct NdspAuxCostState *state)
{
    int cost = 0;
    int i;
    for (i = 0; i < 2; ++i) {
        cost += active_count(state, 0, (signed char)i) * 10000;
        cost += active_count(state, 1, (signed char)i) * 40000;
    }
    return cost;
}
