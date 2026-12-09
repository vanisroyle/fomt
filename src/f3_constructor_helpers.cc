#include "prelude.h"
EC void * __builtin_new(u32);
EC void * InitFarmReportMenu(void *, u32, u32);
EC void * func_08078E40(void *, u32, u32);
EC void * func_0807B0F0(void *, u32, u32);
EC void * func_08085584(void *, u32, u32);
EC void * func_08094AC0(void *, u32, u32);
EC const u32 vtable_unk_080E7A98[];
EC const u32 vtable_unk_080E7BDC[];
EC const u32 vtable_unk_080E7BF8[];
EC const u32 vtable_unk_080E7D3C[];
EC const u32 vtable_unk_080E824C[];
EC void HardwareContext_Initialize(void *);
EC void func_0809424C(void *);
EC void InitializeJoybusState(void *);
EC void SetJoybusExchangeDisplayMode(void *, u32);
EC void * func_080947BC(void *, void *);
EC void TilePool_Initialize(void *);
EC void ResourcePool_Initialize(void *);
EC void CreateMessageWindow(void *, u32, u32, u32, u32, void *, void *);
EC void ResourcePool_Destroy(void *, u32);
EC void TilePool_Destroy(void *, u32);
EC void AudioPlayer_Initialize(void *, u32);
EC const u32 vtable_unk_080E7F0C[];
EC const u32 vtable_unk_080E7DF4[];
EC const u32 vtable_unk_080E7F00[];

EC SECTION(".text.f3_08069E14") void * func_08069E14(void * self, void * input, u32 argument2, u32 argument3)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u8 * source asm("r8") = static_cast<u8 *>(input);
    register u32 second asm("r6") = argument2;
    register u32 third asm("r4") = argument3;
    third <<= 24;
    third >>= 24;
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7A98);
    *reinterpret_cast<void **>(object + 4) = InitFarmReportMenu(__builtin_new(0xb2 << 1), second, third);
    register u8 * sourceRead asm("r0") = source;
    register void * value asm("r1") = *reinterpret_cast<void **>(sourceRead);
    register u32 zero asm("r0") = 0;
    register u8 * sourceWrite asm("r2") = source;
    *reinterpret_cast<u32 *>(sourceWrite) = zero;
    *reinterpret_cast<void **>(object + 8) = value;
    return object;
}

EC SECTION(".text.f3_0807B038") void * func_0807B038(void * self, void * input, u32 argument2, u32 argument3)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u8 * source asm("r8") = static_cast<u8 *>(input);
    register u32 second asm("r5") = argument2;
    register u32 third asm("r6") = argument3;
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E7BDC);
    *reinterpret_cast<void **>(object + 4) = func_08078E40(__builtin_new(0xa74), second, third);
    register u8 * sourceRead asm("r0") = source;
    register void * value asm("r1") = *reinterpret_cast<void **>(sourceRead);
    register u32 zero asm("r0") = 0;
    register u8 * sourceWrite asm("r2") = source;
    *reinterpret_cast<u32 *>(sourceWrite) = zero;
    *reinterpret_cast<void **>(object + 8) = value;
    return object;
}

#define EXTENDED_CTOR(addr, vtable, size, init) \
EC SECTION(".text.f3_" #addr) void * func_##addr(void * self, void * input, u32 argument2, u32 argument3) \
{ \
    register u8 * object asm("r4") = static_cast<u8 *>(self); \
    register u8 * source asm("r5") = static_cast<u8 *>(input); \
    register u32 second asm("r8") = argument2; \
    register u32 third asm("r6") = argument3; \
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable); \
    *reinterpret_cast<void **>(object + 4) = init(__builtin_new(size), second, third); \
    void * value = *reinterpret_cast<void **>(source); \
    *reinterpret_cast<u32 *>(source) = 0; \
    *reinterpret_cast<void **>(object + 8) = value; \
    *reinterpret_cast<u32 *>(object + 0xc) = third; \
    *reinterpret_cast<u32 *>(object + 0x10) = second; \
    return object; \
}
EXTENDED_CTOR(0807D070, vtable_unk_080E7BF8, 0x231c, func_0807B0F0)
EXTENDED_CTOR(08088168, vtable_unk_080E7D3C, 0x43e0, func_08085584)

EC SECTION(".text.f3_0809A4D4") void * func_0809A4D4(void * self, void * input, u32 argument2, u32 argument3)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register u8 * source asm("r8") = static_cast<u8 *>(input);
    register u32 second asm("r6") = argument2;
    register u32 third asm("r4") = argument3;
    third <<= 24;
    third >>= 24;
    *reinterpret_cast<void **>(object) = const_cast<u32 *>(vtable_unk_080E824C);
    *reinterpret_cast<void **>(object + 4) = func_08094AC0(__builtin_new(0x33e0), second, third);
    register u8 * sourceRead asm("r0") = source;
    register void * value asm("r1") = *reinterpret_cast<void **>(sourceRead);
    register u32 zero asm("r0") = 0;
    register u8 * sourceWrite asm("r2") = source;
    *reinterpret_cast<u32 *>(sourceWrite) = zero;
    *reinterpret_cast<void **>(object + 8) = value;
    return object;
}

