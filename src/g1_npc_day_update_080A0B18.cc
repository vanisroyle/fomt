#include "prelude.h"
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/g1_npc.s.
//
// func_080A0B18 performs the daily update of every town relationship: each
// NPC and bachelorette gets its randomized day update, the harvest sprites
// return home, rival heart events advance, love is awarded from the village
// friendship average and the chicken flock's affection, and the town-square
// schedule cache is rebuilt.

EC u32 GetRosterMarriageCandidate(void *);
EC void DayUpdate__3NpcUi(void *, u32);
EC void DayUpdate__12BachelorettebUi(void *, u32, u32);
EC u32 GetRivalEventCount__C12Bachelorette(void const *);
EC u32 method_0809E4BC__C12Bachelorette(void const *);
EC void method_0809E550__12Bachelorette(void *);
EC void AddLove__12Bachelorettei(void *, u32);
EC void UpdateNpcMilestoneDay(void *);
EC void UpdateNpcConstructionDay(void *);
EC void UpdateNamedNpcDay(void *);
EC u32 GetFriendship__C3Npc(void const *);
EC void AddFriendship__3Npci(void *, u32);
EC void DayUpdate__13HarvestSprite(void *);
EC void GetHarvestSpriteHomeLocation(void *, u32);
EC void SetLocation__3NpcRC13ActorLocation(void *, void const *);
EC void method_0809E7C8__13HarvestSprite(void *, void *);
EC void ClearNpcEventSlot(void *, u32);
EC void *GetRosterNpcByIdConst(void const *, u32);
EC void GetNpcScheduleMap7Arrival(void *, u32);
EC void GetNpcScheduleMap7Departure(void *, u32);
EC void GetNpcScheduleLocation41(void *);
EC void GetNpcScheduleLocation23(void *);
EC u32 GetChicken__C4CoopUi(void *, u32);
EC u32 GetAffection__C6Animal(u32);

EC u8 gUnk_08104109[];
EC u8 gUnk_0810410E[];
EC u8 gUnk_08104113[];
EC u8 gUnk_08104118[];
EC u8 gUnk_0810411D[];
EC u8 gUnk_08104122[];

namespace
{

inline void UpdateNpc(u8 * npc)
{
    DayUpdate__3NpcUi(npc, rand() % 100);
}

inline void UpdateBachelorette(u8 * npc, u32 hasMarriageCandidate)
{
    DayUpdate__12BachelorettebUi(npc, hasMarriageCandidate, rand() % 100);
}

} // namespace

