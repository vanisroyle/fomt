#include "g5_inventory.hh"
EC int HardwareContext_GetPressedKeys(void *);
EC int HardwareContext_GetHeldKeys(void *);
EC int HardwareContext_GetRepeatedKeys(void *);
EC void AudioPlayer_StartSong(void *, u32);
EC void func_08075C88(void *, int);
static inline void PlayNavigationSound(u8 * menu)
{
    AudioPlayer_StartSong(menu + 0x18, 0xcb);
}
EC SECTION(".text.g5_080C9020") void InventoryMenu_UpdateInput(u8 * input, u32 layout)
{
    register u8 * menu asm("r4") = input;
    asm volatile("" : "+l"(menu));
    i32 bottom_row = 40;
    switch (layout)
    {
        case 0:
            bottom_row = 40;
            break;
        case 1:
            break;
        case 2:
            bottom_row = 56;
            break;
        case 3:
            bottom_row = 72;
            break;
        default:
            bottom_row = 88;
            break;
    }

    register u8 * action_pending asm("r3");
    register u8 * action_previous asm("r0");
    register u32 action_zero asm("r2");
    register u32 b_offset asm("r0");
    register u32 b_value asm("r1");
    register u32 default_zero asm("r3");
    register u32 vertical_cap asm("r2");
    register i32 vertical_selection asm("r0");
    register u32 horizontal_cap asm("r3");
    register i32 horizontal_selection asm("r0");
    register i32 * horizontal_target asm("r1");
    register i32 horizontal_value asm("r0");
    register i32 * shoulder_row_pointer asm("r1");
    register i32 shoulder_row asm("r0");

    {
        register u32 offset asm("r0") = 0x6a1;
        register u8 * destination asm("r1") = menu + offset;
        register u32 value asm("r0") = *destination;
        if (value)
        {
            register u32 pending_offset asm("r2") = 0x6a0;
            {
                register u8 * pending asm("r0") = menu + pending_offset;
                value = *pending;
            }
            if (!value)
                goto StoreA;
        }
        value = HardwareContext_GetPressedKeys(menu);
        {
            register u32 key asm("r1") = 1;
            value &= key;
            if (!value)
                goto AfterA;
        }
        {
            register u32 pending_offset asm("r0") = 0x6a0;
            asm volatile("" : "+l"(pending_offset));
            destination = menu + pending_offset;
            value = 1;
        }
    StoreA:
        *destination = value;
    AfterA:;
    }
    {
        register u32 offset asm("r2") = 0x6a3;
        register u8 * destination asm("r1") = menu + offset;
        register u32 value asm("r0") = *destination;
        if (value)
        {
            offset -= 1;
            {
                register u8 * pending asm("r0") = menu + offset;
                value = *pending;
            }
            if (!value)
                goto StoreB;
        }
        value = HardwareContext_GetPressedKeys(menu);
        {
            register u32 key asm("r1") = 2;
            value &= key;
            if (!value)
                goto AfterB;
        }
        {
            register u32 pending_offset asm("r0") = 0x6a2;
            asm volatile("" : "+l"(pending_offset));
            destination = menu + pending_offset;
            value = 1;
        }
    StoreB:
        *destination = value;
    AfterB:;
    }
    u32 held = (u16)HardwareContext_GetHeldKeys(menu);
    {
        register u32 offset asm("r2") = 0x680;
        asm volatile("" : "+l"(offset));
        register i32 * steps asm("r1") = (i32 *)(menu + offset);
        register i32 count asm("r0") = *steps;
        if (count)
        {

            if (count > 0)
            {
                register u32 scroll asm("r0") = *(u16 *)(menu + 12);
                scroll += 4;
                *(u16 *)(menu + 12) = scroll;
                count = *steps - 1;
            }
            else
            {
                register u32 scroll asm("r0") = *(u16 *)(menu + 12);
                scroll -= 4;
                *(u16 *)(menu + 12) = scroll;
                count = *steps + 1;
            }
            *steps = count;
            goto NotifyScroll;
        }
    }

    if (({
            register u32 result asm("r6") = 0;
            register u32 query asm("r0") = HardwareContext_GetRepeatedKeys(menu);
            register u32 mask asm("r1") = 64;
            query &= mask;
            u32 active = query;
            if (active)
            {
                register u32 excluded asm("r0") = 959;
                excluded &= held;
                if (!excluded)
                    result = 1;
            }
            result;
        }))
    {

        {
            register u32 offset asm("r0") = 0x6a0;
            asm volatile("" : "+l"(offset));
            register u8 * pending asm("r5") = menu + offset;
            register u32 a_value asm("r3") = *pending;
            if (a_value)
            {
                register u32 previous_offset asm("r1") = 0x6a1;
                asm volatile("" : "+l"(previous_offset));
                register u8 * previous asm("r0") = menu + previous_offset;
                register u32 zero asm("r2") = 0;
                register u32 one asm("r1") = 1;
                *previous = one;
                *pending = zero;
                goto Return;
            }

            {
                register u32 previous_offset asm("r2") = 0x6a1;
                asm volatile("" : "+l"(previous_offset));
                register u8 * previous asm("r0") = menu + previous_offset;
                *previous = a_value;
            }
            {
                register u32 pending_offset asm("r0") = 0x6a2;
                pending = menu + pending_offset;
            }
            vertical_cap = *pending;
            if (vertical_cap)
            {
                register u32 previous_offset asm("r2") = 0x6a3;
                register u8 * previous asm("r1") = menu + previous_offset;
                register u32 one asm("r0") = 1;
                *previous = one;
                *pending = a_value;
                goto Return;
            }

            {
                register u32 previous_offset asm("r1") = 0x6a3;
                register u8 * previous asm("r0") = menu + previous_offset;
                *previous = vertical_cap;
            }
        }

        {
            register u32 offset asm("r0") = 0x648;
            register i32 * row_pointer asm("r1") = (i32 *)(menu + offset);
            register i32 row asm("r0") = *row_pointer;
            if (row > 40)
            {
                {
                    register i32 next_row asm("r0");
                    if (row == 56)
                        goto UpRow40;

                    if (row <= 56)
                        goto UpRowDone;
                    if (row == 72)
                        goto UpRow56;
                    if (row == 88)
                        goto UpRow72;
                    goto UpRowDone;
                UpRow40:
                    next_row = 40;
                    goto UpRowStore;
                UpRow56:
                    next_row = 56;
                    goto UpRowStore;
                UpRow72:
                    next_row = 72;
                UpRowStore:
                    *row_pointer = next_row;
                UpRowDone:;
                }
                vertical_selection = *(i32 *)(menu + 16) - 1;
                goto VerticalRowCommit;
            }
        }
        {

            register i32 scroll asm("r0") = *(i16 *)(menu + 12);
            if (scroll <= 0)
                goto VerticalClamp;
        }
        {
            register u32 offset asm("r2") = 0x680;
            register i32 * steps asm("r1") = (i32 *)(menu + offset);
            register i32 value asm("r0") = 4;
            value = -value;
            *steps = value;
            vertical_selection = *(i32 *)(menu + 16) - 1;
            goto VerticalScrollCommit;
        }
    }

    if (({
            register u32 result asm("r6") = 0;
            register u32 query asm("r0") = HardwareContext_GetRepeatedKeys(menu);
            register u32 mask asm("r1") = 128;
            query &= mask;
            u32 active = query;
            if (active)
            {
                register u32 excluded asm("r0") = 895;
                excluded &= held;
                if (!excluded)
                    result = 1;
            }
            result;
        }))
    {
        {
            register u32 offset asm("r0") = 0x6a0;
            action_pending = menu + offset;
            action_zero = *action_pending;
        }
        if (action_zero)
            goto ResolveA;
        {
            register u32 offset asm("r1") = 0x6a1;
            register u8 * previous asm("r0") = menu + offset;
            *previous = action_zero;
        }
        b_offset = 0x6a2;
        action_pending = menu + b_offset;
        b_value = *action_pending;
        if (b_value)
            goto CommitB;
        {
            register u32 offset asm("r2") = 0x6a3;
            register u8 * previous asm("r0") = menu + offset;
            *previous = b_value;
        }

        {
            register u8 * state asm("r0") = *(u8 **)(menu + 0x1c);

            register u32 height asm("r0") = *(i16 *)(state + 14);
            height -= 160;
            height <<= 16;
            vertical_cap = height >> 16;
        }
        {
            register u32 offset asm("r0") = 0x648;
            register i32 * row_pointer asm("r1") = (i32 *)(menu + offset);
            register i32 row asm("r0") = *row_pointer;
            if (row < bottom_row)
            {
                switch (row)
                {
                    case 40:
                        *row_pointer = 56;
                        break;
                    case 56:
                        *row_pointer = 72;
                        break;
                    case 72:
                        *row_pointer = 88;
                        break;
                }
                vertical_selection = *(i32 *)(menu + 16) + 1;
                goto VerticalRowCommit;
            }
        }
        goto VerticalEdge;
    VerticalRowCommit:
        *(i32 *)(menu + 16) = vertical_selection;
        PlayNavigationSound(menu);
        goto NotifyScroll;
    VerticalEdge:
    {

        register i32 scroll asm("r1") = *(i16 *)(menu + 12);
        register i32 limit asm("r0") = (i16)vertical_cap;
        if (scroll < limit)
            goto ScrollDown;
    }
    VerticalClamp:
        *(u16 *)(menu + 12) = vertical_cap;
        goto NotifyScroll;
    ScrollDown:
    {
        register u32 offset asm("r2") = 0x680;
        register i32 * steps asm("r1") = (i32 *)(menu + offset);
        register i32 value asm("r0") = 4;
        *steps = value;
        vertical_selection = *(i32 *)(menu + 16) + 1;
    }
    VerticalScrollCommit:
        *(i32 *)(menu + 16) = vertical_selection;
        PlayNavigationSound(menu);
    NotifyScroll:
        func_08075C88(*(void **)(menu + 0x1c), (*(i16 *)(menu + 12)));
        goto Return;
    }
RightKey:

    if (({
            register u32 result asm("r6") = 0;
            register u32 query asm("r0") = HardwareContext_GetRepeatedKeys(menu);
            register u32 mask asm("r1") = 16;
            query &= mask;
            u32 active = query;
            if (active)
            {
                register u32 excluded asm("r0") = 1007;
                excluded &= held;
                if (!excluded)
                    result = 1;
            }
            result;
        }))
    {
        {
            register u32 offset asm("r0") = 0x6a0;
            action_pending = menu + offset;
            action_zero = *action_pending;
        }
        if (action_zero)
            goto ResolveA;
        {
            register u32 offset asm("r1") = 0x6a1;
            register u8 * previous asm("r0") = menu + offset;
            *previous = action_zero;
        }
        b_offset = 0x6a2;
        action_pending = menu + b_offset;
        b_value = *action_pending;
        if (b_value)
            goto CommitB;
        {
            register u32 offset asm("r2") = 0x6a3;
            register u8 * previous asm("r0") = menu + offset;
            *previous = b_value;
        }

        {
            register u8 * state asm("r0") = *(u8 **)(menu + 0x1c);
            register u32 height asm("r0") = *(i16 *)(state + 14);
            height -= 160;
            height <<= 16;
            horizontal_cap = height >> 16;
        }
        {
            register u32 offset asm("r0") = 0x648;
            register i32 * row_pointer asm("r2") = (i32 *)(menu + offset);
            register i32 row asm("r1") = *row_pointer;
            if (row < 72)
            {
                {
                    register i32 next_row asm("r0");
                    switch (row)
                    {
                        case 40:
                            next_row = 56;
                            goto RightFirstStore;
                        case 56:
                            next_row = 72;
                            goto RightFirstStore;
                        case 72:
                            next_row = 88;
                            goto RightFirstStore;
                        default:
                            goto RightFirstDone;
                    }
                RightFirstStore:
                    *row_pointer = next_row;
                RightFirstDone:;
                }
                {
                    register u32 reload_offset asm("r1") = 0x648;
                    row_pointer = (i32 *)(menu + reload_offset);
                    row = *row_pointer;
                }
                if (row > bottom_row)
                {
                    if (row == 56)
                        goto RightFirstUndoRow40;
                    if (row <= 56)
                        goto Return;
                    if (row == 72)
                        goto RightFirstUndoRow56;
                    if (row == 88)
                        goto RightFirstUndoRow72;
                    goto Return;
                RightFirstUndoRow40:
                {
                    register i32 next_row asm("r0") = 40;
                    *row_pointer = next_row;
                    goto Return;
                }
                RightFirstUndoRow56:
                {
                    register i32 next_row asm("r0") = 56;
                    *row_pointer = next_row;
                    goto Return;
                }
                RightFirstUndoRow72:
                {
                    register i32 next_row asm("r0") = 72;
                    *row_pointer = next_row;
                    goto Return;
                }
                }
                {
                    register i32 selected asm("r0") = *(i32 *)(menu + 16);
                    selected += 1;
                    *(i32 *)(menu + 16) = selected;
                }
                {
                    register i32 next_row asm("r0");
                    switch (row)
                    {
                        case 40:
                            next_row = 56;
                            goto RightSecondStore;
                        case 56:
                            next_row = 72;
                            goto RightSecondStore;
                        case 72:
                            next_row = 88;
                            goto RightSecondStore;
                        default:
                            goto RightSecondDone;
                    }
                RightSecondStore:
                    *row_pointer = next_row;
                RightSecondDone:;
                }
                {
                    register u32 reload_offset asm("r2") = 0x648;
                    register i32 * last_pointer asm("r1") = (i32 *)(menu + reload_offset);
                    register i32 last_row asm("r0") = *last_pointer;
                    if (last_row > bottom_row)
                    {
                        if (last_row == 56)
                            goto RightSecondUndoRow40;
                        if (last_row <= 56)
                            goto HorizontalTone;
                        if (last_row == 72)
                            goto RightSecondUndoRow56;
                        if (last_row == 88)
                            goto RightSecondUndoRow72;
                        goto HorizontalTone;
                    RightSecondUndoRow40:
                    {
                        register i32 next_row asm("r0") = 40;
                        *last_pointer = next_row;
                        goto HorizontalTone;
                    }
                    RightSecondUndoRow56:
                    {
                        register i32 next_row asm("r0") = 56;
                        *last_pointer = next_row;
                        goto HorizontalTone;
                    }
                    RightSecondUndoRow72:
                    {
                        register i32 next_row asm("r0") = 72;
                        *last_pointer = next_row;
                        goto HorizontalTone;
                    }
                    }
                }
                horizontal_selection = *(i32 *)(menu + 16);
                asm volatile("" : "+l"(horizontal_selection));
                horizontal_selection += 1;
                goto HorizontalCommit;
            }
            else if (row == 72)
            {
                {
                    register i32 next_row asm("r0") = 88;
                    *row_pointer = next_row;
                    if (next_row > bottom_row)
                    {
                        *row_pointer = row;
                        goto HorizontalTone;
                    }
                }
                {
                    register i32 scroll asm("r1") = *(i16 *)(menu + 12);
                    asm volatile("@ pointer %0, scroll %1" : "+l"(row_pointer), "+l"(scroll));
                    register i32 limit asm("r0") = (i16)horizontal_cap;
                    if (scroll < limit)
                        goto RightScrollFour;
                }
                *(u16 *)(menu + 12) = horizontal_cap;
                horizontal_selection = *(i32 *)(menu + 16);
                asm volatile("" : "+l"(horizontal_selection));
                horizontal_selection += 1;
                goto HorizontalCommit;
            RightScrollFour:
            {
                register u32 offset asm("r2") = 0x680;
                horizontal_target = (i32 *)(menu + offset);
                horizontal_value = 4;
                *horizontal_target = horizontal_value;
                horizontal_selection = *(i32 *)(menu + 16);
                asm volatile("" : "+l"(horizontal_selection));
                horizontal_selection += 2;
                goto HorizontalCommit;
            }
            }
            else
            {
                register i32 scroll asm("r1") = *(i16 *)(menu + 12);
                asm volatile("@ %0 %1" : "+l"(row_pointer), "+l"(scroll));
                register i32 limit asm("r0") = (i16)horizontal_cap;
                asm volatile("cmp %0, %1\n\tbge .LInventoryNavigationClamp" : "+l"(scroll), "+l"(limit) : : "cc", "memory");
                scroll = *(i16 *)(menu + 12);
                limit -= 16;
                if (scroll < limit)
                    goto RightScrollEight;
                {
                    register u32 offset asm("r0") = 0x680;
                    asm volatile("" : "+l"(offset));
                    horizontal_target = (i32 *)(menu + offset);
                    horizontal_value = 4;
                    *horizontal_target = horizontal_value;
                    horizontal_selection = *(i32 *)(menu + 16) + 1;
                    goto HorizontalCommit;
                }
            RightScrollEight:
            {
                register u32 offset asm("r2") = 0x680;
                asm volatile("" : "+l"(offset));
                horizontal_target = (i32 *)(menu + offset);
                horizontal_value = 8;
                *horizontal_target = horizontal_value;
                horizontal_selection = *(i32 *)(menu + 16) + 2;
                goto HorizontalCommit;
            }
            }
        }
    }

    if (({
            register u32 result asm("r6") = 0;
            register u32 query asm("r0") = HardwareContext_GetRepeatedKeys(menu);
            register u32 mask asm("r1") = 32;
            query &= mask;
            u32 active = query;
            if (active)
            {
                register u32 excluded asm("r0") = 991;
                excluded &= held;
                if (!excluded)
                    result = 1;
            }
            result;
        }))
    {
        {
            register u32 offset asm("r0") = 0x6a0;
            asm volatile("" : "+l"(offset));
            action_pending = menu + offset;
            action_zero = *action_pending;
        }
        if (action_zero)
            goto ResolveA;
        {
            register u32 offset asm("r1") = 0x6a1;
            asm volatile("" : "+l"(offset));
            register u8 * previous asm("r0") = menu + offset;
            *previous = action_zero;
        }
        {
            register u32 offset asm("r0") = 0x6a2;
            register u8 * pending asm("r5") = menu + offset;
            horizontal_cap = *pending;
            if (horizontal_cap)
            {
                offset += 1;
                register u8 * previous asm("r1") = menu + offset;
                register u32 one asm("r0") = 1;
                *previous = one;
                *pending = action_zero;
                goto Return;
            }
            register u32 previous_offset asm("r1") = 0x6a3;
            asm volatile("" : "+l"(previous_offset));
            register u8 * previous asm("r0") = menu + previous_offset;
            *previous = horizontal_cap;
        }

        {
            register u32 offset asm("r2") = 0x648;
            horizontal_target = (i32 *)(menu + offset);
            register i32 row asm("r0") = *horizontal_target;
            if (row > 56)
            {
                {
                    register i32 next_row asm("r0");
                    switch (row)
                    {
                        case 72:
                            next_row = 56;
                            goto LeftFirstStore;
                        case 88:
                            next_row = 72;
                            goto LeftFirstStore;
                        default:
                            goto LeftFirstDone;
                    }
                LeftFirstStore:
                    *horizontal_target = next_row;
                LeftFirstDone:;
                }
                {
                    register u32 reload_offset asm("r0") = 0x648;
                    horizontal_target = (i32 *)(menu + reload_offset);
                    row = *horizontal_target;
                }
                if (row == 56)
                    goto LeftSecondRow40;
                if (row <= 56)
                    goto HorizontalSubtractTwo;
                if (row == 72)
                    goto LeftSecondRow56;
                if (row == 88)
                    goto LeftSecondRow72;
                goto HorizontalSubtractTwo;
            LeftSecondRow40:
                horizontal_value = 40;
                goto HorizontalStore;
            LeftSecondRow56:
                horizontal_value = 56;
                goto HorizontalStore;
            LeftSecondRow72:
                horizontal_value = 72;
                goto HorizontalStore;
            }
            else if (row == 56)
            {
                horizontal_value = 40;
                *horizontal_target = horizontal_value;
                {
                    register i32 scroll asm("r0") = *(i16 *)(menu + 12);
                    if (scroll > 0)
                        goto LeftScrollFour;
                }
                horizontal_selection = *(i32 *)(menu + 16);
                asm volatile("" : "+l"(horizontal_selection));
                horizontal_selection -= 1;
                goto HorizontalCommit;
            LeftScrollFour:
            {
                register u32 offset asm("r2") = 0x680;
                horizontal_target = (i32 *)(menu + offset);
                horizontal_value = 4;
                horizontal_value = -horizontal_value;
                goto HorizontalStore;
            }
            }
            horizontal_value = *(i16 *)(menu + 12);
            asm volatile("@ %0 %1" : "+l"(offset), "+l"(horizontal_value));
        }
        if (horizontal_value > 0)
            goto LeftPositive;
    HorizontalClamp:
        asm volatile(".LInventoryNavigationClamp:" : "+l"(horizontal_cap));
        *(u16 *)(menu + 12) = horizontal_cap;
        goto Return;
    LeftPositive:
    {
        if (horizontal_value <= 16)
        {
            register u32 offset asm("r2") = 0x680;
            asm volatile("" : "+l"(offset));
            horizontal_target = (i32 *)(menu + offset);
            horizontal_value = 4;
            horizontal_value = -horizontal_value;
            *horizontal_target = horizontal_value;
            horizontal_selection = *(i32 *)(menu + 16) - 1;
            goto HorizontalCommit;
        }
    }
        {
            register u32 offset asm("r0") = 0x680;
            asm volatile("" : "+l"(offset));
            horizontal_target = (i32 *)(menu + offset);
            horizontal_value = 8;
            horizontal_value = -horizontal_value;
        }
    HorizontalStore:
        *horizontal_target = horizontal_value;
    HorizontalSubtractTwo:
        horizontal_selection = *(i32 *)(menu + 16) - 2;
    HorizontalCommit:
        *(i32 *)(menu + 16) = horizontal_selection;
    HorizontalTone:
        PlayNavigationSound(menu);
        goto Return;
    }

    if (({
            register u32 result asm("r6") = 0;
            register u32 query asm("r0") = HardwareContext_GetRepeatedKeys(menu);
            query >>= 8;
            register u32 mask asm("r1") = 1;
            mask &= query;
            u32 active = mask;
            if (active)
            {
                register u32 excluded asm("r0") = 767;
                excluded &= held;
                if (!excluded)
                    result = 1;
            }
            result;
        }))
    {
        {
            register u32 offset asm("r1") = 0x6a0;
            asm volatile("" : "+l"(offset));
            action_pending = menu + offset;
            action_zero = *action_pending;
        }
        if (action_zero)
        {
            register u32 offset asm("r2") = 0x6a1;
            action_previous = menu + offset;
            goto CommitA;
        }
        {
            register u32 offset asm("r1") = 0x6a1;
            register u8 * previous asm("r0") = menu + offset;
            *previous = action_zero;
        }
        b_offset = 0x6a2;
        action_pending = menu + b_offset;
        b_value = *action_pending;
        if (b_value)
            goto CommitB;
        {
            register u32 offset asm("r2") = 0x6a3;
            register u8 * previous asm("r0") = menu + offset;
            *previous = b_value;
        }

        {
            register u8 * state asm("r0") = *(u8 **)(menu + 0x1c);
            register u32 height asm("r0") = *(i16 *)(state + 14);
            height -= 160;
            height <<= 16;
            register i32 scroll asm("r1") = *(i16 *)(menu + 12);
            register u32 cap asm("r2") = height >> 16;
            register i32 limit asm("r0") = (i32)height >> 16;
            if (scroll < limit)
                goto RightShoulderScroll;
            *(u16 *)(menu + 12) = cap;
            goto Return;
        }
    RightShoulderScroll:
    {
        register u32 offset asm("r1") = 0x680;
        asm volatile("" : "+l"(offset));
        register i32 * steps asm("r0") = (i32 *)(menu + offset);
        register i32 value asm("r1") = 4;
        *steps = value;
    }
        PlayNavigationSound(menu);
        {
            register u32 offset asm("r2") = 0x648;
            asm volatile("" : "+l"(offset));
            shoulder_row_pointer = (i32 *)(menu + offset);
            shoulder_row = *shoulder_row_pointer;
        }
        if (shoulder_row > 40)
        {
            if (shoulder_row == 56)
                goto RightShoulderRow40;

            if (shoulder_row <= 56)
                goto Return;
            if (shoulder_row == 72)
                goto ShoulderRow56;
            if (shoulder_row == 88)
                goto ShoulderRow72;
            goto Return;
        RightShoulderRow40:
            shoulder_row = 40;
            *shoulder_row_pointer = shoulder_row;
            goto Return;
        }
        {
            register i32 selected asm("r0") = *(i32 *)(menu + 16);
            selected += 1;
            *(i32 *)(menu + 16) = selected;
            goto Return;
        }
    }

    if (({
            default_zero = ({
                register u32 result asm("r6") = 0;
                register u32 query asm("r0") = HardwareContext_GetRepeatedKeys(menu);
                query >>= 8;
                register u32 mask asm("r1") = 2;
                mask &= query;
                u32 active = mask;
                if (active)
                {
                    register u32 excluded asm("r0") = 511;
                    excluded &= held;
                    if (!excluded)
                        result = 1;
                }
                result;
            });
            default_zero;
        }))
    {
        {
            register u32 offset asm("r0") = 0x6a0;
            action_pending = menu + offset;
            action_zero = *action_pending;
        }
        if (!action_zero)
            goto NoLeftA;
    ResolveA:
    {
        register u32 offset asm("r1") = 0x6a1;
        action_previous = menu + offset;
    }
    CommitA:
    {
        register u32 zero asm("r2") = 0;
        register u32 one asm("r1") = 1;
        *action_previous = one;
        *action_pending = zero;
        goto Return;
    }
    NoLeftA:
    {
        register u32 offset asm("r1") = 0x6a1;
        register u8 * previous asm("r0") = menu + offset;
        *previous = action_zero;
    }
        b_offset = 0x6a2;
        action_pending = menu + b_offset;
        b_value = *action_pending;
        if (!b_value)
            goto NoLeftB;
    CommitB:
        b_offset += 1;
        {
            register u8 * previous asm("r1") = menu + b_offset;
            register u32 one asm("r0") = 1;
            *previous = one;
            *action_pending = action_zero;
            goto Return;
        }
    NoLeftB:
    {
        register u32 offset asm("r2") = 0x6a3;
        register u8 * previous asm("r0") = menu + offset;
        *previous = b_value;
    }

        {
            register i32 scroll asm("r0") = *(i16 *)(menu + 12);
            if (scroll > 0)
                goto LeftShoulderScroll;
        }
        *(u16 *)(menu + 12) = b_value;
        goto Return;
    LeftShoulderScroll:
    {
        register u32 offset asm("r1") = 0x680;
        register i32 * steps asm("r0") = (i32 *)(menu + offset);
        register i32 value asm("r1") = 4;
        value = -value;
        *steps = value;
    }
        PlayNavigationSound(menu);
        {
            register u32 offset asm("r2") = 0x648;
            shoulder_row_pointer = (i32 *)(menu + offset);
            shoulder_row = *shoulder_row_pointer;
        }
        if (shoulder_row < 88)
        {
            switch (shoulder_row)
            {
                case 40:
                    goto ShoulderRow56;
                case 56:
                    goto ShoulderRow72;
                case 72:
                    goto ShoulderRow88;
                default:
                    goto Return;
            }
        ShoulderRow56:
            shoulder_row = 56;
            *shoulder_row_pointer = shoulder_row;
            goto Return;
        ShoulderRow72:
            shoulder_row = 72;
            *shoulder_row_pointer = shoulder_row;
            goto Return;
        ShoulderRow88:
            shoulder_row = 88;
            *shoulder_row_pointer = shoulder_row;
            goto Return;
        }
        {
            register i32 selected asm("r0") = *(i32 *)(menu + 16);
            selected -= 1;
            *(i32 *)(menu + 16) = selected;
            goto Return;
        }
    }

    {
        register u32 offset asm("r0") = 0x6a0;
        register u8 * pending asm("r2") = menu + offset;
        register u32 value asm("r5") = *pending;
        if (value)
        {
            offset += 1;
            register u8 * previous asm("r1") = menu + offset;
            register u32 one asm("r0") = 1;
            *previous = one;
            *pending = default_zero;
            goto Return;
        }
        {
            register u32 offset asm("r1") = 0x6a2;
            asm volatile("" : "+l"(offset));
            pending = menu + offset;
        }
        register u32 active asm("r0") = *pending;
        if (active)
        {
            register u32 offset asm("r0") = 0x6a3;
            register u8 * previous asm("r1") = menu + offset;
            register u32 one asm("r0") = 1;
            *previous = one;
            *pending = value;
        }
    }
Return:
    asm volatile("" : "+l"(menu));
}
