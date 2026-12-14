#include "prelude.h"
#include "item.hh"
#include "rucksack_item.hh"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_080962F0 runs the storage ingredient picker scene (the cooking-style
// grid over the fridge/storage contents). The cursor moves over a layout
// whose lower rows page through the storage grid eight slots at a time.
// While moving, the scene composes the highlighted item's text into the
// message window: unwrapped items show their description (food vs article);
// wrapped items compose a wrapped-prefix plus the item name truncated to
// the narrow field, though the composed string is computed into a scratch
// buffer and the plain item name is what the game actually displays (a
// quirk faithful to the retail binary). Pressing A on a storage cell moves
// the item into the 8-slot pending list when a free slot exists (articles
// must be discardable), pressing A on a pending slot removes it, START
// packs the pending list into the halfword id array at object+0x34a (food
// ids biased by 1, article ids by 0xac) and exits with result 1, B exits
// with result 2.
//
// Object layout:
//   +0x78        slot menu object, +0x80 message window, +0x94 audio object
//   +0x2e8/+0x308/+0x320  resource handle pairs
//   +0x2b90      storage page byte, +0x2ba0 storage item count
//   +0x2ba4      row occupancy bit table (bit 7-column per row)
//   +0x2ba7      per-page slot occupancy bitmask bytes (match bits)
//   +0x2bac      direct slot entries leading into the pending list
//   +0x2bb0      pending list (8 x u32 entries)
//   +0x34a       result id array (8 x u16), +0x35c occupancy bitmask
//   +0x360/+0x362 cursor x/y, +0x33d2 sub-scene result, +0x33d4 countdown
//
// States: 0 fade-in wait, 1 navigation/input, 2 sub-scene wait,
// 3 fade-out, 4 exit wait.

