#include "prelude.h"
EC int rand();
#include "farmer_entity_layout.hh"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure, allocation noise differs; matching build
// uses the original assembly in asm/g1_npc.s (.text.g1_after_b5_080A3E90).
//
// func_080A3F4C determines what the farmer catches when fishing: the region
// selects a weighted random table of reaction classes, each class covers a
// range of catch rows, rows are filtered by season table and rod level, a
// random valid row is picked, special rows are validated against fishing
// records and rucksack contents, and the result animation struct is built
// with the catch's item, display frame, length and name.  The catch is then
// recorded in the fishing records.

struct FishingRecords;
struct ShippingBin;

EC u32 GetFishingCatchCount(void const *, u32);
EC char const * GetFishingCatchName(void const *, u32);
EC u32 GetLongestFishLength(void const *, u32);
EC bool RecordFishingCatch(void *, u32, u32);
EC bool SaveProgress_GetFlagE(void *);
EC void func_0809A970(void *, void *, u32);
EC u8 IsDisplayEnabled__C11ShippingBini(void *, u32);
EC u32 GetAmountShipped__C11ShippingBini(void *, u32);
EC void __7ArticleUi(void *, u32);
EC void __4FoodUi(void *, u32);
EC void __12RucksackItemG7Article(void *, u32);
EC void __12RucksackItemG4Food(void *, u32);
EC void * GetName__C7Article(void *);
extern char gUnk_08104E4C[];
extern char gUnk_08104EAC[];
extern char gUnk_08104E54[];
extern char gUnk_08104ED0[];
extern char gUnk_08104ED2[];
extern char gUnk_08104ED9[];
extern char gUnk_08104EE0[];
extern char gUnk_08104EE7[];

