#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/g1_npc.s.
//
// func_0809EEE8 is the NPC roster state constructor: it initializes the
// schedule maps and constructs every villager, bachelorette and harvest
// sprite object in the roster with their default actor location (map
// 0x234, the off-map default).

EC void __15G1NamedNpcState(void *);
EC void __3NpcRC13ActorLocation(void *, void const *);
EC void __12BacheloretteRC13ActorLocation(void *, void const *);
EC void __13HarvestSpriteRC13ActorLocation(void *, void const *);
EC void __19G1NpcMilestoneStateRC13ActorLocation(void *, void const *);
EC void __15G1NpcEventStateRC13ActorLocation(void *, void const *);
EC void __21G1NpcInteractionStateRC13ActorLocation(void *, void const *);
EC void GetNpcScheduleMap7Arrival(void *, u32);
EC void GetNpcScheduleMap7Departure(void *, u32);
EC void GetNpcScheduleLocation41(void *);
EC void GetNpcScheduleLocation23(void *);

EC SECTION(".text.g1_0809EEE8") void func_0809EEE8(void * object)
{
    u8 * self = static_cast<u8 *>(object);

    // Clear the state bitfields.
    self[0] &= ~0x40;
    *reinterpret_cast<u16 *>(self) &= 0xe03f;
    *reinterpret_cast<u32 *>(self) &= 0xffe01fff;
    self[2] &= ~0x21;
    *reinterpret_cast<u16 *>(self + 2) &= 0xfe3f;
    self[3] &= ~3;
    self[3] &= ~0x1d;

    __15G1NamedNpcState(self + 4);
    self[0x2c] = 0;
    self[0x2d] &= ~3;
    self[0x2d] &= ~0x7d;

    // The schedule lookup tables: arrivals and departures for the three
    // schedule slots, then the two misc location maps.
    GetNpcScheduleMap7Arrival(self + 0x30, 0);
    GetNpcScheduleMap7Arrival(self + 0x38, 1);
    GetNpcScheduleMap7Arrival(self + 0x40, 2);
    GetNpcScheduleMap7Departure(self + 0x48, 0);
    GetNpcScheduleMap7Departure(self + 0x50, 1);
    GetNpcScheduleMap7Departure(self + 0x58, 2);
    GetNpcScheduleLocation41(self + 0x60);
    GetNpcScheduleLocation23(self + 0x68);

    // Every roster actor starts at the default off-map location: map id
    // 0x8d in the low ten bits of the packed location, coordinates zero.
    u8 location[8] = {0};
    *reinterpret_cast<u16 *>(location) =
        (*reinterpret_cast<u16 *>(location) & 0xfc00) | (0x8d << 2);
    location[1] &= 3;
    *reinterpret_cast<u16 *>(location + 2) &= 0xfc00;
    location[3] &= 3;
    *reinterpret_cast<u16 *>(location + 4) &= 0xfc00;
    location[6] = 0;

    __3NpcRC13ActorLocation(self + 0x70, location);
    __3NpcRC13ActorLocation(self + 0x84, location);
    __12BacheloretteRC13ActorLocation(self + 0x98, location);
    __3NpcRC13ActorLocation(self + 0xb0, location);
    __3NpcRC13ActorLocation(self + 0xc4, location);
    __19G1NpcMilestoneStateRC13ActorLocation(self + 0xd8, location);
    __3NpcRC13ActorLocation(self + 0xf0, location);
    __3NpcRC13ActorLocation(self + 0x104, location);
    __3NpcRC13ActorLocation(self + 0x118, location);
    __3NpcRC13ActorLocation(self + 0x12c, location);
    __3NpcRC13ActorLocation(self + 0x140, location);
    __12BacheloretteRC13ActorLocation(self + 0x154, location);
    __3NpcRC13ActorLocation(self + 0x16c, location);
    __3NpcRC13ActorLocation(self + 0x180, location);
    __3NpcRC13ActorLocation(self + 0x194, location);
    __3NpcRC13ActorLocation(self + 0x1a8, location);
    __3NpcRC13ActorLocation(self + 0x1bc, location);
    __3NpcRC13ActorLocation(self + 0x1d0, location);
    __12BacheloretteRC13ActorLocation(self + 0x1e4, location);
    __3NpcRC13ActorLocation(self + 0x1fc, location);
    __12BacheloretteRC13ActorLocation(self + 0x210, location);
    __3NpcRC13ActorLocation(self + 0x228, location);
    __3NpcRC13ActorLocation(self + 0x23c, location);
    __3NpcRC13ActorLocation(self + 0x250, location);
    __12BacheloretteRC13ActorLocation(self + 0x264, location);
    __3NpcRC13ActorLocation(self + 0x27c, location);
    __15G1NpcEventStateRC13ActorLocation(self + 0x2a8, location);
    __3NpcRC13ActorLocation(self + 0x2bc, location);
    __3NpcRC13ActorLocation(self + 0x2d0, location);
    __3NpcRC13ActorLocation(self + 0x2e4, location);
    __12BacheloretteRC13ActorLocation(self + 0x2fc, location);
    __3NpcRC13ActorLocation(self + 0x310, location);
    __21G1NpcInteractionStateRC13ActorLocation(self + 0x328, location);
    __3NpcRC13ActorLocation(self + 0x33c, location);
    __13HarvestSpriteRC13ActorLocation(self + 0x360, location);
    __13HarvestSpriteRC13ActorLocation(self + 0x384, location);
    __13HarvestSpriteRC13ActorLocation(self + 0x3a8, location);
    __13HarvestSpriteRC13ActorLocation(self + 0x3cc, location);
    __13HarvestSpriteRC13ActorLocation(self + 0x3f0, location);
    __13HarvestSpriteRC13ActorLocation(self + 0x414, location);
    __13HarvestSpriteRC13ActorLocation(self + 0x438, location);

    // Trailing housekeeping: clear the per-slot activity bytes and the
    // counters.  Exact bitfield layout is approximate.
    for (u32 i = 0; i < 6 + 1; i++)
    {
        self[0x470 + i * 8] &= 0xef;
    }
    *reinterpret_cast<u32 *>(self + 0x470) = 0;
}

#endif
