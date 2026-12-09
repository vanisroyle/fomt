#include "prelude.h"

EC void * GetRosterHarvestSpriteByIndex(void *, u32);
EC u32 GetMinigameExp__C13HarvestSpriteQ213HarvestSprite4Task(void *, u32);

EC SECTION(".text.f3_08075450") u32 func_08075450(void * self, u32 task)
{
    register u8 * object asm("r8") = static_cast<u8 *>(self);
    u32 taskCopy = task;
    register u32 bestScore asm("r5") = 0;
    register u32 bestIndex asm("r6") = 0;
    register i32 index asm("r4") = 0;
    do
    {
        register u32 rosterOffset asm("r0") = 0x58c;
        rosterOffset += reinterpret_cast<u32>(object);
        register u8 * roster asm("r0") = *reinterpret_cast<u8 **>(rosterOffset);
        register u32 spriteOffset asm("r1") = 0x1cd4;
        roster += spriteOffset;
        register void * sprite asm("r0") = GetRosterHarvestSpriteByIndex(roster, index);
        if (sprite != nullptr)
        {
            register u32 score asm("r0") = GetMinigameExp__C13HarvestSpriteQ213HarvestSprite4Task(sprite, taskCopy);
            if (bestScore < score)
            {
                bestIndex = index;
                bestScore = score;
            }
        }
        index += 1;
    } while (index <= 6);
    return bestIndex;
}

EC void * __builtin_new(u32);
EC void * func_08070DE4(void *, void *, void *);
EC void * func_080713B8(void *, void *, void *);
EC void * func_080722DC(void *, void *, void *);
EC void func_08076B94(void *, void *);

EC SECTION(".text.f3_0807549C") void func_0807549C(void * self, i32 mode)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    u32 local[2];
    local[0] = 0;
    asm volatile("" : "+m"(local));
    switch (mode)
    {
    case 0:
        func_08070DE4(__builtin_new(0x42fc), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    case 1:
        func_080713B8(__builtin_new(0x4b94), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    case 2:
        func_080722DC(__builtin_new(0x8e6c), object, *reinterpret_cast<void **>(object + 0x120));
        goto created;
    }
    goto final;
created:
    asm volatile("mov r6, sp\n\tadd r5, r0, #0\n\tldr r1, [sp]\n\tcmp r5, r1\n\tbeq 3f\n\tcmp r1, #0\n\tbeq 3f\n\tldr r2, =0x5b4\n\tadd r0, r1, r2\n\tldr r0, [r0]\n\tldr r2, [r0, #8]\n\tadd r0, r1, #0\n\tmovs r1, #3\n\tbl _call_via_r2\n3:\n\tstr r5, [r6]"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r3", "r5", "r6", "memory");
final:
    asm volatile("ldr r0, [sp]\n\tmovs r1, #0\n\tstr r1, [sp]\n\tstr r0, [sp, #4]\n\tadd r1, sp, #4\n\tadd r0, r4, #0\n\tbl func_08076B94\n\tldr r1, [sp]\n\tcmp r1, #0\n\tbeq 4f\n\tldr r2, =0x5b4\n\tadd r0, r1, r2\n\tldr r0, [r0]\n\tldr r2, [r0, #8]\n\tadd r0, r1, #0\n\tmovs r1, #3\n\tbl _call_via_r2\n4:"
        :
        : "r"(object)
        : "r0", "r1", "r2", "r3", "memory");
}

typedef void (*DestroyMethod)(void *, u32);

EC SECTION(".text.f3_08076B94") void func_08076B94(void * self, void * input)
{
    register u8 * source asm("r4") = static_cast<u8 *>(input);
    register u8 * slot asm("r6") = static_cast<u8 *>(self);
    slot += 8;
    register void * value asm("r2") = *reinterpret_cast<void **>(source);
    register u32 zero asm("r1") = 0;
    *reinterpret_cast<u32 *>(source) = zero;
    register void * incoming asm("r5") = value;
    register void * existing asm("r1") = *reinterpret_cast<void **>(static_cast<u8 *>(self) + 8);
    if (incoming != existing && existing != nullptr)
    {
        register u32 offset asm("r2") = 0x5b4;
        register u8 * base asm("r0") = static_cast<u8 *>(existing) + offset;
        register u8 * vtable asm("r0") = *reinterpret_cast<u8 **>(base);
        register DestroyMethod destroy asm("r2") = *reinterpret_cast<DestroyMethod *>(vtable + 8);
        destroy(existing, 3);
    }
    *reinterpret_cast<void **>(slot) = incoming;
    existing = *reinterpret_cast<void **>(source);
    if (existing != nullptr)
    {
        register u32 offset asm("r2") = 0x5b4;
        register u8 * base asm("r0") = static_cast<u8 *>(existing) + offset;
        register u8 * vtable asm("r0") = *reinterpret_cast<u8 **>(base);
        register DestroyMethod destroy asm("r2") = *reinterpret_cast<DestroyMethod *>(vtable + 8);
        destroy(existing, 3);
    }
}

EC u32 gUnk_081008C4[];
EC u32 gUnk_0810089C[];
EC u32 gUnk_08100874[];
EC u32 gUnk_08100A04[];
EC u32 gUnk_081009DC[];
EC u32 gUnk_081009B4[];
typedef u32 (*VirtualMethod)(void *);

#define MODE_SELECT_EXTRA(addr, selectedGlobal, fallbackGlobal, emptyGlobal) \
EC SECTION(".text.f3_" #addr) void func_##addr(void * self, u32 mode) \
{ \
    register u8 * object asm("r4") = static_cast<u8 *>(self); \
    u8 * vtable; \
    if (mode == 1) \
    { \
        vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
        (*reinterpret_cast<VirtualMethod *>(vtable + 0x3c))(object); \
    } \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x40))(object) << 24) == 0) \
        goto done; \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x48))(object) << 24) != 0) \
    { \
        *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&selectedGlobal); \
        goto done; \
    } \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x44))(object) << 24) != 0) \
    { \
        *reinterpret_cast<u32 *>(object + 0x10) = 1; \
        *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&fallbackGlobal); \
        goto done; \
    } \
    if (object[0xc] == 0) \
    { \
        *reinterpret_cast<u32 *>(object + 0x10) = 1; \
        *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&fallbackGlobal); \
        goto done; \
    } \
    vtable = static_cast<u8 *>(*reinterpret_cast<void **>(object)); \
    if (((*reinterpret_cast<VirtualMethod *>(vtable + 0x5c))(object) << 24) == 0) \
    { \
        *reinterpret_cast<u32 *>(object + 0x10) = 2; \
        *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&fallbackGlobal); \
        goto done; \
    } \
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(&emptyGlobal); \
done:; \
}
MODE_SELECT_EXTRA(08094110, gUnk_081008C4, gUnk_0810089C, gUnk_08100874)
MODE_SELECT_EXTRA(080945B0, gUnk_08100A04, gUnk_081009DC, gUnk_081009B4)
