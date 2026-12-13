#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08092A70 handles the inventory-menu discard interaction for one slot.
// Slots 0-8 are tool slots: tools can never be discarded, so a non-empty
// slot shows the cannot-discard message. Slot 9 is the held-item slot with
// per-kind rules (including the article discardability check). Higher slots
// are rucksack item slots, which prompt for confirmation unless the item is
// empty, wrapped, or not discardable. State at object+0x108: 1 = confirm
// prompt open, 2 = informational message open. Song 0xc7 is the error buzzer.

EC u32 IsEmpty__C9ToolStack(void const *);
EC u32 IsEmpty__C12RucksackItem(void const *);
EC u32 IsWrapped__C12RucksackItem(void const *);
EC u32 GetKind__C12RucksackItem(void const *);
EC u32 GetArticle__C12RucksackItem(void const *);
EC int GetInventoryGridCellIndex(void *, int, int);
EC void const * GetToolAt__8RucksackUi(void *, u32);
EC void const * GetItemAt__8RucksackUi(void *, u32);
EC u32 func_0800F190(void const *);
EC u32 func_0800F204(void const *);
EC u32 func_0800F258(void const *);
EC u32 func_0800F388(void const *);
EC u32 CanBeDiscarded__C7Article(void const *);
EC void SetMessageWindowTextOptions(void *, void const *, u32, u32);
EC void SetMessageWindowPortrait(void *, u32);
EC void ConfigureMessageWindowPromptChoices(void *, void const *, void const *, void const *, u32, u32, u32);
EC void AudioPlayer_StartSong(void *, u32);

EC u8 gUnk_081003F4[];
EC u8 gUnk_08100420[];
EC u8 gUnk_08100430[];
EC u8 gUnk_08100434[];
EC u8 gUnk_08100438[];

EC SECTION(".text.f3_08092A70") void func_08092A70(void * object, u32 slot)
{
    u8 * self = static_cast<u8 *>(object);
    void * window = self + 0x80;
    u32 * state = reinterpret_cast<u32 *>(self + 0x108);
    if (slot == 0)
    {
        void * stack = *reinterpret_cast<void **>(self + 0xfc);
        if (IsEmpty__C9ToolStack(stack) != 0)
        {
            AudioPlayer_StartSong(self + 0xc, 0xc7);
            return;
        }
        SetMessageWindowTextOptions(window, gUnk_081003F4, 0, 0);
        SetMessageWindowPortrait(window, 0x43);
        *state = 2;
        AudioPlayer_StartSong(self + 0xc, 0xc7);
        return;
    }
    if (slot <= 8)
    {
        void * rucksack = *reinterpret_cast<void **>(self + 0x104);
        int index = GetInventoryGridCellIndex(object, slot, 0);
        u8 toolCopy[2];
        memcpy(toolCopy, GetToolAt__8RucksackUi(rucksack, index), 2);
        if (IsEmpty__C9ToolStack(toolCopy) != 0)
        {
            AudioPlayer_StartSong(self + 0xc, 0xc7);
            return;
        }
        SetMessageWindowTextOptions(window, gUnk_081003F4, 0, 0);
        SetMessageWindowPortrait(window, 0x43);
        *state = 2;
        AudioPlayer_StartSong(self + 0xc, 0xc7);
        return;
    }
    if (slot == 9)
    {
        void * held = *reinterpret_cast<void **>(self + 0x100);
        if (func_0800F190(held) != 0)
        {
            AudioPlayer_StartSong(self + 0xc, 0xc7);
            return;
        }
        u32 kind = func_0800F204(held);
        if (kind == 0 || kind == 1)
        {
            if (func_0800F388(held) != 0)
            {
                SetMessageWindowTextOptions(window, gUnk_081003F4, 0, 0);
                SetMessageWindowPortrait(window, 0x43);
                *state = 2;
                AudioPlayer_StartSong(self + 0xc, 0xc7);
                return;
            }
            if (kind == 1)
            {
                u8 articleByte[1];
                articleByte[0] = func_0800F258(held);
                if ((CanBeDiscarded__C7Article(articleByte) ^ 1) != 0)
                {
                    SetMessageWindowTextOptions(window, gUnk_081003F4, 0, 0);
                    SetMessageWindowPortrait(window, 0x43);
                    *state = 2;
                    AudioPlayer_StartSong(self + 0xc, 0xc7);
                    return;
                }
            }
            ConfigureMessageWindowPromptChoices(window, gUnk_08100420, gUnk_08100430, gUnk_08100434, 0, 0, 0);
            SetMessageWindowPortrait(window, 0x43);
            *state = 1;
            return;
        }
        if (kind == 2)
        {
            SetMessageWindowTextOptions(window, gUnk_08100438, 0, 0);
            SetMessageWindowPortrait(window, 0x45);
            *state = kind;
            AudioPlayer_StartSong(self + 0xc, 0xc7);
        }
        return;
    }

    void * rucksack = *reinterpret_cast<void **>(self + 0x104);
    int index = GetInventoryGridCellIndex(object, slot, 0);
    u32 itemCopy[1];
    itemCopy[0] = *reinterpret_cast<u32 const *>(GetItemAt__8RucksackUi(rucksack, index));
    if (IsEmpty__C12RucksackItem(itemCopy) != 0)
    {
        AudioPlayer_StartSong(self + 0xc, 0xc7);
        return;
    }
    if (IsWrapped__C12RucksackItem(itemCopy) != 0)
    {
        SetMessageWindowTextOptions(window, gUnk_081003F4, 0, 0);
        SetMessageWindowPortrait(window, 0x43);
        *state = 2;
        AudioPlayer_StartSong(self + 0xc, 0xc7);
        return;
    }
    u32 zero = 0;
    if (GetKind__C12RucksackItem(itemCopy) == 0)
    {
        ConfigureMessageWindowPromptChoices(window, gUnk_08100420, gUnk_08100430, gUnk_08100434, zero, zero, zero);
        SetMessageWindowPortrait(window, 0x43);
        *state = 1;
        return;
    }
    u8 article = GetArticle__C12RucksackItem(itemCopy);
    u8 articleByte[1];
    articleByte[0] = article;
    if ((CanBeDiscarded__C7Article(articleByte) ^ 1) == 0)
    {
        ConfigureMessageWindowPromptChoices(window, gUnk_08100420, gUnk_08100430, gUnk_08100434, zero, zero, zero);
        SetMessageWindowPortrait(window, 0x43);
        *state = 1;
        return;
    }
    SetMessageWindowTextOptions(window, gUnk_081003F4, 0, 0);
    SetMessageWindowPortrait(window, 0x43);
    *state = 2;
    AudioPlayer_StartSong(self + 0xc, 0xc7);
}

#endif
