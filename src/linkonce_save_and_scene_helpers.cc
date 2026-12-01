#include "scene.hh"
#include <stdlib.h>
#include <string.h>

struct MenuResourceKey
{
    u32 index;
    u32 resource;
};

struct MenuResourceNode
{
    u8 color;
    MenuResourceNode * parent;
    MenuResourceNode * left;
    MenuResourceNode * right;
    MenuResourceKey item;
};

typedef void (*ResourceDestroy)(void *, u32);

EC void __builtin_delete(void *);
EC void AssignAnimalBase(void *, void const *) asm("__as__6AnimalRC6Animal");
EC u8 * CopySavedAnimalRecords(u8 *, u8 const *);
EC u8 * CopySavedCropRecords(u8 *, u8 const *);
EC void * CopySaveBlock(void *, void const *, u32) asm("memcpy");
EC void RotateFarmReportIndexLeft(MenuResourceNode *, MenuResourceNode **);
EC void RotateFarmReportIndexRight(MenuResourceNode *, MenuResourceNode **);
EC void DestroyTileResourcePack9(void *, u32);
EC void DestroyTileResourcePack12(void *, u32);
EC void TaskNode_Destroy(void *, u32);
EC void DestroyMessageWindow(void *, u32);
EC void HardwareContext_Destroy(void *, u32);

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

