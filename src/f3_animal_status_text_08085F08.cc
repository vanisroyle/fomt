#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_08085F08 builds the detail memo text for the animal and item memo
// scenes.  The first entry kinds show the static article or tool
// description; the animal entry assembles the livestock status text:
// species line, age in years, and the sick/unhappy condition notes.

EC void func_080CABEC(void *, void const *);
EC void __7ArticleUi(void *, u32);
EC void __4ToolUi(void *, u32);
EC u8 const *GetDesc__C7Article(void const *);
EC u8 const *GetDesc__C4Tool(void const *);
EC u32 GetAge__C6Animal(void const *);
EC u8 IsSick__C9Livestock(void const *);
EC u8 IsUnhappy__C9Livestock(void const *);
EC void *GetCow__4BarnUi(void const *, u32);
EC void *GetSheep__4BarnUi(void const *, u32);
EC void FormatMessageInteger(u32, void *);

EC u8 gUnk_080FFB60[];
EC u8 gUnk_080FFB90[];
EC u8 gUnk_080FFC70[];
EC u8 gUnk_080FFC80[];
EC u8 gUnk_080FFC90[];
EC u8 gUnk_080FFCA0[];
EC u8 gUnk_080FFCA4[];
EC u8 gUnk_080FFCC0[];
EC u8 gUnk_080FFCC8[];
EC u8 gUnk_080FFCD0[];
EC u8 gUnk_080FFCD8[];
EC u8 gUnk_080FFCE0[];
EC u8 gUnk_080FFCF4[];
EC u8 gUnk_080FFCF8[];
EC u8 gUnk_080FFD08[];
EC u8 gUnk_080FFD24[];

namespace
{

// Append src to dest, clamped to the remaining capacity, exactly as the
// repeated assembly idiom does.
inline void AppendMemoText(u8 * dest, u8 const * src, u32 capacity)
{
    u32 used = strlen(reinterpret_cast<char *>(dest));
    u8 * end = dest + used;
    u32 remaining = capacity - used;
    if (remaining == 0)
    {
        return;
    }
    u32 length = strlen(reinterpret_cast<char const *>(src));
    if (length > remaining)
    {
        length = remaining;
    }
    memcpy(end, src, length);
    end[length] = 0;
}

} // namespace

EC SECTION(".text.f3_08085F08") void func_08085F08(void * object, u32 entry)
{
    u8 * self = static_cast<u8 *>(object);

    // Entry descriptors stride 0x14 in gUnk_080FFB90.
    u32 const * descriptor = reinterpret_cast<u32 *>(gUnk_080FFB90) + entry * 5;
    u32 kind = descriptor[4];
    if (kind > 4)
    {
        kind = 4;
    }

    switch (kind)
    {
    case 0:
    {
        u8 article[1];
        __7ArticleUi(article, descriptor[0]);
        func_080CABEC(object, GetDesc__C7Article(article));
        return;
    }
    case 2:
    {
        u8 tool[1];
        __4ToolUi(tool, descriptor[0]);
        func_080CABEC(object, GetDesc__C4Tool(tool));
        return;
    }
    case 1:
    case 3:
        func_080CABEC(object, reinterpret_cast<u8 const *>(descriptor[3]));
        return;
    default:
        break;
    }

    // The animal detail memo: the text buffer for the selected entry lives
    // in the object memo arena; exact arena addressing is approximate.
    u32 selected = *reinterpret_cast<u32 *>(self + 0x10);
    u8 * arena = self + 0x6ac + selected * 8;
    u32 animalIndex = *reinterpret_cast<u32 *>(arena);
    u8 * text = self + 0x3b98 + animalIndex * 0x84;

    if (text[0] != 0)
    {
        text[0] = 0;
    }
    u8 * body = text + 4;
    u32 capacity = 0x7f;

    // Species and condition lines.
    AppendMemoText(body, gUnk_080FFB60, capacity);
    AppendMemoText(body, gUnk_080FFC70, capacity);

    u8 * gameState = *reinterpret_cast<u8 **>(self + 8);
    u8 const * barn = gameState + 0x5f0;
    void const * animal;
    if (*reinterpret_cast<u32 *>(self + 0x14) == 0x1e)
    {
        animal = GetCow__4BarnUi(barn, animalIndex);
    }
    else
    {
        animal = GetSheep__4BarnUi(barn, animalIndex);
    }

    if (IsUnhappy__C9Livestock(animal) != 0)
    {
        AppendMemoText(body, gUnk_080FFC80, capacity);
    }
    if (IsSick__C9Livestock(animal) != 0)
    {
        AppendMemoText(body, gUnk_080FFCF8, capacity);
    }

    // The age in years.
    u32 ageYears = GetAge__C6Animal(animal) / 4;
    if (ageYears <= 9)
    {
        AppendMemoText(body, gUnk_080FFCD8, capacity);
    }
    u8 number[0x10];
    FormatMessageInteger(ageYears, number);
    AppendMemoText(body, number, capacity);
    AppendMemoText(body, gUnk_080FFCA0, capacity);
    AppendMemoText(body, gUnk_080FFCE0, capacity);
}

#endif
