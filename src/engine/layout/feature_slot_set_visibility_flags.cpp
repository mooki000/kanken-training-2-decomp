struct FeatureFlagProperties {
    unsigned reserved00;
    unsigned flags;

    void set_a(int component, int clear)
    {
        unsigned mask = 0;
        switch (component) {
        case 0: mask = 0x10; break;
        case 1: mask = 0x20; break;
        case 2: mask = 0x40; break;
        }
        if (clear)
            flags &= ~mask;
        else
            flags |= mask;
    }

    void set_b(int component, int clear)
    {
        unsigned mask = 0;
        switch (component) {
        case 0: mask = 0x2; break;
        case 1: mask = 0x4; break;
        case 2: mask = 0x8; break;
        }
        if (clear)
            flags &= ~mask;
        else
            flags |= mask;
    }
};

struct IndexedFeatureSlot {
    unsigned char reserved00[0x18];
    FeatureFlagProperties properties;
    unsigned char reserved20[0x2c];
    int active;
    unsigned reserved50;
};

extern "C" void func_001779ec(IndexedFeatureSlot *features, int index, int component, int clear)
{
    FeatureFlagProperties *properties = &features[index].properties;
    if (!features[index].active)
        return;
    properties->set_a(component, clear);
    features[index].properties.set_b(component, clear);
}