EC SECTION(".text.linkonce.before_animal_assignment.080D64C8") u8* CopyFarmSavePayload(u8 * save, u8 const * source)
{
    strcpy(reinterpret_cast<char *>(save), reinterpret_cast<char const *>(source));
    register u32 low asm("r1") = *reinterpret_cast<u16 const *>(source + 0x10) << 22;
    asm("" : "+l"(low));
    low >>= 22;
    asm("" : "+l"(low));
    register u32 old asm("r2") = *reinterpret_cast<u16 *>(save + 0x10);
    asm("" : "+l"(old));
    register u32 preserve asm("r0") = ~0x3FFU;
    asm("" : "+l"(preserve));
    preserve = (preserve & old) | low;
    asm("" : "+l"(preserve));
    *reinterpret_cast<u16 *>(save + 0x10) = preserve;
    register u32 fields asm("r3") = source[0x11];
    asm("" : "+l"(fields));
    register u32 selected asm("r1") = 4;
    asm("" : "+l"(selected));
    selected &= fields;
    asm("" : "+l"(selected));
    old = save[0x11];
    asm("" : "+l"(old));
    preserve = ~4U;
    asm("" : "+l"(preserve));
    register u32 merged asm("r0") = (preserve & old) | selected;
    asm("" : "+l"(merged));
    selected = 8U & fields;
    asm("" : "+l"(selected));
    old = ~8U;
    asm("" : "+l"(old));
    merged = (merged & old) | selected;
    asm("" : "+l"(merged));
    selected = 16U & fields;
    asm("" : "+l"(selected));
    old -= 8;
    asm("" : "+l"(old));
    save[0x11] = (merged & old) | selected;
    register u32 * slot asm("r3") = reinterpret_cast<u32 *>(save + 0x14);
    asm("" : "+l"(slot));
    register i32 counter asm("r1") = 10;
    register u32 const * input asm("r2") = reinterpret_cast<u32 const *>(source + 0x14);
    register i32 end asm("r6") = -1;
    asm("" : "+l"(counter), "+l"(input), "+l"(end));
    do
    {
        register u32 word asm("r0") = *input++;
        asm("" : "+l"(input), "+l"(word));
        *slot++ = word;
        asm("" : "+l"(slot));
        --counter;
    } while (counter != end);
    CopySaveBlock(save + 0x40, source + 0x40, 0x1A0);
    register u32 offset asm("r1") = 0x1E0;
    asm("" : "+l"(offset));
    CopySaveBlock(save + offset, source + offset, 0x21C);
    offset = 0x3FC;
    asm("" : "+l"(offset));
    CopySavedCropRecords(save + offset, source + offset);
    offset = 0x5DC;
    asm("" : "+l"(offset));
    CopySavedAnimalRecords(save + offset, source + offset);
    offset = 0x9C8;
    asm("" : "+l"(offset));
    CopySaveBlock(save + offset, source + offset, 0x10CC);
    return save;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D64C8")

EC SECTION(".text.linkonce.before_animal_assignment.080D657C") u8* CopySavedAnimalRecords(u8 * destination, u8 const * input)
{
    register u8 * save asm("r6") = destination;
    register u8 const * source asm("r4") = input;
    asm("" : "+l"(save), "+l"(source));

    {
        register u32 incoming asm("r1") = *reinterpret_cast<u8 const *>(source + 0);
        asm("" : "+l"(incoming));

        incoming <<= 31;
        asm("" : "+l"(incoming));
        incoming >>= 31;
        asm("" : "+l"(incoming));

        register u32 original asm("r2") = *reinterpret_cast<u8 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x1U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u8 *>(save + 0) = result;
    }

    {
        register u32 incoming asm("r0") = *reinterpret_cast<u16 const *>(source + 0);
        asm("" : "+l"(incoming));

        register u32 selected asm("r1") = 0x7feU;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));

        register u32 original asm("r2") = *reinterpret_cast<u16 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x7feU;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | selected;
        asm("" : "+l"(result));
        *reinterpret_cast<u16 *>(save + 0) = result;
    }

    {
        register u32 incoming asm("r3") = source[1];
        asm("" : "+l"(incoming));
        register u32 selected asm("r1") = 8U;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));
        register u32 original asm("r2") = save[1];
        asm("" : "+l"(original));
        register u32 result asm("r0") = (~8U & original) | selected;
        asm("" : "+l"(result));
        selected = 16U & incoming;
        asm("" : "+l"(selected));
        original = ~16U;
        asm("" : "+l"(original));
        save[1] = (result & original) | selected;
    }

    {
        register u32 incoming asm("r2") = *reinterpret_cast<u32 const *>(source + 0);
        asm("" : "+l"(incoming));

        register u32 selected asm("r0") = 0x1fffe000U;
        asm("" : "+l"(selected));
        incoming &= selected;
        asm("" : "+l"(incoming));

        register u32 original asm("r0") = *reinterpret_cast<u32 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r1") = ~0x1fffe000U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u32 *>(save + 0) = result;
    }

    {
        register u32 value asm("r2") = source[3];
        asm("" : "+l"(value));
        register u32 selected asm("r1") = 0x60;
        asm("" : "+l"(selected));
        selected &= value;
        asm("" : "+l"(selected));
        register u32 original asm("r3") = save[3];
        asm("" : "+l"(original));
        register u32 result asm("r0") = (~0x60U & original) | selected;
        asm("" : "+l"(result));
        value >>= 7;
        asm("" : "+l"(value));
        value <<= 7;
        asm("" : "+l"(value));
        register u32 keep asm("r1") = 0x7f;
        asm("" : "+l"(keep));
        result = (result & keep) | value;
        asm("" : "+l"(result));
        save[3] = result;
    }

    {
        register u32 incoming asm("r1") = *reinterpret_cast<u8 const *>(source + 4);
        asm("" : "+l"(incoming));

        incoming <<= 28;
        asm("" : "+l"(incoming));
        incoming >>= 28;
        asm("" : "+l"(incoming));

        register u32 original asm("r2") = *reinterpret_cast<u8 *>(save + 4);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0xfU;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u8 *>(save + 4) = result;
    }

    {
        register u32 incoming asm("r0") = *reinterpret_cast<u16 const *>(source + 4);
        asm("" : "+l"(incoming));

        register u32 selected asm("r1") = 0x3ff0U;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));

        register u32 original asm("r2") = *reinterpret_cast<u16 *>(save + 4);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x3ff0U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | selected;
        asm("" : "+l"(result));
        *reinterpret_cast<u16 *>(save + 4) = result;
    }

    {
        register u32 incoming asm("r2") = *reinterpret_cast<u32 const *>(source + 4);
        asm("" : "+l"(incoming));

        register u32 selected asm("r0") = 0xffc000U;
        asm("" : "+l"(selected));
        incoming &= selected;
        asm("" : "+l"(incoming));

        register u32 original asm("r0") = *reinterpret_cast<u32 *>(save + 4);
        asm("" : "+l"(original));
        register u32 preserve asm("r1") = ~0xffc000U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u32 *>(save + 4) = result;
    }

    {
        register u8 * output asm("r2") = save + 7;
        asm("" : "+l"(output));
        register i32 remaining asm("r3") = 1;
        register u8 const * input asm("r1") = source + 7;
        register i32 end asm("r5") = -1;
        asm("" : "+l"(remaining), "+l"(input), "+l"(end));
        do
        {
            *output = *input;
            ++output;
            ++input;
            --remaining;
        } while (remaining != end);
    }
    strcpy(reinterpret_cast<char *>(save + 0xC), reinterpret_cast<char const *>(source + 0xC));
    strcpy(reinterpret_cast<char *>(save + 0x1C), reinterpret_cast<char const *>(source + 0x1C));
    u8 * output = save + 0x2C;
    asm("" : "+l"(output));
    i32 remaining = 15;
    source += 0x2C;
    register i32 initialEnd asm("r0") = -1;
    asm("" : "+l"(remaining), "+l"(source), "+l"(initialEnd));
    register i32 end asm("r8") = initialEnd;
    asm("" : "+h"(end));
    do
    {
        CopySaveBlock(output, source, 0x3C);
        output += 0x3C;
        source += 0x3C;
        --remaining;
    } while (remaining != end);
    return save;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D657C")

