#include "g1_roster.hh"

struct PACKED G1NpcBirthday
{
    u32 season : 2;
    u32 day : 5; // stored zero-based

    G1NpcBirthday(u32 const & season_, u32 const & day_)
    {
        season = season_;
        u32 index = day_ - 1;
        if (index > 29)
            index %= 30;
        day = index;
    }
    u32 GetSeason() const { return season; }
    u32 GetDay() const { return day + 1; }
};

struct PACKED G1NpcStoredBirthday
{
    u8 season : 2;
    u8 day : 5;
};

struct G1NpcProfile
{
    char const * name;
    G1NpcStoredBirthday birthday;
    G1NpcStoredBirthday alternate_birthday;
};

EC G1NpcProfile const gUnk_08104258[];
static inline G1NpcProfile const * GetProfile(u32 id) { return &gUnk_08104258[id]; }
EC G1NpcBirthday GetNamedNpcBirthday(G1NamedNpcState const *) asm("GetNamedNpcVariant");

// Returns an NPC's birthday; bachelorettes move theirs when it collides with the player's.
EC SECTION(".text.g1_0809FE74") G1NpcBirthday func_0809FE74(G1NpcRoster const * self, u32 id, G1NpcBirthday const * player_birthday) // 0x0809FE74
{
    bool valid = false;
    if (id <= 42)
        valid = true;
    if (!valid)
        return G1NpcBirthday(0, 16);
    switch (id)
    {
    case 0: break;
    case 3: case 12: case 19: case 21: case 25: case 31:
    {
        G1NpcProfile const * profile = GetProfile(id);
        G1NpcBirthday birthday(profile->birthday.season, profile->birthday.day);
        if (player_birthday->GetSeason() == birthday.GetSeason() && player_birthday->GetDay() == birthday.GetDay())
            birthday = G1NpcBirthday(profile->alternate_birthday.season, profile->alternate_birthday.day);
        return birthday;
    }
    case 35:
        return GetNamedNpcBirthday(&self->schedule.active_npc);
    }
    G1NpcProfile const * profile = GetProfile(id);
    return G1NpcBirthday(profile->birthday.season, profile->birthday.day);
}