EC void HardwareContext_Initialize(void *);
EC void func_0809424C(void *);
EC void InitializeJoybusState(void *);
EC void SetJoybusExchangeDisplayMode(void *, u32);
EC void * __builtin_new(u32);
EC void * func_080947BC(void *, void *);
EC void TilePool_Initialize(void *);
EC void ResourcePool_Initialize(void *);
EC void CreateMessageWindow(void *, u32, u32, u32, u32, void *, void *);
EC void ResourcePool_Destroy(void *, u32);
EC void TilePool_Destroy(void *, u32);
EC void AudioPlayer_Initialize(void *, u32);
EC SECTION(".text.f3_0809323C") void * func_0809323C(void * self, void * param)
{
    u8 * object = static_cast<u8 *>(self);
    register u8 * data asm("r5") = static_cast<u8 *>(param);
    u8 tilePool[4];
    u8 resourcePool[4];
    HardwareContext_Initialize(object);
    register u8 * base asm("r4") = object + 8;
    func_0809424C(base);
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(const_cast<u32 *>(vtable_unk_080E7F0C));
    InitializeJoybusState(object + 0x38);
    SetJoybusExchangeDisplayMode(base, 0);
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(const_cast<u32 *>(vtable_unk_080E7DF4));
    *reinterpret_cast<u32 *>(object + 4) = reinterpret_cast<u32>(const_cast<u32 *>(vtable_unk_080E7F00));
    *reinterpret_cast<u32 *>(object + 0x1c4) = 1;
    *reinterpret_cast<void **>(object + 0x1c8) = func_080947BC(__builtin_new(0x4c), data);
    *reinterpret_cast<void **>(object + 0x1cc) = data;
    TilePool_Initialize(tilePool);
    ResourcePool_Initialize(resourcePool);
    CreateMessageWindow(object + 0x1d0, 0, 0x1d, 0, 0, tilePool, resourcePool);
    ResourcePool_Destroy(resourcePool, 2);
    TilePool_Destroy(tilePool, 2);
    AudioPlayer_Initialize(object + 0x1d4, 1);
    object[0x1e0] = 0;
    *reinterpret_cast<u32 *>(object + 0x3e8) = 0;
    object[0x3ec] = 1;
    return object;
}

EC void func_08075E7C(void *, u32);
EC void func_0807549C(void *, u32);
extern const u32 vtable_unk_080E7B3C[];

EC SECTION(".text.f3_08070B70") void * func_08070B70(void * self, void * input)
{
    register u8 * object asm("r5") = static_cast<u8 *>(self);
    register void * param asm("r4") = input;
    u32 pair[2];
    asm volatile("" : "+m"(pair));
    func_08075E7C(self, 0);
    *reinterpret_cast<u32 *>(object + 4) = reinterpret_cast<u32>(const_cast<u32 *>(vtable_unk_080E7B3C));
    *reinterpret_cast<void **>(object + 0x120) = param;
    register u32 * entries asm("r3");
    asm volatile("movs r0, #0x92\n\tlsl r0, r0, #1\n\tadd r3, r5, r0" : : "r"(object) : "r0", "r3");
    register u32 zero asm("r0") = 0;
    entries[0] = zero;
    asm volatile("mov r1, sp\n\tstr r0, [sp]\n\tstrh r0, [r1, #4]\n\tstr r0, [sp]" : : "r"(zero) : "r1", "memory");
    register u32 * first asm("r2");
    asm volatile("movs r1, #0x94\n\tlsl r1, r1, #1\n\tadd r2, r5, r1" : : "r"(object) : "r1", "r2");
    if (first != 0)
        asm volatile("ldr r0, [sp]\n\tldr r1, [sp, #4]\n\tstr r0, [r2]\n\tstr r1, [r2, #4]" : : "r"(first) : "r0", "r1", "memory");
    register u32 count asm("r1");
    asm volatile("ldr r0, [r3]\n\tadd r1, r0, #1\n\tstr r1, [r3]" : : "r"(entries) : "r0", "r1", "memory");
    asm volatile("" : "=r"(count));
    asm volatile("movs r0, #1\n\tstr r0, [sp]" : : : "r0", "memory");
    register u32 * entry asm("r2") = entries;
    if (count <= 9)
    {
        asm volatile("lsl r0, r1, #3\n\tadd r0, #4\n\tadd r2, r2, r0\n\tcmp r2, #0\n\tbeq 1f\n\tldr r0, [sp]\n\tldr r1, [sp, #4]\n\tstr r0, [r2]\n\tstr r1, [r2, #4]\n1:" : : "r"(entry), "r"(count) : "r0", "r1", "memory");
        entries[0] += 1;
    }
    asm volatile("movs r0, #2\n\tstr r0, [sp]" : : : "r0", "memory");
    asm volatile("movs r0, #0x92\n\tlsl r0, r0, #1\n\tadd r2, r5, r0" : : "r"(object) : "r0", "r2");
    register u32 count2 asm("r0") = entry[0];
    if (count2 <= 9)
    {
        asm volatile("lsl r0, r0, #3\n\tadd r0, #4\n\tadd r3, r2, r0\n\tcmp r3, #0\n\tbeq 2f\n\tldr r0, [sp]\n\tldr r1, [sp, #4]\n\tstr r0, [r3]\n\tstr r1, [r3, #4]\n2:" : : "r"(entry), "r"(count2) : "r0", "r1", "r3", "memory");
        entry[0] += 1;
    }
    *reinterpret_cast<u32 *>(object + 0x178) = 0;
    asm volatile("movs r1, #0x94\n\tlsl r1, r1, #1\n\tadd r0, r5, r1\n\tldr r1, [r0]\n\tadd r0, r5, #0" : : "r"(object) : "r0", "r1");
    asm volatile("bl func_0807549C" : : : "r0", "r1", "r2", "r3", "memory");
    return object;
}