EC SECTION(".text.linkonce.before_animal_assignment.080D66A4") u8* CopySavedCropRecords(u8 * destination, u8 const * input)
{
    register u8 * save asm("r4") = destination;
    register u8 const * source asm("r6") = input;
    asm("" : "+l"(save), "+l"(source));

    {
        register u32 incoming asm("r1") = *reinterpret_cast<u8 const *>(source + 0);
        asm("" : "+l"(incoming));

        incoming <<= 31;
        asm("" : "+l"(incoming));
        incoming >>= 31;
        asm("" : "+l"(incoming));

        register u32 original asm("r2") = *reinterpret_cast<u8 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x1U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u8 *>(save + 0) = result;
    }

    {
        register u32 incoming asm("r0") = *reinterpret_cast<u16 const *>(source + 0);
        asm("" : "+l"(incoming));

        register u32 selected asm("r1") = 0x7feU;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));

        register u32 original asm("r2") = *reinterpret_cast<u16 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x7feU;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | selected;
        asm("" : "+l"(result));
        *reinterpret_cast<u16 *>(save + 0) = result;
    }

    {
        register u32 incoming asm("r0") = *reinterpret_cast<u8 const *>(source + 1);
        asm("" : "+l"(incoming));

        register u32 selected asm("r1") = 0x8U;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));

        register u32 original asm("r2") = *reinterpret_cast<u8 *>(save + 1);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x8U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | selected;
        asm("" : "+l"(result));
        *reinterpret_cast<u8 *>(save + 1) = result;
    }

    {
        register u32 incoming asm("r2") = *reinterpret_cast<u32 const *>(source + 0);
        asm("" : "+l"(incoming));

        register u32 selected asm("r0") = 0xff000U;
        asm("" : "+l"(selected));
        incoming &= selected;
        asm("" : "+l"(incoming));

        register u32 original asm("r0") = *reinterpret_cast<u32 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r1") = ~0xff000U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u32 *>(save + 0) = result;
    }

    {
        register u32 value asm("r2") = source[2];
        asm("" : "+l"(value));
        register u32 selected asm("r1") = 0x10;
        asm("" : "+l"(selected));
        selected &= value;
        asm("" : "+l"(selected));
        register u32 original asm("r3") = save[2];
        asm("" : "+l"(original));
        register u32 result asm("r0") = (~0x10U & original) | selected;
        asm("" : "+l"(result));
        value >>= 5;
        asm("" : "+l"(value));
        value <<= 5;
        asm("" : "+l"(value));
        register u32 keep asm("r1") = 0x1f;
        asm("" : "+l"(keep));
        result = (result & keep) | value;
        asm("" : "+l"(result));
        save[2] = result;
    }

    {
        register u32 third asm("r2") = source[3];
        register u32 fourth asm("r0") = source[4];
        asm("" : "+l"(third), "+l"(fourth));
        register u32 lowBits asm("r3") = 3;
        asm("" : "+l"(lowBits));
        fourth &= lowBits;
        asm("" : "+l"(fourth));
        register u32 selected asm("r1") = third >> 8;
        asm("" : "+l"(selected), "+l"(third));
        save[3] = third;
        selected = (selected | fourth) & lowBits;
        asm("" : "+l"(selected));
        register u32 original asm("r2") = save[4];
        asm("" : "+l"(original));
        register u32 updated asm("r0") = (~3U & original) | selected;
        asm("" : "+l"(updated));
        save[4] = updated;
    }
    strcpy(reinterpret_cast<char *>(save + 8), reinterpret_cast<char const *>(source + 8));
    struct CropSlot { u32 words[12]; };
    struct CropHistory { u32 words[2]; };
    register CropSlot * output asm("ip") = reinterpret_cast<CropSlot *>(0x18 + save);
    asm("" : "+h"(output));
    i32 remaining = 7;
    asm("" : "+l"(remaining));
    register CropSlot const * item asm("r2") = reinterpret_cast<CropSlot const *>(source + 0x18);
    asm("" : "+l"(item));
    i32 end = -1;
    asm("" : "+l"(end));
    do
    {
        register CropSlot * to asm("r1") = output;
        asm("" : "+l"(to));
        register CropSlot const * from asm("r0") = item;
        asm("" : "+l"(from));
        *to = *from;
        ++output;
        asm("" : "+h"(output));
        ++item;
        --remaining;
    } while (remaining != end);
    register u32 offset asm("r0") = 0x198;
    asm("" : "+l"(offset));
    register CropHistory * history asm("r3") = reinterpret_cast<CropHistory *>(save + offset);
    asm("" : "+l"(history));
    remaining = 7;
    asm("" : "+l"(remaining));
    register CropHistory const * entry asm("r2") = reinterpret_cast<CropHistory const *>(source + offset);
    asm("" : "+l"(entry));
    register i32 endLow asm("r5") = -1;
    asm("" : "+l"(endLow));
    register i32 historyEnd asm("r9") = endLow;
    asm("" : "+h"(historyEnd));
    register i32 step asm("r7");
    do
    {
        register CropHistory * to asm("r1") = history;
        asm("" : "+l"(to));
        register CropHistory const * from asm("r0") = entry;
        asm("" : "+l"(from));
        // Keep this pair transfer in two Thumb instructions; agbcp spills with these live cursors.
        asm volatile("ldmia %0!, {r5, r7}\n\tstmia %1!, {r5, r7}"
                     : "+l"(from), "+l"(to) : : "r5", "r7", "memory");
        ++history;
        asm("" : "+l"(history));
        ++entry;
        step = -1;
        asm("" : "+l"(step));
        remaining += step;
    } while (remaining != historyEnd);
    offset = 0x1D8;
    asm("" : "+l"(offset));
    register u32 * target asm("r2") = reinterpret_cast<u32 *>(save + offset);
    asm("" : "+l"(target));
    register i32 count asm("r3") = 1;
    register u32 const * tail asm("r1") = reinterpret_cast<u32 const *>(source + offset);
    asm("" : "+l"(count), "+l"(tail));
    register i32 tailEnd asm("r5") = step;
    asm("" : "+l"(tailEnd));
    do
    {
        *target++ = *tail++;
        --count;
    } while (count != tailEnd);
    return save;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D66A4")