EC SECTION(".text.g1_080A3F4C") FarmerHeldItemAnimation func_080A3F4C(i32 region, u32 rod_level, void * game_state)
{
    FarmerHeldItemAnimation result;
    u8 likeList[0x2d];
    u8 dislikeList[0x2d];
    u8 itemTemp[0x12];
    u32 scratch[8];
    u8 * state = static_cast<u8 *>(game_state);

    result.data = gUnk_08104E4C;
    result.frame = 0;
    __12RucksackItem(&result.item);
    result.unk_0C = false;
    result.unk_0D = false;
    result.remaining = 0x3b;
    result.unk_14 = false;

    // Weighted random pick of the reaction class for this region: the table
    // holds five signed weights per region; scan the cumulative sum.
    i8 roll = (i8)((u32)(rand() >> 8) % 100);
    i32 classIndex = 0;
    {
        u8 cumulative = 0;
        i32 i;
        i8 const * weights = (i8 const *)gUnk_08104EAC + region * 5;
        classIndex = -1;
        for (i = 0; i <= 4; i++)
        {
            i8 weight = weights[i];
            if (weight > 0)
            {
                cumulative = (u8)((i8)cumulative + weight);
                if (roll < (i8)cumulative)
                {
                    classIndex = i;
                    break;
                }
            }
        }
    }

    // Each class covers an inclusive row range of the seasonal catch tables.
    u32 firstRow;
    u32 lastRow;
    i32 row = 0;
    switch ((i8)classIndex)
    {
    case 1: firstRow = 0; lastRow = 3; break;
    case 2: firstRow = 4; lastRow = 7; break;
    case 3: firstRow = 8; lastRow = 0x34; break;
    case 4: firstRow = 0x35; lastRow = 0x3a; break;
    default: row = -1; firstRow = 0; lastRow = 0; break;
    }

    if (row != -1)
    {
        u8 likeCount = 0;
        u8 dislikeCount = 0;
        for (u32 i = 0; i <= 0x2c; i++)
        {
            dislikeList[i] = 0;
            likeList[i] = 0;
        }
        {
            u32 season = (*(u8 *)(state + 0x11) << 0x1e) >> 0x1e;
            char const * table = gUnk_08104ED2;
            switch (season)
            {
            case 0: table = gUnk_08104ED2; break;
            case 1: table = gUnk_08104ED9; break;
            case 2: table = gUnk_08104EE0; break;
            case 3: table = gUnk_08104EE7; break;
            }
            for (u32 candidate = firstRow; candidate <= lastRow; candidate++)
            {
                i8 entry = *(i8 const *)(table + candidate * 0x20 + region);
                if (entry == 0)
                    continue;
                u32 magnitude = (u8)entry;
                if (entry < 0)
                    magnitude = (u8)-entry;
                u32 required = (u8)(magnitude - 1);
                if (rod_level == 6 || required == 7)
                    required = rod_level;
                if ((i8)required != (i8)rod_level)
                    continue;
                if (entry > 0)
                {
                    likeList[(i8)likeCount] = candidate;
                    likeCount++;
                }
                else if (entry < 0)
                {
                    dislikeList[(i8)dislikeCount] = candidate;
                    dislikeCount++;
                }
            }
        }

        if (likeCount != 0 || dislikeCount != 0)
        {
            // When both reactions are possible, 30% of the time the negative
            // list is used instead.
            if ((i8)likeCount > 0 && (i8)dislikeCount > 0)
            {
                if ((u32)(rand() >> 8) % 100 <= 0x45)
                    dislikeCount = 0;
                else
                    likeCount = 0;
            }
            u8 const * chosen;
            u32 count;
            if ((i8)likeCount > (i8)dislikeCount)
            {
                count = likeCount;
                chosen = likeList;
            }
            else
            {
                count = dislikeCount;
                chosen = dislikeList;
            }
            u32 pick;
            if ((i8)count > 1)
                pick = (u32)(rand() >> 8) % count;
            else
                pick = 0;
            row = (i8)chosen[pick];

            // Special rows are validated against player progress; failing
            // rows make the catch empty.
            switch (row - 2)
            {
            case 0:
                if (GetFishingCatchCount(state + 0x2c80, 2) != 0)
                    row = -1;
                break;
            case 1:
                if (GetFishingCatchCount(state + 0x2c80, 3) != 0)
                    row = -1;
                break;
            case 51:
                if (GetFishingCatchCount(state + 0x2c80, 0x35) == 0)
                {
                    // Count rucksack entries in range 0x7a..0x81 with the
                    // 0x10 flag; too few means the row is invalid.
                    u32 matches = 0;
                    for (u32 z = 0; z < 0x12; z++)
                        itemTemp[z] = 0;
                    u8 total = *(u8 *)(state + 0x2c1a);
                    for (u32 slot = 0; slot < total; slot++)
                    {
                        func_0809A970(state + 0x2214, itemTemp, slot);
                        u16 id = *(u16 *)(itemTemp);
                        if ((id == 0x7a || (id >= 0x80 && id <= 0x81))
                            && (*(itemTemp + 0x13) & 0x10) != 0)
                            matches++;
                    }
                    if ((i32)matches <= 2)
                        row = -1;
                }
                else
                    row = -1;
                break;
            case 52:
                if (GetFishingCatchCount(state + 0x2c80, 0x36) != 0)
                    row = -1;
                else
                {
                    u32 packed = (u8)((*(u8 *)(state + 0x12) & 0x1f) + 0xf8);
                    if (packed <= 0xb)
                        row = -1;
                }
                break;
            case 53:
                if (GetFishingCatchCount(state + 0x2c80, 0x37) != 0)
                    row = -1;
                break;
            case 54:
                if (GetFishingCatchCount(state + 0x2c80, 0x38) != 0)
                    row = -1;
                else
                {
                    u32 shipped = 0;
                    u8 * bin = state + 0x54;
                    if (IsDisplayEnabled__C11ShippingBini(bin, 0x3d) != 0)
                        shipped += GetAmountShipped__C11ShippingBini(bin, 0x3d);
                    if (IsDisplayEnabled__C11ShippingBini(bin, 0x3e) != 0)
                        shipped += GetAmountShipped__C11ShippingBini(bin, 0x3e);
                    if (IsDisplayEnabled__C11ShippingBini(bin, 0x3f) != 0)
                        shipped += GetAmountShipped__C11ShippingBini(bin, 0x3f);
                    if (shipped <= 0xc7)
                        row = -1;
                }
                break;
            case 55:
                if (GetFishingCatchCount(state + 0x2c80, 0x39) == 0)
                {
                    u32 kings = 0;
                    if (GetFishingCatchCount(state + 0x2c80, 0x35) != 0)
                        kings = 1;
                    if (GetFishingCatchCount(state + 0x2c80, 0x36) != 0)
                        kings++;
                    if (GetFishingCatchCount(state + 0x2c80, 0x37) != 0)
                        kings = (u8)(kings + 1);
                    if (GetFishingCatchCount(state + 0x2c80, 0x38) != 0)
                        kings = (u8)(kings + 1);
                    if (GetFishingCatchCount(state + 0x2c80, 0x3a) != 0)
                        kings = (u8)(kings + 1);
                    if (kings <= 4)
                        row = -1;
                }
                else
                    row = -1;
                break;
            case 56:
                if (GetFishingCatchCount(state + 0x2c80, 0x3a) != 0)
                    row = -1;
                else if ((u8)SaveProgress_GetFlagE(state) == 0)
                    row = -1;
                break;
            default:
                break;
            }
        }
        else
            row = -1;
    }

    if (row != -1)
    {
        if (row <= 7)
        {
            if (row == 2)
            {
                result.unk_0C = true;
                result.data = GetFishingCatchName(state + 0x2c80, 2);
                result.frame = 0;
            }
            else
            {
                u32 articleId = *(u32 *)((u32 *)gUnk_08104E54 + row);
                u8 article[8];
                u8 tempItem[4];
                __7ArticleUi(article, articleId);
                __12RucksackItemG7Article(tempItem, *(u8 *)article);
                *(u32 *)&result.item = *(u32 *)tempItem;
                __7ArticleUi(scratch, articleId);
                result.data = GetName__C7Article(scratch);
            }
        }
        else
        {
            // Fish rows: compute a random length within the row's range.
            u8 const * lengthInfo = (u8 const *)gUnk_08104ED0 + row * 0x20;
            result.frame = lengthInfo[0];
            i32 spread = lengthInfo[1] - result.frame;
            if (spread > 0)
                result.frame = result.frame + (u32)(rand() >> 8) % (spread + 1);
            u32 foodKind = 0xa2;
            if (result.frame <= 0x19)
                foodKind = 0xa0;
            else if (result.frame <= 0x31)
                foodKind = 0xa1;
            u8 food[8];
            u8 tempItem[4];
            __4FoodUi(food, foodKind);
            u32 packedFood = food[0] | (food[1] << 8) | (food[2] << 16);
            __12RucksackItemG4Food(tempItem, packedFood);
            *(u32 *)&result.item = *(u32 *)tempItem;
            result.data = GetFishingCatchName(state + 0x2c80, row);
            if (row > 0x34)
            {
                result.unk_0D = true;
                result.remaining = row;
            }
        }

        // Record the catch; a brand-new species leaves the record untouched
        // flag-wise but still reports.
        u32 longest = GetLongestFishLength(state + 0x2c80, row);
        u32 firstCatch = longest == 0 ? 1 : 0;
        RecordFishingCatch(state + 0x2c80, row, result.frame);
        (void)firstCatch;
    }

    return result;
}

#endif
