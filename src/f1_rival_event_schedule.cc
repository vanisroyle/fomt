#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08045638 schedules bachelorette player/rival events on the calendar.
// mode 0 deselects the script event, mode 1 selects it when the bachelorette
// still has pending events, mode 2 advances the event counters and, for the
// final (5th) player heart event, computes the event date one week ahead and
// walks the calendar forward until the date is free of other events, then
// writes the NPC schedule context.
//
// Packed calendar bytes used here:
//   byte A (work[0], copied from state+0x10): bits 0-2 weekday, bits 3-7 day-index
//   byte B (work[2], derived from state+0x11): bits 0-1 season, bits 2-6 day of month (0-29)

EC void * GetRosterBacheloretteByIdConst(void *, u32);
EC u32 IsSelectedScriptEvent(void *, u32);
EC void DeselectScriptEvent(void *, u32);
EC void SelectScriptEvent(void *, u32);
EC u32 GetPlayerEventCount__C12Bachelorette(void *);
EC u32 GetRivalEventCount__C12Bachelorette(void *);
EC void PlayerEventUpdate__12Bachelorette(void *);
EC void RivalEventUpdate__12Bachelorette(void *);
EC u32 func_0800E4E8(void *);
EC u32 func_0809FE74(void *, u32, void *);
EC u32 IsMapEventCalendarDate(void *);
EC void SetNpcScheduleContext(u32 *, u32 const *);

EC SECTION(".text.f1_08045638") void func_08045638(void * scene, u32 eventId, u32 bacheloretteId, u32 mode, u32 targetCount, u32 rivalFlag)
{
    u8 work[0x1c] = {};
    u8 * state = *reinterpret_cast<u8 **>(static_cast<u8 *>(scene) + 0x350);
    u8 * scriptEvents = state + 0x214c;
    u8 * roster = state + 0x1cd4;
    void * bachelorette = GetRosterBacheloretteByIdConst(roster, bacheloretteId);
    if (bachelorette == 0)
        return;
    if (mode == 0)
    {
        if (IsSelectedScriptEvent(scriptEvents, eventId) != 0)
            DeselectScriptEvent(scriptEvents, eventId);
        return;
    }
    if (mode == 1)
    {
        u32 count;
        if (rivalFlag == 0)
            count = GetPlayerEventCount__C12Bachelorette(bachelorette);
        else
            count = GetRivalEventCount__C12Bachelorette(bachelorette);
        if (count >= targetCount)
            return;
        SelectScriptEvent(scriptEvents, eventId);
        return;
    }
    if (mode != 2)
        return;

    // Advance the event counters until they reach the target.
    for (;;)
    {
        u32 count;
        if (rivalFlag == 0)
            count = GetPlayerEventCount__C12Bachelorette(bachelorette);
        else
            count = GetRivalEventCount__C12Bachelorette(bachelorette);
        if (count >= targetCount)
            break;
        if (rivalFlag == 0)
            PlayerEventUpdate__12Bachelorette(bachelorette);
        else
            RivalEventUpdate__12Bachelorette(bachelorette);
    }
    if (IsSelectedScriptEvent(scriptEvents, eventId) != 0)
        DeselectScriptEvent(scriptEvents, eventId);
    if (rivalFlag != 0)
        return;
    if (GetPlayerEventCount__C12Bachelorette(bachelorette) != 5)
        return;

    // Final player heart event: copy the current packed date and compute the
    // event day one week ahead, carrying into the season at month end.
    work[0] = state[0x10];
    {
        u8 packed = state[0x11];
        u32 carry = 0;
        u32 day = ((packed << 0x19) >> 0x1b) + 7;
        if (day > 0x1d)
        {
            carry = 1;
            day -= 0x1e;
        }
        u32 season = (packed << 0x1e) >> 0x1e;
        u32 out = packed & ~3;
        out |= (season + carry) & 3;
        day &= 0x1f;
        out = (out & ~0x7c) | (day << 2);
        work[2] = out;
    }

    // In spring, for a date within the first week, advance the weekday byte
    // one step (wrapping the weekday and carrying the day-index).
    if (((work[2] << 0x1e) >> 0x1e) == 0)
    {
        if ((((work[2] << 0x19) >> 0x1b) + 1) <= 7)
        {
            u8 packedA = work[0];
            u32 weekday = ((packedA << 0x1d) >> 0x1d) + 1;
            if (weekday > 6)
            {
                weekday = 0;
                u32 dayIndex = packedA >> 3;
                if (dayIndex <= 0x1c)
                {
                    work[0] = (packedA & 7) | ((dayIndex + 1) << 3);
                    packedA = work[0];
                }
            }
            work[0] = (packedA & ~7) | (weekday & 7);
        }
    }

    work[1] = func_0800E4E8(state + 0x1bd8);
    u32 targetDate = func_0809FE74(roster, bacheloretteId, work + 1);
    work[0x10] &= ~3;
    work[0x10] &= ~0x7c;

    // Walk the calendar forward one day at a time until the candidate date is
    // free: not the target date, not the current date, and not already taken
    // by a map event.
    for (;;)
    {
        bool blocked = false;
        if ((work[2] & 0x7f) == (targetDate & 0x7f))
            blocked = true;
        else if ((work[2] & 0x7f) == (work[1] & 0x7f))
            blocked = true;
        else if (IsMapEventCalendarDate(work + 2) != 0)
            blocked = true;
        if (!blocked)
            break;

        // Advance the packed date by one day.
        u8 packedB = work[2];
        u32 day = ((packedB << 0x19) >> 0x1b) + 1;
        if (day == 0x1e)
        {
            u32 season = (packedB << 0x1e) >> 0x1e;
            work[0x10] = (work[0x10] & ~3) | ((season + 1) & 3);
            packedB = (packedB & ~3) | ((season + 1) & 3);
            work[2] = packedB;
            day = 0;
        }
        day &= 0x1f;
        packedB = work[2];
        work[2] = (packedB & ~0x7c) | (day << 2);

        // When the low bits of the new date byte are zero, also advance the
        // weekday byte one step with the same wrap/carry logic as above.
        bool advanceWeekday = false;
        if ((work[2] & 0x7f) == 0)
            advanceWeekday = true;
        if (advanceWeekday)
        {
            u8 packedA = work[0];
            u32 weekday = ((packedA << 0x1d) >> 0x1d) + 1;
            if (weekday > 6)
            {
                weekday = 0;
                u32 dayIndex = packedA >> 3;
                if (dayIndex <= 0x1c)
                {
                    work[0] = (packedA & 7) | ((dayIndex + 1) << 3);
                    packedA = work[0];
                }
            }
            work[0] = (packedA & ~7) | (weekday & 7);
        }
    }

    u8 context[4] = {};
    context[0] = work[0];
    context[1] = work[2];
    SetNpcScheduleContext(reinterpret_cast<u32 *>(roster), reinterpret_cast<u32 const *>(context));
}

#endif
