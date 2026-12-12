#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080989DC initializes the inventory menu: it replaces the left and
// right slot panels with freshly allocated ones, marks the animated slots
// selected by the bitmask at object+0x330, converts the item-id array passed
// in arg1 into rucksack slot words at object+0x2bb0 (foods for ids up to
// 0xab, articles above), fills the right panel icons, tracks which slots are
// usable in the object+0x35c bitmask, and uploads the icon palette.

EC void InventoryMenu_InitializeMessageDisplay(void *);
EC void *HardwareContext_GetDmaQueue(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void *__builtin_new(u32);
EC void *InventoryMenu_InitializeSlotPanel(void *, void *, void *, u32, void const *, u8);
EC void InventoryMenu_RedrawLeftSlotPanel(void *);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void const *, u32, u32);
EC void *InventoryMenu_InitializeResourceSlotPanel(void *, void *, void *, u32, void const *, u8);
EC void InventoryMenu_RedrawRightSlotPanel(void *);
EC void InventoryMenu_SetAnimatedResourceSlotEntry(void *, u32, void const *, u32, u32);
EC void __12RucksackItem(u32 *);
EC void __12RucksackItemG4Food(u32 *, u32);
EC void __12RucksackItemG7Article(u32 *, u32);
EC void __4FoodUi(u8 *, u32);
EC u32 GetIconId__C4Food(u8 *);
EC void __7ArticleUi(u8 *, u32);
EC u32 GetIconId__C7Article(u8 *);
EC i16 func_08096FB4(void *, void *);
EC u32 ResourceHandle_GetIndex(void *);
EC void Dma3_Copy(void const *, void const *, u32);

EC u8 gUnk_08101020[];
EC u8 gUnk_0810102C[];
EC u8 gUnk_08100AC2[];
EC u8 gUnk_086678A0[];

// Destructor-call helper for the panel replacement dance: calls the vtable+8
// method with (object, 3) exactly like the original.
static SECTION(".text.f3_080989DC") void DestroyPanel080989DC(void * panel)
{
    if (panel != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(reinterpret_cast<u8 *>(panel) + 0x210);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(panel, 3);
    }
}

EC SECTION(".text.f3_080989DC") void func_080989DC(void * object, u16 * itemIds)
{
    u8 * self = static_cast<u8 *>(object);
    InventoryMenu_InitializeMessageDisplay(object);

    // Left slot panel.
    DestroyPanel080989DC(*reinterpret_cast<void **>(self + 0x78));
    *reinterpret_cast<void **>(self + 0x78) = 0;
    void * memory = __builtin_new(0x29c);
    void * dmaQueue = HardwareContext_GetDmaQueue(object);
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    void * panel = InventoryMenu_InitializeSlotPanel(memory, dmaQueue, frameTasks, 8, gUnk_08101020, 0);
    if (panel != *reinterpret_cast<void **>(self + 0x78))
    {
        DestroyPanel080989DC(*reinterpret_cast<void **>(self + 0x78));
    }
    *reinterpret_cast<void **>(self + 0x78) = panel;
    InventoryMenu_RedrawLeftSlotPanel(panel);

    for (u32 i = 0; i <= 7; i++)
    {
        if (((*reinterpret_cast<u16 *>(self + 0x330) >> i) & 1) != 0)
        {
            InventoryMenu_SetAnimatedSlotEntry(panel, i, gUnk_086678A0, reinterpret_cast<u16 *>(gUnk_08100AC2)[i], 1);
        }
    }

    // Right resource slot panel.
    DestroyPanel080989DC(*reinterpret_cast<void **>(self + 0x7c));
    *reinterpret_cast<void **>(self + 0x7c) = 0;
    memory = __builtin_new(0x32c);
    dmaQueue = HardwareContext_GetDmaQueue(object);
    frameTasks = HardwareContext_GetFrameTasks(object);
    void * resourcePanel = InventoryMenu_InitializeResourceSlotPanel(memory, dmaQueue, frameTasks, 8, gUnk_0810102C, 0);
    if (resourcePanel != *reinterpret_cast<void **>(self + 0x7c))
    {
        DestroyPanel080989DC(*reinterpret_cast<void **>(self + 0x7c));
    }
    *reinterpret_cast<void **>(self + 0x7c) = resourcePanel;
    InventoryMenu_RedrawRightSlotPanel(resourcePanel);

    u32 emptyItem;
    __12RucksackItem(&emptyItem);
    *reinterpret_cast<u8 *>(self + 0x35d) = 0;
    *reinterpret_cast<u8 *>(self + 0x35c) = 0;

    // Convert the eight item ids into rucksack slot words and panel icons.
    u32 * slots = reinterpret_cast<u32 *>(self + 0x2bb0);
    for (u32 i = 0; i <= 7; i++)
    {
        u32 id = itemIds[1 + i];
        u32 item;
        u32 icon;
        if (id == 0)
        {
            __12RucksackItem(&item);
            slots[i] = item;
            continue;
        }
        if (id <= 0xab)
        {
            u8 food[8] = {};
            __4FoodUi(food, id - 1);
            u32 packed = food[0] | (food[1] << 8) | (food[2] << 0x10);
            __12RucksackItemG4Food(&item, packed);
            u8 iconFood[8] = {};
            __4FoodUi(iconFood, id - 1);
            icon = GetIconId__C4Food(iconFood);
        }
        else
        {
            u8 article[8] = {};
            __7ArticleUi(article, id - 0xac);
            __12RucksackItemG7Article(&item, article[0]);
            u8 iconArticle[8] = {};
            __7ArticleUi(iconArticle, id - 0xac);
            icon = GetIconId__C7Article(iconArticle);
        }
        InventoryMenu_SetAnimatedResourceSlotEntry(resourcePanel, i, gUnk_086678A0, static_cast<u16>(icon), 1);
        slots[i] = item;
        if (func_08096FB4(object, &item) != -1)
        {
            *reinterpret_cast<u8 *>(self + 0x35c) |= static_cast<u8>(1 << i);
        }
        else
        {
            *reinterpret_cast<u8 *>(self + 0x35d) = 1;
        }
    }

    // Render the first icon frame through the animator at object+0xf8 and
    // upload its palette data at the resource-handle indexed position.
    u8 rendered[0x20] = {};
    u8 ** instance = *reinterpret_cast<u8 ***>(self + 0xf8);
    void ** vtable = *reinterpret_cast<void ***>(instance);
    (*reinterpret_cast<void (**)(u8 **, u32)>(vtable + 3))(instance, 1);
    u16 frame = *reinterpret_cast<u16 *>(instance[0x16]);
    (*reinterpret_cast<void (**)(u8 **, u8 *, u16)>(vtable + 4))(instance, rendered, frame);

    u32 data = *reinterpret_cast<u32 *>(rendered + 0x10);
    u32 length = 0;
    if (data != 0)
    {
        length = *reinterpret_cast<u16 *>(rendered + 0x14);
    }
    u32 index = ResourceHandle_GetIndex(*reinterpret_cast<void **>(self + 0x324));
    Dma3_Copy(reinterpret_cast<const void *>(data), reinterpret_cast<const void *>(index * 0x20 + 0x05000200), length);
}

#endif
