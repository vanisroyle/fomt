#include "prelude.h"
#include "utility/fixed_str.hh"
#include <memory>

// Layout of the save-data record as far as func_080D4178 (its assignment) reveals it.

template <typename T, u32 Capacity>
struct SavedVec
{
    SavedVec & operator=(SavedVec const & other)
    {
        m_size = 0;
        u32 size = other.m_size;
        T const * last = other.begin() + size;
        T const * first = other.begin();
        T * out = begin();
        for (; first != last; ++first, ++out)
            new (out) T(*first);
        m_size = size;
        return *this;
    }

    T * begin() { return reinterpret_cast<T *>(m_data); }
    T const * begin() const { return reinterpret_cast<T const *>(m_data); }

    u32 m_size;
    u32 m_data[(sizeof(T) * Capacity + sizeof(u32) - 1) / sizeof(u32)];
};

// Sub-records whose assignment operators are separate linkonce routines.
#define SAVED_BLOCK(Name, Size, Symbol) \
    struct Name \
    { \
        u32 data[(Size) / 4]; \
        Name & operator=(Name const &) asm(Symbol); \
    }

SAVED_BLOCK(SavedFarmPayload, 0x1A94, "CopyFarmSavePayload");
SAVED_BLOCK(SavedActorSlotCollections, 0x130, "CopySavedActorSlotCollections");
SAVED_BLOCK(SavedFarmer, 0x98, "CopySavedFarmer");
SAVED_BLOCK(SavedAnimalFields, 0x30, "CopyAnimalSaveFields");
SAVED_BLOCK(SavedNpcRoster, 0x478, "func_080D60B0");
SAVED_BLOCK(SavedScriptEventBlock, 0x80, "func_080D44D4");

template <u32 Words>
struct SavedWords
{
    u32 words[Words];
};

template <u32 Size>
struct SavedBytes
{
    u8 bytes[Size];
};

struct SavedSix
{
    u8 bytes[6];
} __attribute__((packed));

struct SavedVisited
{
    SavedVec<u8, 32> ids;
    SavedSix six;
};

struct SavedNames
{
    u32 word0;
    u32 word4;
    u8 bytes8[8];
    u8 bytes10[4];
    FixedStr<15> name0;
    FixedStr<15> name1;
    FixedStr<15> name2;
};

struct SaveData
{
    u32 flag0 : 1;
    u32 flag1 : 1;
    u32 flag2 : 1;
    u32 flag3 : 1;
    u32 flag4 : 1;
    u32 field5 : 8;
    u32 field13 : 5;
    u32 field18 : 7;
    u32 field25 : 6;
    u32 flag31 : 1;
    u32 flag32 : 1;
    SavedWords<3> date;
    SavedFarmPayload farm;
    SavedActorSlotCollections actors;
    SavedFarmer farmer;
    SavedAnimalFields animal;
    SavedVisited visited;
    SavedSix six1;
    SavedNpcRoster roster;
    SavedScriptEventBlock events;
    SavedNames names;
    u32 word2210;
    SavedBytes<0xA08> block2214;
    SavedWords<12> words2C1C;
    SavedWords<10> words2C4C;
    SavedWords<3> words2C74;
    SavedBytes<0x1D8> block2C80;
    SavedBytes<0x628> block2E58;
    SavedWords<5> words3480;
    SavedWords<12> words3494;
    u8 byte34C4;
    u8 byte34C5;
    SavedWords<4> words34C8;
    u32 word34D8;
    SavedWords<6> words34DC;
};

typedef char SaveDataSizeCheck[sizeof(SaveData) == 0x34F4 ? 1 : -1];

// func_080D4178 is the compiler-generated memberwise SaveData assignment. The
// discarded helper only forces agbcc to emit it out of line.
EC void ForceSaveDataAssignment(SaveData *, SaveData const *) SECTION(".discard.linkonce_wave3");
EC void ForceSaveDataAssignment(SaveData * save, SaveData const * saved)
{
    *save = *saved;
}
asm(".global func_080D4178\n.thumb_set func_080D4178, __as__8SaveDataRC8SaveData");