EC void HardwareContext_ForceBlank(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void *HardwareContext_GetDisplayRegisters(void *);
EC void *HardwareContext_GetFrameTasks(void *);
EC void ResourceHandle_Release(void *, u32);
EC u32 ResourceHandle_Allocate(void *);
EC void func_0809964C(void *);
EC void func_08096B88(void *);
EC u32 func_08096EE8(void *, RucksackItem *, u32, u32);
EC int func_08096FB4(void *, RucksackItem const *);
EC void func_08097114(void *, RucksackItem const *);
EC void func_08099ACC(void *);
EC void func_08097D38(void *);
EC void InventoryMenu_UpdateMessageWindow(void *);
EC void InventoryMenu_SetAnimatedSlotEntry(void *, u32, void *, u32, u32);
EC void AudioPlayer_StartSong(void *, u32);
EC void SetMessageWindowText(void *, char const *);
EC void SetMessageWindowTextOptions(void *, char const *, u32, u32);
EC void ClearMessageWindowButtonMask(void *, u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void *__builtin_new(u32);

EC u8 gUnk_086678A0[];
EC char gUnk_08100AC0[];
EC char gUnk_08100E28[];
EC u8 gInventorySpecialSlotPosition[][4];
EC u8 gDisplayFadeTaskVtable[];

static inline void RegisterFadeTask(void * object, u8 * fade)
{
    void * frameTasks = HardwareContext_GetFrameTasks(object);
    (*reinterpret_cast<void (**)(void *, u8 *)>(*reinterpret_cast<void ***>(*reinterpret_cast<void **>(static_cast<u8 *>(frameTasks) + 8)) + 4))(frameTasks, fade);
}

EC SECTION(".text.f3_080962F0") u32 func_080962F0(void * object) // 0x080962F0
{
    u8 * self = static_cast<u8 *>(object);
    u32 result = 0;
    u32 state = 0;
    char nameBuffer[0x80];
    char wrappedBuffer[8];
    nameBuffer[0] = 0;
    wrappedBuffer[0] = 0;

    HardwareContext_ForceBlank(object);
    u8 * handles[3] = { self + 0x2e8, self + 0x320, self + 0x308 };
    for (int i = 0; i < 3; i++)
    {
        ResourceHandle_Release(handles[i], *reinterpret_cast<u32 *>(handles[i] + 4));
        *reinterpret_cast<u32 *>(handles[i] + 4) = ResourceHandle_Allocate(handles[i]);
    }
    func_0809964C(object);
    u16 * registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    registers[0x50 / 2] = 0x3f;

    u8 * fade = static_cast<u8 *>(__builtin_new(0x10));
    registers = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    *reinterpret_cast<u32 *>(fade) = 0;
    *reinterpret_cast<u32 *>(fade + 4) = 0;
    *reinterpret_cast<void **>(fade + 8) = gDisplayFadeTaskVtable;
    DisplayFade_Initialize(fade + 0xc, registers);
    self[0x2b90] = 0;
    func_08096B88(object);

    u32 slotIndex = 0;
    int rowCounter = 1;
    u32 prevIndex = 0;
    u32 lastDrawn = 0xffffffff;
    *reinterpret_cast<u16 *>(self + 0x362) = 0xc8;
    DisplayFade_StartIn(fade + 0xc, 0x889, 1, 1);
    RegisterFadeTask(object, fade);
    self[0x33d2] = 2;
    u32 done = 0;

    for (;;)
    {
        HardwareContext_CommitFrame(object);
        HardwareContext_UpdateKeys(object);

        switch (state)
        {
        case 0:
            if (*reinterpret_cast<u32 *>(fade) == 0)
            {
                state = 1;
            }
            break;

        case 1:
        {
            // Cursor movement repeats until the cursor rests on an occupied
            // cell of the row bit table.
            for (;;)
            {
                bool moved = true;
                if ((HardwareContext_GetRepeatedKeys(object) & 0x300) != 0)
                {
                    slotIndex = slotIndex <= 3 ? 4 : 0;
                    rowCounter = 1;
                }
                else if ((HardwareContext_GetRepeatedKeys(object) & 0x10) != 0)
                {
                    slotIndex = slotIndex <= 6 ? slotIndex + 1 : 0;
                    prevIndex = slotIndex;
                }
                else if ((HardwareContext_GetRepeatedKeys(object) & 0x20) != 0)
                {
                    slotIndex = slotIndex > 0 ? slotIndex - 1 : 7;
                    prevIndex = slotIndex;
                }
                else if ((HardwareContext_GetRepeatedKeys(object) & 0x80) != 0)
                {
                    rowCounter++;
                    if (rowCounter > 2)
                    {
                        rowCounter = 0;
                        if (slotIndex > 3)
                        {
                            u8 * page = self + 0x2b90;
                            *page = *page <= 7 ? *page + 1 : 0;
                            func_08096B88(object);
                            if (*page == 0)
                            {
                                prevIndex = slotIndex;
                                slotIndex = 4;
                            }
                        }
                    }
                    else if (self[0x2b90] == 0 && rowCounter == 1)
                    {
                        u32 count = *reinterpret_cast<u32 *>(self + 0x2ba0);
                        slotIndex = prevIndex;
                        if (count <= 3 && count <= prevIndex - 4)
                        {
                            slotIndex = count + 3;
                        }
                    }
                }
                else if ((HardwareContext_GetRepeatedKeys(object) & 0x40) != 0)
                {
                    rowCounter--;
                    if (rowCounter < 0)
                    {
                        rowCounter = 2;
                        if (slotIndex > 3)
                        {
                            u8 * page = self + 0x2b90;
                            *page = *page != 0 ? *page - 1 : 8;
                            func_08096B88(object);
                            slotIndex = prevIndex;
                            if (*page == 0)
                            {
                                u32 count = *reinterpret_cast<u32 *>(self + 0x2ba0);
                                if (count <= 3 && count <= prevIndex - 4)
                                {
                                    slotIndex = count + 3;
                                }
                            }
                        }
                    }
                    else if (slotIndex > 3 && self[0x2b90] == 0 && rowCounter == 0)
                    {
                        prevIndex = slotIndex;
                        slotIndex = 4;
                    }
                }
                else
                {
                    moved = false;
                }

                if (moved)
                {
                    AudioPlayer_StartSong(self + 0x94, 0xcb);
                }
                if ((self[0x2ba4 + rowCounter] >> (7 - slotIndex) & 1) != 0)
                {
                    break;
                }
            }

            u32 cell;
            if (rowCounter != 0)
            {
                cell = (rowCounter - 1) * 4 + (slotIndex & 3) + 1;
            }
            else
            {
                cell = 0;
            }
            u32 rowOffset = ((slotIndex & 4) >> 2) * 15 * 8;
            u8 const * position = gInventorySpecialSlotPosition[cell];
            *reinterpret_cast<u16 *>(self + 0x360) = rowOffset + position[0];
            *reinterpret_cast<u16 *>(self + 0x362) = position[1];

            u32 drawnIndex = self[0x2b90] * 8 + rowCounter * 3 + slotIndex;
            if (drawnIndex != lastDrawn)
            {
                lastDrawn = drawnIndex;
                char const * text = 0;
                if (rowCounter != 0)
                {
                    RucksackItem item;
                    if (slotIndex > 3)
                    {
                        func_08096EE8(object, &item, self[0x2b90], cell - 1);
                    }
                    else
                    {
                        *reinterpret_cast<u32 *>(&item) = *reinterpret_cast<u32 *>(self + 0x2bac + cell * 4);
                    }

                    if (!item.IsEmpty())
                    {
                        if (item.IsWrapped())
                        {
                            // The wrapped composition is computed into the
                            // scratch buffer below, but retail displays the
                            // plain item name: the composed string is never
                            // used. Faithful to the original binary.
                            u32 prefix = strlen(gUnk_08100E28);
                            if (prefix > 7)
                            {
                                prefix = 7;
                            }
                            memcpy(wrappedBuffer, gUnk_08100E28, prefix);
                            wrappedBuffer[prefix] = 0;

                            char const * name;
                            if (item.GetKind() == RucksackItem::KIND_FOOD)
                            {
                                Food food = item.GetFood();
                                name = food.GetName();
                            }
                            else
                            {
                                Article article = item.GetArticle();
                                name = article.GetName();
                            }
                            u32 length = strlen(name);
                            if (length > 0x7f)
                            {
                                length = 0x7f;
                            }
                            memcpy(nameBuffer, name, length);
                            nameBuffer[length] = 0;

                            u32 room = 7 - strlen(wrappedBuffer);
                            if (room != 0)
                            {
                                u32 copy = strlen(nameBuffer);
                                if (copy > room)
                                {
                                    copy = room;
                                }
                                u32 end = strlen(wrappedBuffer);
                                memcpy(wrappedBuffer + end, nameBuffer, copy);
                                wrappedBuffer[end + copy] = 0;
                            }
                            text = nameBuffer;
                        }
                        else
                        {
                            if (item.GetKind() == RucksackItem::KIND_FOOD)
                            {
                                Food food = item.GetFood();
                                text = food.GetDesc();
                            }
                            else
                            {
                                Article article = item.GetArticle();
                                text = article.GetDesc();
                            }
                        }
                    }
                }

                if (text != 0)
                {
                    ClearMessageWindowButtonMask(self + 0x80, 4);
                    SetMessageWindowTextOptions(self + 0x80, text, 0, 0);
                }
                else
                {
                    SetMessageWindowText(self + 0x80, gUnk_08100AC0);
                }
            }

            if ((HardwareContext_GetPressedKeys(object) & 1) != 0)
            {
                if (rowCounter == 0)
                {
                    AudioPlayer_StartSong(self + 0x94, 0xc7);
                }
                else
                {
                    u32 cellIndex = (rowCounter - 1) * 4 + (slotIndex & 3);
                    if (slotIndex > 3)
                    {
                        RucksackItem item;
                        func_08096EE8(object, &item, self[0x2b90], cellIndex);
                        if ((self[0x2ba7 + self[0x2b90]] >> cellIndex & 1) != 0)
                        {
                            // Slot already contributes to the pending list:
                            // remove every matching entry.
                            func_08097114(object, &item);
                            AudioPlayer_StartSong(self + 0x94, 0xc5);
                        }
                        else
                        {
                            bool placed = false;
                            bool rejected = false;
                            for (int i = 0; i < 8; i++)
                            {
                                RucksackItem * pending = reinterpret_cast<RucksackItem *>(self + 0x2bb0 + i * 4);
                                if (!pending->IsEmpty())
                                {
                                    continue;
                                }
                                if (item.IsEmpty() || item.IsWrapped())
                                {
                                    rejected = true;
                                    break;
                                }
                                if (item.GetKind() == RucksackItem::KIND_FOOD)
                                {
                                    Food food = item.GetFood();
                                    u32 icon = food.GetIconId();
                                    *pending = item;
                                    InventoryMenu_SetAnimatedSlotEntry(*reinterpret_cast<void **>(self + 0x78), i, gUnk_086678A0, icon, 1);
                                    func_08096FB4(object, &item);
                                    placed = true;
                                }
                                else
                                {
                                    Article article = item.GetArticle();
                                    if (!article.CanBeDiscarded())
                                    {
                                        rejected = true;
                                        break;
                                    }
                                    u32 icon = article.GetIconId();
                                    *pending = item;
                                    InventoryMenu_SetAnimatedSlotEntry(*reinterpret_cast<void **>(self + 0x78), i, gUnk_086678A0, icon, 1);
                                    func_08096FB4(object, &item);
                                    placed = true;
                                }
                                break;
                            }
                            AudioPlayer_StartSong(self + 0x94, placed != 0 && rejected == 0 ? 0xc5 : 0xc7);
                        }
                    }
                    else
                    {
                        RucksackItem * slotItem = reinterpret_cast<RucksackItem *>(self + 0x2bb0 + cellIndex * 4);
                        if (!slotItem->IsEmpty())
                        {
                            func_08097114(object, slotItem);
                            SetMessageWindowText(self + 0x80, gUnk_08100AC0);
                            AudioPlayer_StartSong(self + 0x94, 0xc5);
                        }
                        else
                        {
                            AudioPlayer_StartSong(self + 0x94, 0xc7);
                        }
                    }
                }
            }
            else if ((HardwareContext_GetPressedKeys(object) & 2) != 0)
            {
                result = 2;
                state = 3;
                SetMessageWindowText(self + 0x80, gUnk_08100AC0);
                AudioPlayer_StartSong(self + 0x94, 0xc6);
            }
            else if ((HardwareContext_GetPressedKeys(object) & 8) != 0)
            {
                // START packs the pending list: writes one id halfword per
                // occupied slot into the result array (food ids biased by 1,
                // article ids by 0xac), zero-fills the rest, and exits.
                u32 count = 0;
                self[0x35c] = 0;
                for (int i = 0; i < 8; i++)
                {
                    RucksackItem * slotItem = reinterpret_cast<RucksackItem *>(self + 0x2bb0 + i * 4);
                    if (slotItem->IsEmpty())
                    {
                        continue;
                    }
                    u32 id;
                    if (slotItem->GetKind() == RucksackItem::KIND_FOOD)
                    {
                        Food food = slotItem->GetFood();
                        id = food.GetId() + 1;
                    }
                    else
                    {
                        Article article = slotItem->GetArticle();
                        id = article.GetId() + 0xac;
                    }
                    reinterpret_cast<u16 *>(self + 0x34a)[count] = id;
                    self[0x35c] |= 1 << count;
                    count += 1;
                }
                if (count != 0)
                {
                    for (u32 i = count; i <= 7; i++)
                    {
                        reinterpret_cast<u16 *>(self + 0x34a)[i] = 0;
                    }
                    SetMessageWindowText(self + 0x80, gUnk_08100AC0);
                    result = 1;
                    state = 3;
                    AudioPlayer_StartSong(self + 0x94, 0xc5);
                }
                else
                {
                    *reinterpret_cast<u16 *>(self + 0x33d4) = 0xa;
                    self[0x33d2] = 0;
                    AudioPlayer_StartSong(self + 0x94, 0xc7);
                    state = 2;
                }
            }
            break;
        }

        case 2:
            if (*reinterpret_cast<i8 *>(self + 0x33d2) == 2)
            {
                lastDrawn = 0xffffffff;
                state = 1;
            }
            break;

        case 3:
            DisplayFade_StartOut(fade + 0xc, 0x889, 1, 1);
            RegisterFadeTask(object, fade);
            state = 4;
            break;

        case 4:
            if (*reinterpret_cast<u32 *>(fade) == 0)
            {
                done = 1;
            }
            break;
        }

        func_08099ACC(object);
        InventoryMenu_UpdateMessageWindow(object);
        func_08097D38(object);
        if (done != 0)
        {
            break;
        }
    }

    u8 * releaseHandles[3] = { self + 0x2e8, self + 0x320, self + 0x308 };
    for (int i = 0; i < 3; i++)
    {
        ResourceHandle_Release(releaseHandles[i], *reinterpret_cast<u32 *>(releaseHandles[i] + 4));
        *reinterpret_cast<u32 *>(releaseHandles[i] + 4) = 0;
    }
    if (fade != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(fade + 8);
        (*reinterpret_cast<void (**)(u8 *, u32)>(vtable + 3))(fade, 3);
    }
    return result;
}

#endif
