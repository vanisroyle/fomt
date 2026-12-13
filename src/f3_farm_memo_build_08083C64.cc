#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08083C64 builds and renders the farm status memo list.  The entry
// ids are gathered into the vector at object+0x2a4: entry 0 always, entry
// 1 when the farm field value is 999, entries 2/3/4 for farmhouse upgrade
// levels 0/1/no-bathroom, 5 for a level-0 coop, 6 for a level-0 barn, 7
// when save flag B is clear, and 8/9/10 for farmhouse level 2.  Each row
// then draws the quantity number with the article icon (ids 0/1) or the
// building tilemap rect.

EC u32 GetUnk10__C4Farm(void *);
EC u32 GetUpgradeLevel__C9FarmHouse(void *);
EC u32 HasBathroom__C9FarmHouse(void *);
EC u32 GetUpgradeLevel__C4Coop(void *);
EC u32 GetUpgradeLevel__C4Barn(void *);
EC u32 SaveProgress_GetFlagB(void *);
EC void __7ArticleUi(void *, u32);
EC u32 GetIconId__C7Article(void *);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void *, u32, u32);
EC void func_0805E860(void *, u32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);

EC u8 gUnk_086678A0[];
EC u8 gUnk_080FF6A8[];

static SECTION(".text.f3_08083C64") void PushMemoEntry08083C64(void * object, u32 id)
{
    u32 * count = reinterpret_cast<u32 *>(static_cast<u8 *>(object) + 0x2a4);
    if (*count > 0x27)
    {
        return;
    }
    u32 * slot = reinterpret_cast<u32 *>(static_cast<u8 *>(object) + 0x2a8 + *count * 4);
    if (slot != 0)
    {
        *slot = id;
    }
    *count += 1;
}

EC SECTION(".text.f3_08083C64") u32 func_08083C64(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);

    *reinterpret_cast<u32 *>(self + 0x2a4) = 0;
    PushMemoEntry08083C64(object, 0);

    if (GetUnk10__C4Farm(static_cast<void *>(gameState + 0x14)) == 0x3e7)
    {
        PushMemoEntry08083C64(object, 1);
    }
    u32 houseLevel = GetUpgradeLevel__C9FarmHouse(gameState + 0x1f4);
    if (houseLevel == 0)
    {
        PushMemoEntry08083C64(object, 2);
    }
    else if (houseLevel == 1)
    {
        PushMemoEntry08083C64(object, 3);
    }
    else if (HasBathroom__C9FarmHouse(gameState + 0x1f4) == 0)
    {
        PushMemoEntry08083C64(object, 4);
    }
    if (GetUpgradeLevel__C4Coop(gameState + 0x410) == 0)
    {
        PushMemoEntry08083C64(object, 5);
    }
    if (GetUpgradeLevel__C4Barn(gameState + 0x5f0) == 0)
    {
        PushMemoEntry08083C64(object, 6);
    }
    if (SaveProgress_GetFlagB(gameState) == 0)
    {
        PushMemoEntry08083C64(object, 7);
    }
    if (GetUpgradeLevel__C9FarmHouse(gameState + 0x1f4) == 2)
    {
        PushMemoEntry08083C64(object, 8);
        PushMemoEntry08083C64(object, 9);
        PushMemoEntry08083C64(object, 0xa);
    }

    u8 resource[0x30] = {};
    func_0805E6CC(resource, gUnk_086678A0);
    u8 animator[0x38] = {};
    func_0805E824(animator, resource, 0, 0x100);

    *reinterpret_cast<u32 *>(self + 0x20) = 0;

    u32 row = 4;
    u32 count = *reinterpret_cast<u32 *>(self + 0x2a4);
    for (u32 index = 0; index < count; index++)
    {
        u32 id = *reinterpret_cast<u32 *>(self + 0x2a8 + index * 4);

        u32 descriptor[5];
        memcpy(descriptor, gUnk_080FF6A8 + id * 0x14, sizeof(descriptor));

        u8 * tilemap = *reinterpret_cast<u8 **>(*reinterpret_cast<u8 **>(self + 0x1c) + 0x18);
        if (id <= 1)
        {
            DrawTallMessageNumber(tilemap + row * 0x40 + 0x32, descriptor[1], 0xa0, 0, 0x20);
            FillMessageTilemapRect(tilemap + row * 0x40 + 0x34, 0x20, 2, 2, 0, 0x20);

            u8 article[0x10];
            __7ArticleUi(article, id == 0 ? 0x59 : 0x5a);
            func_0805E860(animator, GetIconId__C7Article(article));

            u8 rendered[0x20] = {};
            u8 ** instance = *reinterpret_cast<u8 ***>(animator);
            void ** vtable = *reinterpret_cast<void ***>(instance);
            u16 frame = reinterpret_cast<u16 *>(*reinterpret_cast<u8 **>(animator + 4))[*reinterpret_cast<u16 *>(animator + 0xc) * 2];
            (*reinterpret_cast<void (**)(u8 *, u8 **, u16)>(vtable + 4))(rendered, instance, frame);

            u32 renderCount = *reinterpret_cast<u32 *>(self + 0x20);
            if (renderCount <= 0x27)
            {
                u32 * entry = reinterpret_cast<u32 *>(self + 0x24 + renderCount * 0x10);
                if (entry != 0)
                {
                    entry[0] = static_cast<u16>(row * 8);
                    entry[1] = 0x10;
                    entry[2] = *reinterpret_cast<u32 *>(rendered + 8);
                    entry[3] = *reinterpret_cast<u32 *>(rendered + 0x10);
                }
                *reinterpret_cast<u32 *>(self + 0x20) = renderCount + 1;
            }
        }
        else
        {
            u32 tileBase = static_cast<u16>(id * 0x24 + 0xd00);
            FillMessageTilemapRect(tilemap + row * 0x40 + 4, tileBase, 0x12, 2, 0, 0x20);
        }
        row += 2;
    }

    return row;
}

#endif