EC SECTION(".text.linkonce.before_animal_assignment.080D67C8") u8* CopyAnimalSaveFields(u8 * animal, u8 const * source)
{
    AssignAnimalBase(animal, source);
    animal[0x1C] = source[0x1C];
    register u32 incoming asm("r3") = source[0x1D];
    asm("" : "+l"(incoming));
    register u32 first asm("r1") = (incoming << 31) >> 31;
    asm("" : "+l"(first));
    register u32 oldFlags asm("r2") = animal[0x1D];
    asm("" : "+l"(oldFlags));
    register u32 flags asm("r0") = (~1U & oldFlags) | first;
    asm("" : "+l"(flags));
    register u32 second asm("r1") = 2U & incoming;
    asm("" : "+l"(second));
    register u32 preserve asm("r2") = ~2U;
    asm("" : "+l"(preserve));
    animal[0x1D] = (flags & preserve) | second;
    *reinterpret_cast<u32 *>(animal + 0x20) = *reinterpret_cast<u32 const *>(source + 0x20);
    struct Pair { u32 first; u32 second; };
    *reinterpret_cast<Pair *>(animal + 0x24) = *reinterpret_cast<Pair const *>(source + 0x24);
    register u32 firstField asm("r1") = (*reinterpret_cast<u16 const *>(source + 0x2C) << 22U);
    asm("" : "+l"(firstField));
    firstField >>= 22;
    asm("" : "+l"(firstField));
    register u32 lowOld asm("r2") = *reinterpret_cast<u16 *>(animal + 0x2C);
    asm("" : "+l"(lowOld));
    register u32 lowPreserve asm("r0") = ~0x3FFU;
    asm("" : "+l"(lowPreserve));
    *reinterpret_cast<u16 *>(animal + 0x2C) = (lowPreserve & lowOld) | firstField;
    register u8 const * sourceFlags asm("r0") = source + 0x2D;
    asm("" : "+l"(sourceFlags));
    register u32 inputFlags asm("r0") = *sourceFlags;
    asm("" : "+l"(inputFlags));
    register u8 * destinationFlags asm("r3") = animal + 0x2D;
    asm("" : "+l"(destinationFlags));
    register u32 middle asm("r1") = inputFlags & 0x1C;
    asm("" : "+l"(middle));
    register u32 middleOld asm("r2") = *destinationFlags;
    asm("" : "+l"(middleOld));
    register u32 middlePreserve asm("r0") = ~0x1CU;
    asm("" : "+l"(middlePreserve));
    *destinationFlags = (middlePreserve & middleOld) | middle;
    register u32 finalBits asm("r2") = *reinterpret_cast<u32 const *>(source + 0x2C);
    asm("" : "+l"(finalBits));
    finalBits &= 0x1FE000;
    asm("" : "+l"(finalBits));
    *reinterpret_cast<u32 *>(animal + 0x2C) =
        (*reinterpret_cast<u32 *>(animal + 0x2C) & ~0x1FE000U) | finalBits;
    return animal;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D67C8")

EC SECTION(".text.linkonce.after_animal_assignment.080D6B40") u8* CopySavedActorSlotCollections(u8 * destination, u8 const * input)
{
    register u8 * save asm("r5") = destination;
    register u8 const * source asm("r6") = input;

    struct SavedEntry { u32 first; u32 second; };
    asm("" : "+l"(save), "+l"(source));
    *reinterpret_cast<u32 *>(save) = *reinterpret_cast<u32 const *>(source);
    register u32 incoming asm("r3") = source[4];
    asm("" : "+l"(incoming));
    register u32 first asm("r1") = (incoming << 31) >> 31;
    asm("" : "+l"(first));
    register u32 oldFlags asm("r2") = save[4];
    asm("" : "+l"(oldFlags));
    register u32 flags asm("r0") = (~1U & oldFlags) | first;
    asm("" : "+l"(flags));
    register u32 second asm("r1") = 2U & incoming;
    asm("" : "+l"(second));
    register u32 preserve asm("r2") = ~2U;
    asm("" : "+l"(preserve));
    save[4] = (flags & preserve) | second;

    {
        register u32 countOffset asm("r0") = 8;
        asm("" : "+l"(countOffset));
        register u32 * countSlot asm("ip") = reinterpret_cast<u32 *>(countOffset + save);
        asm("" : "+h"(countSlot));
        *reinterpret_cast<u32 *>(save + 8) = 0;
        u32 count;
        count = *reinterpret_cast<u32 const *>(source + 8);
        asm("" : "+l"(count));
        register u32 inputOffset asm("r0") = 12;

        register SavedEntry const * first asm("r1") = reinterpret_cast<SavedEntry const *>(source + inputOffset);
        asm("" : "+l"(first));
        register u32 bytes asm("r0");
        bytes = count * 8;
        asm("" : "+l"(bytes), "+l"(count));
        register SavedEntry const * end asm("r4") = reinterpret_cast<SavedEntry const *>(bytes + reinterpret_cast<u32>(first));
        asm("" : "+l"(end));
        register SavedEntry const * item asm("r2") = first;
        const u32 outputOffset = 12;
        register SavedEntry * output asm("r3") = reinterpret_cast<SavedEntry *>(save + outputOffset);
        asm("" : "+l"(item), "+l"(output));
        for (; item != end; ++item, ++output)
        {
            if (output)
                *output = *item;
        }
        register u32 * finalCount asm("r2") = countSlot;
        asm("" : "+l"(finalCount), "+l"(count));
        *finalCount = count;
    }

    {
        register u32 countOffset asm("r0") = 252;
        asm("" : "+l"(countOffset));
        register u32 * countSlot asm("ip") = reinterpret_cast<u32 *>(countOffset + save);
        asm("" : "+h"(countSlot));

        register u32 const * countInput asm("r1") = reinterpret_cast<u32 const *>(source + 0xFC);
        asm("" : "+l"(countInput));
        register u32 zero asm("r0") = 0;
        asm("" : "+l"(zero));
        register u32 * clearCount asm("r2") = countSlot;
        asm("" : "+l"(clearCount), "+l"(countInput), "+l"(zero));
        *clearCount = zero;

        u32 count;
        count = *countInput;
        asm("" : "+l"(count));
        register u32 inputOffset asm("r0") = 256;
        asm("" : "+l"(inputOffset));
        register SavedEntry const * first asm("r1") = reinterpret_cast<SavedEntry const *>(source + inputOffset);
        asm("" : "+l"(first));
        register u32 bytes asm("r0");
        bytes = count * 8;
        asm("" : "+l"(bytes), "+l"(count));
        register SavedEntry const * end asm("r4") = reinterpret_cast<SavedEntry const *>(bytes + reinterpret_cast<u32>(first));
        asm("" : "+l"(end));
        register SavedEntry const * item asm("r2") = first;

        asm("" : "+l"(item));
        register u32 outputOffset asm("r0") = 256;
        asm("" : "+l"(outputOffset));

        register SavedEntry * output asm("r3") = reinterpret_cast<SavedEntry *>(save + outputOffset);
        asm("" : "+l"(item), "+l"(output));
        for (; item != end; ++item, ++output)
        {
            if (output)
                *output = *item;
        }
        register u32 * finalCount asm("r2") = countSlot;
        asm("" : "+l"(finalCount), "+l"(count));
        *finalCount = count;
    }

    {
        register u32 offset asm("r0") = 288;
        asm("" : "+l"(offset));
        register SavedEntry * output asm("r2") = reinterpret_cast<SavedEntry *>(save + offset);
        asm("" : "+l"(output), "+l"(offset));
        register SavedEntry const * input asm("r0") = reinterpret_cast<SavedEntry const *>(source + offset);
        asm("" : "+l"(input));
        register u32 second asm("r1") = input->second;
        asm("" : "+l"(second), "+l"(input));
        output->first = input->first;
        output->second = second;
    }

    {
        register u32 offset asm("r0") = 296;
        asm("" : "+l"(offset));
        register SavedEntry * output asm("r2") = reinterpret_cast<SavedEntry *>(save + offset);
        asm("" : "+l"(output), "+l"(offset));
        register SavedEntry const * input asm("r0") = reinterpret_cast<SavedEntry const *>(source + offset);
        asm("" : "+l"(input));
        register u32 second asm("r1") = input->second;
        asm("" : "+l"(second), "+l"(input));
        output->first = input->first;
        output->second = second;
    }
    return save;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D6B40")

EC SECTION(".text.linkonce.after_farm_report.080E21E0") void RebalanceMenuResourceIndex(MenuResourceNode * node, MenuResourceNode ** root)
{
    node->color = 0;
    if (node != *root)
    {
        MenuResourceNode * parent = node->parent;
        if (!parent->color)
        {
            u32 black = 1;
            u32 red = 0;
            asm("" : "+l"(black), "+l"(red));
        rebalance:
            {
                MenuResourceNode * grandparent = parent->parent;
                MenuResourceNode * uncle = grandparent->left;
                register u32 uncleColor asm("r1");
                if (parent == uncle)
                {
                    uncle = grandparent->right;
                    if (uncle)
                    {
                        uncleColor = uncle->color;
                        asm("" : "+l"(uncleColor));
                        if (!uncleColor)
                            goto recolor;
                    }
                    if (node == node->parent->right)
                    {
                        node = node->parent;
                        RotateFarmReportIndexLeft(node, root);
                    }
                    node->parent->color = black;
                    asm("" : : "m"(node->parent));
                    node->parent->parent->color = red;
                    asm("" : : "m"(node->parent));
                    RotateFarmReportIndexRight(node->parent->parent, root);
                }
                else if (uncle && (uncleColor = uncle->color))
                    goto rotateLeft;
                else if (uncle)
                {
                recolor:
                    parent->color = black;
                    uncle->color = black;
                    asm("" : : "m"(node->parent));
                    node->parent->parent->color = uncleColor;
                    asm("" : : "m"(node->parent));
                    node = node->parent->parent;
                }
                else
                {
                rotateLeft:
                    if (node == node->parent->left)
                    {
                        node = node->parent;
                        RotateFarmReportIndexRight(node, root);
                    }
                    node->parent->color = black;
                    asm("" : : "m"(node->parent));
                    node->parent->parent->color = red;
                    asm("" : : "m"(node->parent));
                    RotateFarmReportIndexLeft(node->parent->parent, root);
                }
                if (node == *root)
                    goto finish;
                parent = node->parent;
                asm("" : "+l"(parent));
                if (!parent->color)
                    goto rebalance;
            }
        }
    }
    finish:
    (*root)->color = 1;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E21E0")

EC SECTION(".text.linkonce.after_farm_report.080E4D50") void DestroyResourcePack9Scene(u8 * scene, u32 flags)
{
    register u32 offset asm("r1") = 0x5B0;
    asm("" : "+l"(offset));
    DestroyTileResourcePack9(scene + offset, 2);
    offset = 0x594;
    asm("" : "+l"(offset));
    TaskNode_Destroy(scene + offset, 2);
    offset = 0x588;
    asm("" : "+l"(offset));
    TaskNode_Destroy(scene + offset, 2);

    offset = 0x554;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x550;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x52c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x528;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x504;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x500;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4dc;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4d8;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4b4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4b0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x48c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x488;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x464;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x460;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x43c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 8))[3](child, 3);
    }

    offset = 0x438;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x434;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x430;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x42c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x428;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x424;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x420;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x41c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x418;
    asm("" : "+l"(offset));
    register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
    asm("" : "+l"(slot));
    void * window = *slot;
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(scene, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E4D50")

EC SECTION(".text.linkonce.after_farm_report.080E4FF0") void DestroyResourcePack12Scene(u8 * scene, u32 flags)
{
    register u8 * context asm("r5") = scene;
    u32 releaseFlags = flags;
    asm("" : "+l"(context), "+l"(releaseFlags));
    register u32 offset asm("r1") = 0x83C;
    asm("" : "+l"(offset));
    DestroyTileResourcePack12(context + offset, 2);
    offset = 0x830;
    asm("" : "+l"(offset));
    TaskNode_Destroy(context + offset, 2);
    offset = 0x824;
    asm("" : "+l"(offset));
    TaskNode_Destroy(context + offset, 2);

    offset = 0x7ec;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x7e8;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x7c4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x7c0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x79c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x798;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x754;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x750;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x72c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x728;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x6a4;
    asm("" : "+l"(offset));
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 0x64;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0") = 0x6a4;
                asm("" : "+l"(startOffset));
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0x6a0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x61c;
    asm("" : "+l"(offset));
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 0x64;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0") = 0x61c;
                asm("" : "+l"(startOffset));
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0x618;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5f4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5f0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5cc;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5c8;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5a4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5a0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x57c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x578;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x554;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x550;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x544;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 8))[3](child, 3);
    }

    offset = 0x540;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x53c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x538;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x534;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x530;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x52c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x528;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x524;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x520;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x51C;
    asm("" : "+l"(offset));
    register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
    asm("" : "+l"(slot));
    void * window = *slot;
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(context, releaseFlags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E4FF0")

#undef LINKONCE_END
