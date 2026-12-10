#include "prelude.h"

struct F3RecordEntry
{
    u16 id;
    u16 values[8];
    u16 count : 12;
    u16 flag : 1;

    F3RecordEntry() : id(0), count(0), flag(0)
    {
        for (int i = 0; i < 8; i++)
            values[i] = 0;
    }
};

struct F3RecordSource
{
    u16 id;
    u8 unk02[0x12];
};

EC const F3RecordSource gUnk_0810110C[];

struct F3RecordTable
{
    F3RecordEntry entries[128];
    u8 unkA00;
    u8 unkA01;
    u8 unkA02;
    u8 unkA03;
    u8 unkA04;
    u8 unkA05;
    u8 count;

    F3RecordTable() asm("func_0809A8AC") SECTION(".text.f3_0809A8AC");
};

F3RecordTable::F3RecordTable()
{
    unkA00 = 0;
    unkA01 = 0;
    unkA02 = 0;
    unkA03 = 0;
    unkA04 = 0;
    unkA05 = 0;
    u16 previous = 0;
    u16 total = 0;
    for (const F3RecordSource * source = gUnk_0810110C; source->id != 0; source++)
    {
        if (source->id != previous)
        {
            entries[total].id = source->id;
            total++;
            previous = source->id;
        }
    }
    count = total;
}