EC SECTION(".text.g1_080A0B18") void func_080A0B18(void * roster_, u32 * weather, void * events_, void * farmer)
{
    u8 * roster = static_cast<u8 *>(roster_);
    u8 * events = static_cast<u8 *>(events_);

    roster[2] &= ~0x21;

    u32 marriageCandidate = reinterpret_cast<u32>(GetRosterMarriageCandidate(roster));
    u32 hasMarriageCandidate = marriageCandidate != 0;

    UpdateNpc(roster + 0x70);
    UpdateNpc(roster + 0x84);
    {
        u8 * bachelorette = roster + 0x98;
        u32 rivalEvents = GetRivalEventCount__C12Bachelorette(bachelorette);
        if (rivalEvents <= 4 || (reinterpret_cast<u8 *>(weather)[9] & 3) == 1)
        {
            UpdateBachelorette(bachelorette, hasMarriageCandidate);
        }
    }
    UpdateNpc(roster + 0xb0);
    UpdateNpc(roster + 0xc4);
    UpdateNpcMilestoneDay(roster + 0xd8);
    UpdateNpc(roster + 0xf0);
    UpdateNpc(roster + 0x104);
    UpdateNpc(roster + 0x118);
    UpdateNpc(roster + 0x12c);
    UpdateNpc(roster + 0x140);
    UpdateBachelorette(roster + 0x154, hasMarriageCandidate);
    UpdateNpc(roster + 0x16c);
    UpdateNpc(roster + 0x180);
    UpdateNpc(roster + 0x194);
    UpdateNpc(roster + 0x1a8);
    UpdateNpc(roster + 0x1bc);
    UpdateNpc(roster + 0x1d0);
    UpdateBachelorette(roster + 0x1e4, hasMarriageCandidate);
    UpdateNpc(roster + 0x1fc);
    UpdateBachelorette(roster + 0x210, hasMarriageCandidate);
    UpdateNpc(roster + 0x228);
    UpdateNpc(roster + 0x23c);
    UpdateNpc(roster + 0x250);
    UpdateBachelorette(roster + 0x264, hasMarriageCandidate);
    {
        // On rainy days this villager's friendship gains apply twice.
        if ((reinterpret_cast<u8 *>(weather)[9] & 3) == 1)
        {
            u8 * npc = roster + 0x27c;
            u32 before = GetFriendship__C3Npc(npc);
            UpdateNpc(npc);
            u32 after = GetFriendship__C3Npc(npc);
            if (after > before)
            {
                AddFriendship__3Npci(npc, after - before);
            }
        }
        else
        {
            UpdateNpc(roster + 0x27c);
        }
    }
    UpdateNpcConstructionDay(roster + 0x290);
    UpdateNpc(roster + 0x2a8);
    UpdateNpc(roster + 0x2bc);
    UpdateNpc(roster + 0x2d0);
    UpdateBachelorette(roster + 0x2e4, hasMarriageCandidate);
    UpdateNpc(roster + 0x2fc);
    if (((events[0x3a] << 1) >> 2 & 3) == 2 || ((events[0x3a] & 6) >> 1) == 2)
    {
        UpdateNpc(roster + 0x310);
    }
    if ((events[0x3b] & 0xc) != 0 && ((events[0x3b] >> 2) & 3) == 2)
    {
        UpdateNpc(roster + 0x328);
    }
    if ((roster[3] & 2) != 0)
    {
        UpdateNamedNpcDay(roster + 4);
    }

    // The seven harvest sprites return home overnight.
    u8 * locationBuf[16] = {};
    for (u32 i = 0; i < 7; i++)
    {
        u8 * sprite = roster + 0x33c + i * 0x14;
        DayUpdate__13HarvestSprite(sprite);
        u8 location[8] = {};
        GetHarvestSpriteHomeLocation(location, i);
        SetLocation__3NpcRC13ActorLocation(sprite, location);
        u32 zero = 0;
        method_0809E7C8__13HarvestSprite(sprite, &zero);
        ClearNpcEventSlot(roster + 0x438, i);
    }

    // Consecutive-days counter for the event chain at roster+0x8e.
    {
        u32 flags = ((events[0x1b] >> 7) | (events[0x1c] & 1));
        u32 any2 = 0;
        if (flags == 2) any2 = 1;
        if (((events[0x1c] << 3) >> 4 & 3) == 2) any2 = 1;
        if (((events[0x1c] << 5) >> 6 & 3) == 2) any2 = 1;
        if (((events[0x1c] << 7) >> 8 & 3) == 2) any2 = 1;
        if (((*reinterpret_cast<u16 *>(events + 0x1c)) >> 6 & 3) == 2) any2 = 1;
        if ((events[0x4b] >> 6) == 2) any2 = 1;
        if (any2)
        {
            u32 * counter = reinterpret_cast<u32 *>(roster + 0x8e);
            if (*counter != 0x3c)
            {
                *counter += 1;
            }
        }
    }

    // Heart-event love awards. Each bachelorette whose love passes the
    // threshold for her current stage gains 2500 love and advances.
    u8 * gameState = reinterpret_cast<u8 *>(farmer) - 0x1bd8;
    {
        // The flock's average affection drives one candidate's award.
        u8 * coop = gameState + 0x3fc;
        u32 affection = 0;
        for (u32 slot = 0; slot < 8; slot++)
        {
            u32 chicken = GetChicken__C4CoopUi(coop, slot);
            if (chicken != 0)
            {
                affection += GetAffection__C6Animal(chicken);
            }
        }
        affection >>= 3;
        u8 * bachelorette = roster + 0x98;
        while (method_0809E4BC__C12Bachelorette(bachelorette) <= 4 &&
               affection >= gUnk_08104109[method_0809E4BC__C12Bachelorette(bachelorette)])
        {
            AddLove__12Bachelorettei(bachelorette, 0x9c4);
            method_0809E550__12Bachelorette(bachelorette);
        }
    }

    // Per-bachelorette love awards, gated on the marriage candidate.
    for (u32 i = 0; i < 5; i++)
    {
        u32 offset;
        u32 candidate;
        u8 const * table;
        if (i == 0) { offset = 0x154; candidate = 0xc;  table = gUnk_0810410E; }
        else if (i == 1) { offset = 0x1e4; candidate = 0x13; table = gUnk_08104113; }
        else if (i == 2) { offset = 0x210; candidate = 0x15; table = gUnk_08104118; }
        else if (i == 3) { offset = 0x264; candidate = 0x19; table = gUnk_0810411D; }
        else             { offset = 0x2e4; candidate = 0x1f; table = gUnk_08104122; }
        u8 * bachelorette = roster + offset;
        if (method_0809E4BC__C12Bachelorette(bachelorette) <= 4 &&
            (hasMarriageCandidate == 0 || marriageCandidate == candidate))
        {
            u32 loveBits = (*reinterpret_cast<u32 *>(roster) >> (21 - i * 3)) & 0x7f;
            while (method_0809E4BC__C12Bachelorette(bachelorette) <= 4 &&
                   loveBits >= table[method_0809E4BC__C12Bachelorette(bachelorette)])
            {
                AddLove__12Bachelorettei(bachelorette, 0x9c4);
                method_0809E550__12Bachelorette(bachelorette);
            }
        }
    }

    // Village friendship average drives the weekly love bonus.
    {
        u32 sum = 0;
        u32 count = 0;
        for (u32 id = 0; id <= 0x2a; id++)
        {
            void * npc = GetRosterNpcByIdConst(roster, id);
            if (npc != 0)
            {
                sum += GetFriendship__C3Npc(npc);
                count++;
            }
        }
        u32 average = sum / count;
        u16 * dayCounter = reinterpret_cast<u16 *>(roster + 2);
        for (;;)
        {
            u32 stage = (*dayCounter >> 1) & 7;
            if (stage > 4 || average < gUnk_08104122[stage])
            {
                break;
            }
            // Every bachelorette who is not locked out by an existing
            // marriage candidate gains the bonus.
            for (u32 i = 0; i < 6; i++)
            {
                u32 offset;
                u32 candidate;
                if (i == 0) { offset = 0x98;  candidate = 3; }
                else if (i == 1) { offset = 0x154; candidate = 0xc; }
                else if (i == 2) { offset = 0x1e4; candidate = 0x13; }
                else if (i == 3) { offset = 0x210; candidate = 0x15; }
                else if (i == 4) { offset = 0x264; candidate = 0x19; }
                else             { offset = 0x2e4; candidate = 0x1f; }
                if (hasMarriageCandidate == 0 || marriageCandidate == candidate)
                {
                    AddLove__12Bachelorettei(roster + offset, 0x9c4);
                }
            }
            u32 next = ((((*dayCounter) >> 1) & 7) + 1) & 7;
            *dayCounter = (*dayCounter & 0xfe3f) | (next << 6);
        }
    }

    // Rebuild the town-square schedule cache.
    {
        u8 buf[8];
        u8 * dest = roster + 0x30;
        for (u32 i = 0; i < 3; i++)
        {
            GetNpcScheduleMap7Arrival(buf, i);
            *reinterpret_cast<u32 *>(dest) = *reinterpret_cast<u32 *>(buf);
            *reinterpret_cast<u32 *>(dest + 4) = *reinterpret_cast<u32 *>(buf + 4);
            dest += 8;
        }
        for (u32 i = 0; i < 3; i++)
        {
            GetNpcScheduleMap7Departure(buf, i);
            *reinterpret_cast<u32 *>(dest) = *reinterpret_cast<u32 *>(buf);
            *reinterpret_cast<u32 *>(dest + 4) = *reinterpret_cast<u32 *>(buf + 4);
            dest += 8;
        }
        GetNpcScheduleLocation41(dest);
        GetNpcScheduleLocation23(dest + 8);
    }
}

#endif
