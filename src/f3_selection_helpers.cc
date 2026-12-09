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
