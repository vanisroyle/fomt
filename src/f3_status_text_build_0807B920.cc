#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807B920 composes the info-panel description text into the object's
// 0x80-byte buffer at +0x2234: item and tool descriptions directly, and for
// animals the sickness/mood line, the age in years, the birthday season and
// day, and the friendship value.

EC void func_080CABEC(void *, void const *);
EC void __7ArticleUi(void *, u32);
EC u32 GetDesc__C7Article(void *);
EC void __4ToolUi(void *, u32);
EC u32 GetDesc__C4Tool(void *);
EC void *GetChicken__4CoopUi(void *, u32);
EC u8 IsSick__C9Livestock(void *);
EC u8 IsUnhappy__C9Livestock(void *);
EC u32 GetAge__C6Animal(void *);
EC void FormatMessageInteger(u32, void *, u32);

EC u8 gUnk_080FD964[];
EC u8 gUnk_080FD988[];
EC u8 gUnk_080FD9F0[];
EC u8 gUnk_080FD9FC[];
EC u8 gUnk_080FDA10[];
EC u8 gUnk_080FDA20[];
EC u8 gUnk_080FDA24[];
EC u8 gUnk_080FDA40[];
EC u8 gUnk_080FDA48[];
EC u8 gUnk_080FDA50[];
EC u8 gUnk_080FDA58[];
EC u8 gUnk_080FDA60[];
EC u8 gUnk_080FDA78[];

static SECTION(".text.f3_0807B920") void AppendCapped0807B920(char * buffer, char const * text)
{
    u32 length = strlen(buffer);
    u32 room = 0x7f - length;
    if (room == 0)
    {
        return;
    }
    u32 copy = strlen(text);
    if (copy > room)
    {
        copy = room;
    }
    memcpy(buffer + length, text, copy);
    buffer[length + copy] = 0;
}

EC SECTION(".text.f3_0807B920") void func_0807B920(void * object, u32 index)
{
    u8 * self = static_cast<u8 *>(object);
    u32 record[5];
    memcpy(record, gUnk_080FD988 + index * 0x14, sizeof(record));

    char * text = reinterpret_cast<char *>(self + 0x2234);
    u32 length = strlen(reinterpret_cast<char const *>(gUnk_080FD964));
    if (length > 0x7f)
    {
        length = 0x7f;
    }
    memcpy(text, gUnk_080FD964, length);
    text[length] = 0;

    switch (record[4])
    {
    case 0:
    {
        u8 article[4];
        __7ArticleUi(article, record[0]);
        func_080CABEC(object, reinterpret_cast<void const *>(GetDesc__C7Article(article)));
        return;
    }
    case 1:
    {
        u8 tool[4];
        __4ToolUi(tool, record[0]);
        func_080CABEC(object, reinterpret_cast<void const *>(GetDesc__C4Tool(tool)));
        return;
    }
    case 2:
    case 3:
        func_080CABEC(object, reinterpret_cast<void const *>(record[3]));
        return;
    case 4:
        break;
    default:
        return;
    }

    // Animal status.
    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u32 slot = *reinterpret_cast<u32 *>(self + 0x10) * 8;
    u32 entry = *reinterpret_cast<u32 *>(self + 0x6ac + slot);
    void * animal = GetChicken__4CoopUi(gameState + 0x410, entry);

    if (IsSick__C9Livestock(animal) != 0)
    {
        AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FD9F0));
    }
    else if (IsUnhappy__C9Livestock(animal) != 0)
    {
        AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FD9FC));
    }
    else
    {
        AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FDA10));
    }

    u32 years = GetAge__C6Animal(animal) / 0x78;
    if (years <= 9)
    {
        AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FDA20));
    }
    u8 digits[0x10] = {};
    FormatMessageInteger(years, digits, 0);
    AppendCapped0807B920(text, reinterpret_cast<char const *>(digits));
    AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FDA24));

    // Birthday: reconstruct the season and day from the age.
    u32 age = GetAge__C6Animal(animal);
    u8 dateByte = gameState[0x11];
    u32 dayOfMonth;
    u32 seasons;
    if (age <= 0x1d)
    {
        dayOfMonth = age;
        seasons = 0;
    }
    else
    {
        dayOfMonth = age % 0x1e;
        seasons = age / 0x1e;
    }
    u32 currentDay = (dateByte >> 2) & 0x1f;
    u32 birthDay = currentDay - (dayOfMonth - 0x1e);
    if (birthDay <= 0x1d)
    {
        seasons += 1;
    }
    else
    {
        birthDay -= 0x1e;
    }
    u32 birthSeason = ((dateByte & 3) - seasons) & 3;
    dateByte = static_cast<u8>((dateByte & ~3) | birthSeason);
    dateByte = static_cast<u8>((dateByte & ~0x7c) | ((birthDay & 0x1f) << 2));

    u8 const * seasonName = gUnk_080FDA40;
    switch (dateByte & 3)
    {
    case 1:
        seasonName = gUnk_080FDA48;
        break;
    case 2:
        seasonName = gUnk_080FDA50;
        break;
    case 3:
        seasonName = gUnk_080FDA58;
        break;
    }
    AppendCapped0807B920(text, reinterpret_cast<char const *>(seasonName));

    u32 day = ((dateByte >> 2) & 0x1f) + 1;
    if (day <= 9)
    {
        AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FDA20));
    }
    FormatMessageInteger(day, digits, 0);
    AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FDA20));
    AppendCapped0807B920(text, reinterpret_cast<char const *>(digits));
    AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FDA60));

    u32 friendship = *reinterpret_cast<u32 *>(self + 0x6b0 + slot);
    if (friendship <= 0x3e7)
    {
        AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FDA20));
    }
    FormatMessageInteger(friendship, digits, 0);
    AppendCapped0807B920(text, reinterpret_cast<char const *>(digits));
    AppendCapped0807B920(text, reinterpret_cast<char const *>(gUnk_080FDA78));

    func_080CABEC(object, text);
}

#endif
