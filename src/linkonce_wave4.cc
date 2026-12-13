#include "prelude.h"
#include "utility/fixed_str.hh"

// Layout of the saved NPC roster record as far as func_080D60B0 (its
// assignment) reveals it.

template <u32 Words>
struct RosterWords
{
    u32 words[Words];
};

// An eight-byte record that agbcc copies as a block rather than as two words.
struct RosterPair
{
    u32 word0;
    u8 bytes4[3];
};

// A one-byte record: its copy is ordered differently from a plain u8 member.
struct RosterByte
{
    u8 value;
} __attribute__((packed));

struct SavedNpcRoster
{
    u32 field0 : 6;
    u32 field6 : 7;
    u32 field13 : 8;
    u32 flag21 : 1;
    u32 field22 : 3;
    u32 flag25 : 1;
    u32 field26 : 3;
    RosterWords<5> words04;
    FixedStr<15> name;
    RosterByte byte28;
    u8 byte29;
    u8 flag2A : 1;
    u32 word2C;
    RosterPair pair30;
    RosterPair pair38;
    RosterPair pair40;
    RosterPair pair48;
    RosterPair pair50;
    RosterPair pair58;
    RosterPair pair60;
    RosterPair pair68;
    RosterWords<5> words070;
    RosterWords<5> words084;
    RosterWords<6> words098;
    RosterWords<5> words0B0;
    RosterWords<5> words0C4;
    RosterWords<6> words0D8;
    RosterWords<5> words0F0;
    RosterWords<5> words104;
    RosterWords<5> words118;
    RosterWords<5> words12C;
    RosterWords<5> words140;
    RosterWords<6> words154;
    RosterWords<5> words16C;
    RosterWords<5> words180;
    RosterWords<5> words194;
    RosterWords<5> words1A8;
    RosterWords<5> words1BC;
    RosterWords<5> words1D0;
    RosterWords<6> words1E4;
    RosterWords<5> words1FC;
    RosterWords<6> words210;
    RosterWords<5> words228;
    RosterWords<5> words23C;
    RosterWords<5> words250;
    RosterWords<6> words264;
    RosterWords<5> words27C;
    RosterWords<6> words290;
    RosterWords<5> words2A8;
    RosterWords<5> words2BC;
    RosterWords<5> words2D0;
    RosterWords<6> words2E4;
    RosterWords<5> words2FC;
    RosterWords<6> words310;
    RosterWords<5> words328;
    RosterWords<9> words33C;
    RosterWords<9> words360;
    RosterWords<9> words384;
    RosterWords<9> words3A8;
    RosterWords<9> words3CC;
    RosterWords<9> words3F0;
    RosterWords<9> words414;
    RosterWords<14> words438;
    u32 word470;
    u8 byte474;
};

typedef char SavedNpcRosterSizeCheck[sizeof(SavedNpcRoster) == 0x478 ? 1 : -1];

// func_080D60B0 is the compiler-generated memberwise SavedNpcRoster
// assignment. The discarded helper only forces agbcc to emit it out of line.
EC void ForceSavedNpcRosterAssignment(SavedNpcRoster *, SavedNpcRoster const *) SECTION(".discard.linkonce_wave4");
EC void ForceSavedNpcRosterAssignment(SavedNpcRoster * roster, SavedNpcRoster const * saved)
{
    *roster = *saved;
}
asm(".global func_080D60B0\n.thumb_set func_080D60B0, __as__14SavedNpcRosterRC14SavedNpcRoster");
