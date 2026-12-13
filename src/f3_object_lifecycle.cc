// F3 scene object constructors and destructors.
#include "prelude.h"

EC void * __builtin_new(u32);
EC void Scene_DestroyBase(void *, u32);
typedef void (*DestroyChild)(void *, u32);
EC const u32 vtable_unk_080E7C30[];
EC void * func_0807D194(void *, void *);
EC const u32 vtable_unk_080E7C4C[];
EC void * func_0807E4D4(void *, void *);
EC const u32 vtable_unk_080E7C68[];
EC void * func_0807EEA0(void *, void *);
EC const u32 vtable_unk_080E7C84[];
EC void * func_0807F63C(void *, void *);
EC const u32 vtable_unk_080E7CA0[];
EC void * func_080804F8(void *, void *);
EC const u32 vtable_unk_080E7CBC[];
EC void * func_08080E20(void *, void *);
EC const u32 vtable_unk_080E7CD8[];
EC void * func_08081ACC(void *, void *);
EC const u32 vtable_unk_080E7D20[];
EC void * func_08083BD4(void *, void *);
EC const u32 vtable_unk_080E7D58[];
EC void * func_080882AC(void *, void *);
EC const u32 vtable_unk_080E7D74[];
EC void * func_0808ABC4(void *, void *);
EC const u32 vtable_unk_080E7D90[];
EC void * func_0808C5F8(void *, void *);
EC const u32 vtable_unk_080E7DAC[];
EC void * func_0808ED64(void *, void *);
EC const u32 vtable_unk_080E7DE4[];
EC void * func_08092640(void *, void *);
EC const u32 vtable_unk_080E8018[];
EC void * func_0809323C(void *, void *);
EC const u32 vtable_unk_080E7A98[];
EC const u32 vtable_unk_080E7AB4[];
EC const u32 vtable_unk_080E7AD0[];
EC const u32 vtable_unk_080E7AEC[];
EC const u32 vtable_unk_080E7B4C[];
EC const u32 vtable_unk_080E7D04[];
EC const u32 vtable_unk_080E7D3C[];
EC const u32 vtable_unk_080E7DC8[];
EC const u32 vtable_unk_080E824C[];

EC SECTION(".text.f3_0807DD38") void * func_0807DD38(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7C30);
    *reinterpret_cast<void **>(result + 4) = func_0807D194(__builtin_new(0x710), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_0807EE14") void * func_0807EE14(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7C4C);
    *reinterpret_cast<void **>(result + 4) = func_0807E4D4(__builtin_new(0x710), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_0807F580") void * func_0807F580(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7C68);
    *reinterpret_cast<void **>(result + 4) = func_0807EEA0(__builtin_new(0x6b0), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_0808045C") void * func_0808045C(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7C84);
    *reinterpret_cast<void **>(result + 4) = func_0807F63C(__builtin_new(0x710), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_08080D94") void * func_08080D94(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7CA0);
    *reinterpret_cast<void **>(result + 4) = func_080804F8(__builtin_new(0x710), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_08081A40") void * func_08081A40(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7CBC);
    *reinterpret_cast<void **>(result + 4) = func_08080E20(__builtin_new(0x710), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_08082114") void * func_08082114(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7CD8);
    *reinterpret_cast<void **>(result + 4) = func_08081ACC(__builtin_new(0x6b0), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_080854F4") void * func_080854F4(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7D20);
    *reinterpret_cast<void **>(result + 4) = func_08083BD4(__builtin_new(0x61f4), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_0808AB38") void * func_0808AB38(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7D58);
    *reinterpret_cast<void **>(result + 4) = func_080882AC(__builtin_new(0x10c), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_0808C56C") void * func_0808C56C(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7D74);
    *reinterpret_cast<void **>(result + 4) = func_0808ABC4(__builtin_new(0x10c), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_0808ECD8") void * func_0808ECD8(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7D90);
    *reinterpret_cast<void **>(result + 4) = func_0808C5F8(__builtin_new(0x10c), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_08090E54") void * func_08090E54(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7DAC);
    *reinterpret_cast<void **>(result + 4) = func_0808ED64(__builtin_new(0x10c), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_080931B0") void * func_080931B0(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7DE4);
    *reinterpret_cast<void **>(result + 4) = func_08092640(__builtin_new(0x10c), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_08093A58") void * func_08093A58(void * output, void * input, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    u8 * source = static_cast<u8 *>(input);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E8018);
    *reinterpret_cast<void **>(result + 4) = func_0809323C(__builtin_new(0x3f0), parameter);
    void * value = *reinterpret_cast<void **>(source);
    *reinterpret_cast<u32 *>(source) = 0;
    *reinterpret_cast<void **>(result + 8) = value;
    return result;
}

EC SECTION(".text.f3_08069E58") void func_08069E58(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7A98);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0806D918") void func_0806D918(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7AB4);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0806EA00") void func_0806EA00(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7AD0);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_080709D8") void func_080709D8(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7AEC);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0807561C") void func_0807561C(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7B4C);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0807DD68") void func_0807DD68(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7C30);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0807EE44") void func_0807EE44(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7C4C);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0807F5B0") void func_0807F5B0(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7C68);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0808048C") void func_0808048C(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7C84);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_08080DC4") void func_08080DC4(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7CA0);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_08081A70") void func_08081A70(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7CBC);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_08082144") void func_08082144(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7CD8);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_08083AEC") void func_08083AEC(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7D04);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_08085528") void func_08085528(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7D20);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_080881AC") void func_080881AC(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7D3C);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0808AB68") void func_0808AB68(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7D58);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0808C59C") void func_0808C59C(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7D74);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0808ED08") void func_0808ED08(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7D90);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_08090E84") void func_08090E84(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7DAC);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_080925C4") void func_080925C4(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7DC8);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_080931E0") void func_080931E0(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7DE4);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_08093A88") void func_08093A88(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E8018);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}

EC SECTION(".text.f3_0809A518") void func_0809A518(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E824C);
    u8 * child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 8));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    child = static_cast<u8 *>(*reinterpret_cast<void **>(object + 4));
    if (child != nullptr)
    {
        u8 * childVtable = static_cast<u8 *>(*reinterpret_cast<void **>(child + 4));
        (*reinterpret_cast<DestroyChild *>(childVtable + 8))(child, 3);
    }
    Scene_DestroyBase(self, flags);
}
