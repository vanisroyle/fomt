#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08080E68 rebuilds the inventory window's article icon list. It clears
// the embedded vector at object+0x20, walks the item-id array at object+0x2a8,
// resolves each entry through gUnk_080FE8FC, renders the article or money
// icon through the sprite animator into a 16-byte list entry and pushes it,
// then draws the quantity number and clears the trailing tilemap cells for
// every row.

EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void const *, u32, u32);
EC void func_0805E860(void *, u32);
EC void func_08075DD4(void *);
EC void func_08075DB8(void *, i32);
EC void func_08075E24(void *, i32);
EC void DrawTallMessageNumber(void *, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);

struct Article08080E68
{
    u8 data[8];
};
EC void __7ArticleUi(Article08080E68 *, u32, u32);
EC u32 GetIconId__C7Article(Article08080E68 *);

struct Animator08080E68
{
    void * vtable;
    u8 data[0x2c];
};

EC u8 gUnk_086678A0[];
EC u8 gUnk_08753608[];
EC u8 gUnk_080FE8FC[];
EC u8 vtable_unk_080E5A28[];

// Renders one icon through the animator instance and copies the resulting
// 0x20-byte command block into the output entry at +8/+0xc.
static SECTION(".text.f3_08080E68") void RenderIconEntry08080E68(void * instance, u16 hwordAtC, u8 * entry)
{
    u8 * work = *reinterpret_cast<u8 **>(instance);
    void ** vtable = *reinterpret_cast<void ***>(work);
    u16 frame = reinterpret_cast<u16 *>(*reinterpret_cast<u8 **>(reinterpret_cast<u8 *>(instance) + 4))[hwordAtC * 2];
    u8 rendered[0x20];
    (*reinterpret_cast<void (**)(u8 *, u8 *, u16)>(vtable + 4))(rendered, work, frame);
    memcpy(rendered, rendered, 0x20);
    *reinterpret_cast<u32 *>(entry + 8) = *reinterpret_cast<u32 *>(rendered + 8);
    *reinterpret_cast<u32 *>(entry + 0xc) = *reinterpret_cast<u32 *>(rendered + 0x10);
}

EC SECTION(".text.f3_08080E68") void func_08080E68(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    u8 animator[0x30] = {};
    func_0805E6CC(animator, gUnk_086678A0);
    u8 instance[0x14] = {};
    func_0805E824(instance, animator, 0, 0x100);

    u32 yPosition = 4;
    func_08075DD4(*reinterpret_cast<void **>(self + 0x1c));

    // gcc2 vector clear: the original recomputes the end pointer and
    // subtracts it back down to zero; the net effect is an empty list.
    *reinterpret_cast<u32 *>(self + 0x20) = 0;

    u32 * items = reinterpret_cast<u32 *>(self + 0x2a8);
    u32 count = *reinterpret_cast<u32 *>(self + 0x2a4);
    for (u32 i = 0; i < count; i++)
    {
        u8 entry[0x10] = {};
        *reinterpret_cast<u16 *>(entry) = static_cast<u16>(yPosition * 8);

        u32 const * pair = reinterpret_cast<u32 const *>(gUnk_080FE8FC + items[i] * 8);
        u32 kind = pair[0];
        u32 quantity = pair[1];

        if (kind != 0xa)
        {
            Article08080E68 article;
            __7ArticleUi(&article, kind, quantity);
            u16 icon = static_cast<u16>(GetIconId__C7Article(&article));
            func_0805E860(instance, icon);
            RenderIconEntry08080E68(instance, *reinterpret_cast<u16 *>(instance + 0xc), entry);
        }
        else
        {
            // Money entries use a separate animator with its own frame set.
            u8 moneyAnimator[0x30] = {};
            func_0805E6CC(moneyAnimator, gUnk_08753608);
            u8 moneyInstance[0x14] = {};
            func_0805E824(moneyInstance, moneyAnimator, 0, 0x100);
            RenderIconEntry08080E68(moneyInstance, *reinterpret_cast<u16 *>(moneyInstance + 0xc), entry);
            *reinterpret_cast<void **>(moneyAnimator) = vtable_unk_080E5A28;
        }

        // vector push_back into the embedded list at object+0x20 (cap 0x28).
        u32 size = *reinterpret_cast<u32 *>(self + 0x20);
        if (size <= 0x27)
        {
            memcpy(self + 0x24 + size * 0x10, entry, 0x10);
        }
        *reinterpret_cast<u32 *>(self + 0x20) = size + 1;

        u8 * tiles = *reinterpret_cast<u8 **>(*reinterpret_cast<u8 **>(self + 0x1c) + 0x18);
        DrawTallMessageNumber(tiles + yPosition * 0x40 + 0x32, quantity, 0xa0, 0, 0x20);
        FillMessageTilemapRect(tiles + yPosition * 0x40 + 0x34, 0x20, 2, 2, 0, 0x20);

        yPosition += 2;
    }

    *reinterpret_cast<u16 *>(self + 0xc) = 0;
    *reinterpret_cast<u32 *>(self + 0x648) = 0x28;
    func_08075DB8(*reinterpret_cast<void **>(self + 0x1c), *reinterpret_cast<i16 *>(self + 0xc));
    func_08075E24(*reinterpret_cast<void **>(self + 0x1c), static_cast<i16>((yPosition + 8) * 8));

    *reinterpret_cast<void **>(animator) = vtable_unk_080E5A28;
}

#endif
