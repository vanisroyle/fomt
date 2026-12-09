#include "prelude.h"
EC void func_080CABEC(void *, u32);
EC void __7ArticleUi(void *, u32);
EC u32 GetDesc__C7Article(void *);
EC i32 GetId__C7Article(void *);
EC u32 gUnk_080FE8FC[];
EC u32 gUnk_080FE974[];
EC void * GetRosterBacheloretteByIdConst(void *);
EC u32 GetPlayerEventCount__C12Bachelorette(void *);
EC u32 GetDaysSincePlayerEvent_bugged__C12Bachelorette(void *);
EC u32 GetRivalEventCount__C12Bachelorette(void *);
EC u32 GetDaysSinceRivalEvent__C12Bachelorette(void *);
EC u32 HardwareContext_GetRepeatedKeys(void);
EC void AudioPlayer_StartSong(void *, u32);

EC SECTION(".text.f3_08081108") void func_08081108(void * self, u32 index)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 indexCopy asm("r0") = index;
    if (indexCopy != 10)
    {
        register u32 * table asm("r1") = gUnk_080FE8FC;
        u32 article[1];
        __7ArticleUi(article, table[indexCopy * 2]);
        func_080CABEC(object, GetDesc__C7Article(article));
        goto done;
    }
    func_080CABEC(object, reinterpret_cast<u32>(&gUnk_080FE974));
done:;
}

EC SECTION(".text.f3_080913DC") u32 func_080913DC(void * unused, u8 article)
{
    u8 value = article;
    if (GetId__C7Article(&value) == 0x12)
        return 1;
    if (GetId__C7Article(&value) == 0x13)
        return 1;
    if (GetId__C7Article(&value) == 0x14)
        return 1;
    if (GetId__C7Article(&value) == 0x15)
        return 1;
    if (GetId__C7Article(&value) != 0x1c)
        return 0;
    return 1;
}

EC SECTION(".text.f3_08045584") u32 func_08045584(void * self, u32 unused, u32 rival)
{
    u8 useRival = rival;
    register u32 offset asm("r2") = 0xd4;
    asm("" : "+r"(offset));
    offset <<= 2;
    void * roster = *reinterpret_cast<void **>(static_cast<u8 *>(self) + offset);
    offset = 0x1cd4;
    asm("" : "+r"(offset));
    void * bachelorette = GetRosterBacheloretteByIdConst(static_cast<u8 *>(roster) + offset);
    if (bachelorette == nullptr)
        return 0;
    if (useRival == 0)
    {
        if (GetPlayerEventCount__C12Bachelorette(bachelorette) != 5)
            return 0;
        return GetDaysSincePlayerEvent_bugged__C12Bachelorette(bachelorette);
    }
    if (GetRivalEventCount__C12Bachelorette(bachelorette) != 4)
        return 0;
    return GetDaysSinceRivalEvent__C12Bachelorette(bachelorette);
}

EC SECTION(".text.f3_0806E1E8") u32 func_0806E1E8(void * self)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    u32 result = 0;
    register u32 keys asm("r0") = HardwareContext_GetRepeatedKeys();
    register u32 mask asm("r1") = 2;
    keys &= mask;
    if (keys != 0)
    {
        AudioPlayer_StartSong(object + 0x14, 0x6c);
        register u8 * counter asm("r2") = object + 0x39;
        if (*reinterpret_cast<i8 *>(counter) > 0)
        {
            register u8 * target asm("r0") = object + 0x3a;
            register u8 value asm("r1") = target[0];
            target -= 2;
            target[0] = value;
            counter[0] = result;
            target += 0x42;
            *reinterpret_cast<u16 *>(target) = 0x22;
            target += 8;
            asm("" : "+r"(target));
            *reinterpret_cast<u16 *>(target) = 0x22;
        }
        else
            result = 1;
    }
    return result;
}
asm(".section .text.f3_0806E1E8\n\t.short 0");
