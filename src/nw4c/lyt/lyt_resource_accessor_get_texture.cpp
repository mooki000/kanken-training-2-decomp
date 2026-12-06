namespace {

struct TexSize20 {
    unsigned short width;
    unsigned short height;
};

/* [INFERENCE] Unit-local 20-byte TextureInfo record (32-bit format word)
 * matching the binary's 5-word ldm/stm copy (upstream lyt_Types.h has u8
 * m_Format, which leaves 3 tail-padding bytes and triggers 17-byte memcpy). */
class TextureInfo20 {
public:
    TextureInfo20() : m_TexObject(0), m_PhysicalAddress(0) {}
    TextureInfo20(const TextureInfo20 &src) { *this = src; }
    bool IsValid() const { return m_PhysicalAddress != 0; }

private:
    unsigned int m_TexObject;
    unsigned int m_PhysicalAddress;
    TexSize20 m_Size;
    TexSize20 m_RealSize;
    unsigned int m_Format;
};

struct TextureListSlot {
    unsigned int words[3];
};

struct ArcTexAccessor;
struct ArcTexAccessorVTable {
    void *slots[5];
    const TextureInfo20 (*load_texture)(ArcTexAccessor *self, const char *name);
};
struct ArcTexAccessor {
    const ArcTexAccessorVTable *vtable;
    unsigned char reserved04[0x2c];
    TextureListSlot texture_list;
};

struct MultiArcTexAccessor;
struct MultiArcTexAccessorVTable {
    void *slots[5];
    const TextureInfo20 (*load_texture)(MultiArcTexAccessor *self, const char *name);
};
struct MultiArcTexAccessor {
    const MultiArcTexAccessorVTable *vtable;
    unsigned char reserved04[0x18];
    TextureListSlot texture_list;
};

}

extern "C" const TextureInfo20 func_001cc444(TextureListSlot *list, const char *name);
extern "C" const void *func_001cc39c(TextureListSlot *list, const char *name,
                                     const TextureInfo20 &info);

extern "C" const TextureInfo20 func_001cceb8(ArcTexAccessor *self, const char *name)
{
    TextureInfo20 texInfo = func_001cc444(&self->texture_list, name);
    if (!texInfo.IsValid()) {
        texInfo = self->vtable->load_texture(self, name);
        if (texInfo.IsValid()) {
            (void)func_001cc39c(&self->texture_list, name, texInfo);
        }
    }
    return texInfo;
}

extern "C" const TextureInfo20 func_001cd008(MultiArcTexAccessor *self, const char *name)
{
    TextureInfo20 texInfo = func_001cc444(&self->texture_list, name);
    if (!texInfo.IsValid()) {
        texInfo = self->vtable->load_texture(self, name);
        if (texInfo.IsValid()) {
            (void)func_001cc39c(&self->texture_list, name, texInfo);
        }
    }
    return texInfo;
}
