#include "prelude.h"

#include <string.h>

struct RebuildRequirementEntry
{
    u32 values[5];
};

EC char const gUnk_080FF83C[];
EC RebuildRequirementEntry const gUnk_080FF6A8[];
EC void func_080CABEC(void *, u32);
EC void __7ArticleUi(void *, u32);
EC u32 GetDesc__C7Article(void *);

EC SECTION(".text.f3_080840F4") void func_080840F4(void * self, u32 index) // 0x080840F4
{
    asm volatile("" : "+r"(self));
    char * initialBuffer = static_cast<char *>(self) + 0x6170;
    u32 length = strlen(gUnk_080FF83C);
    if (length > 0x7f)
        length = 0x7f;
    memcpy(initialBuffer, gUnk_080FF83C, length);
    initialBuffer[length] = 0;

    RebuildRequirementEntry entry = gUnk_080FF6A8[index];
    u32 description = entry.values[4];
    switch (index)
    {
    case 0:
    {
        u8 article[1];
        __7ArticleUi(article, 0x59);
        description = GetDesc__C7Article(article);
        func_080CABEC(self, description);
        break;
    }
    case 1:
    {
        u8 article[1];
        __7ArticleUi(article, 0x5a);
        description = GetDesc__C7Article(article);
        func_080CABEC(self, description);
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        func_080CABEC(self, description);
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    {
        u32 remaining;
        u32 copy;
        register char * buffer asm("r4") = static_cast<char *>(self) + 0x6170;
        register u32 descriptionCopy asm("r9") = description;
        u32 appendLength = strlen(buffer);
        buffer += appendLength;
        register char * end asm("r8") = buffer;
        remaining = 0x7f - appendLength;
        if (remaining != 0)
        {
            copy = strlen(reinterpret_cast<char const *>(descriptionCopy));
            if (copy > remaining)
                copy = remaining;
            memcpy(end, reinterpret_cast<void const *>(description), copy);
            end[copy] = 0;
        }
        func_080CABEC(self, reinterpret_cast<u32>(static_cast<char *>(self) + 0x6170));
        break;
    }
    }
}
