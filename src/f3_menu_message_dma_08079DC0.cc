#include "prelude.h"
#include "dma_queue.hh"
#include <stdlib.h>

EC void *func_080D3BC0(u32);
EC DmaTransferQueue *HardwareContext_GetDmaQueue(void *);
extern void * const gUnk_0810828C[];

EC SECTION(".text.f3_08079DC0")
void func_08079DC0(void * self)
{
    register u8 * object asm("r6") = static_cast<u8 *>(self);
    u8 * currentAddress = object + 0x840;
    register u32 shifted asm("r2") = 0x842;
    register u32 current asm("r0");
    register u32 limit asm("r1");
    asm volatile(
        "add r1, r6, %0\n\t"
        "ldrh %1, [%3]\n\t"
        "lsl %0, %1, #0x10\n\t"
        "ldrh %2, [r1]"
        : "+r"(shifted), "=r"(current), "=r"(limit)
        : "r"(currentAddress)
        : "memory", "cc");
    i32 textIndex;
    register u32 tile asm("r5");
    register u32 row asm("r0");
    if (current > limit)
    {
        row = shifted >> 0x14;
        textIndex = row + 8;
        tile = row + 10;
        row = 0xf;
    }
    else
    {
        row = shifted >> 0x14;
        textIndex = row - 2;
        tile = 0xf;
    }
    tile &= row;

    struct MenuTextStack
    {
        u32 outgoing[3];
        char text[32];
        u32 fillSize;
        u32 drawSize;
        u32 queueSize;
        u32 insertCount;
        DmaCommand * allocation;
    } stack;
    register u8 * tiles asm("r4");
    asm volatile(
        "add r0, sp, #0x2c\n\t"
        "movs r3, #0x1c\n\t"
        "mov r8, r3\n\t"
        "movs r4, #2\n\t"
        "mov sb, r4\n\t"
        "mov r1, r8\n\t"
        "strh r1, [r0]\n\t"
        "mov r2, sb\n\t"
        "strh r2, [r0, #2]\n\t"
        "ldr r0, [sp, #0x2c]\n\t"
        "add %0, r6, #0\n\t"
        "add %0, #0x14\n\t"
        "add r1, %0, #0\n\t"
        "movs r2, #0\n\t"
        "bl FillMessageTiles"
        : "=r"(tiles)
        :
        : "r0", "r1", "r2", "r3", "r8", "r9", "memory", "cc");

    if (textIndex >= 0)
    {
        register u32 messagesOffset asm("r0") = 0xa5c;
        register void *** messages asm("r3");
        asm volatile("add %0, r6, %1" : "=r"(messages) : "r"(messagesOffset));
        register void ** messageEntries asm("r2") = (void **) gUnk_0810828C;
        u32 messageOffset = textIndex * 2;
        register u32 tableOffset asm("r7") = 0x858;
        i16 * messageTable = reinterpret_cast<i16 *>(object + tableOffset);
        i16 messageIndex = *reinterpret_cast<i16 *>(reinterpret_cast<u8 *>(messageTable) + messageOffset);
        messages[0] = (void **) messageEntries[messageIndex];
        register char const * text asm("r1") = *(char const **) messages[0];
        if (text != 0)
        {
            asm volatile(
                "add r0, r6, #0\n\t"
                "add r2, sp, #0xc\n\t"
                "bl func_0807A708"
                :
                :
                : "r0", "r1", "r2", "r3", "memory", "cc");
            asm volatile(
                "movs r2, #1\n\t"
                "add r0, sp, #0x30\n\t"
                "mov r3, r8\n\t"
                "strh r3, [r0]\n\t"
                "mov r7, sb\n\t"
                "strh r7, [r0, #2]\n\t"
                "ldr r0, [sp, #0x30]\n\t"
                "add r1, sp, #0xc\n\t"
                "str r1, [sp]\n\t"
                "movs r1, #0\n\t"
                "str r1, [sp, #4]\n\t"
                "str r2, [sp, #8]\n\t"
                "add r1, r4, #0\n\t"
                "movs r2, #0\n\t"
                "movs r3, #0\n\t"
                "bl DrawMessageTileStringWithColors"
                :
                :
                : "r0", "r1", "r2", "r3", "r7", "memory", "cc");
        }
    }

    DmaTransferQueue * queue = HardwareContext_GetDmaQueue(object);
    u8 * dmaDestination = reinterpret_cast<u8 *>(0x06000c00) + tile * 7 * 256;
    register DmaCommand * initCommand asm("r0");
    asm volatile("add %0, sp, #0xc" : "=r"(initCommand));
    register u8 * tileArgument asm("r1") = tiles;
    register u32 commandSize asm("r3") = 0x700;
    DmaCommand_InitializeCopy(initCommand, tileArgument, dmaDestination, commandSize);
    register DmaCommand * valueCommand asm("r4") = reinterpret_cast<DmaCommand *>(stack.text);
    register DmaCommand const * savedValue asm("r9") = valueCommand;
    register DmaCommand * end asm("r1") = queue->end;
    register DmaCommand * capacity asm("r0") = queue->capacity_end;
    if (end != capacity)
    {
        if (end != 0)
        {
            register DmaCommand * destination asm("r0") = end;
            register u8 * copyStack asm("sp");
            asm volatile("" : "=r"(copyStack));
            register DmaCommand const * source asm("r1") = reinterpret_cast<DmaCommand *>(copyStack + 0xc);
            *destination = *source;
        }
        ++queue->end;
    }
    else
    {
        register DmaCommand * position asm("r10") = end;
        stack.insertCount = 1;
        register DmaCommand * begin asm("r0") = queue->begin;
        register i32 difference asm("r0") = reinterpret_cast<u8 *>(position) - reinterpret_cast<u8 *>(begin);
        register u32 cachedSize asm("r4") = difference >> 4;
        stack.queueSize = cachedSize;
        register u32 const * countAddress asm("r1") = &stack.insertCount;
        register u32 const * growthAddress asm("r0") = &stack.queueSize;
        asm volatile(
            "cmp r4, #1\n\t"
            "bcs 1f\n\t"
            "add r0, r1, #0\n"
            "1:"
            : "+r"(growthAddress)
            : "r"(countAddress), "r"(cachedSize)
            : "cc");
        register u32 growth asm("r0") = *growthAddress;
        register u32 total asm("r0") = cachedSize + growth;
        register u32 bytes asm("r8");
        register DmaCommand * allocationResult asm("r0");
        if (total != 0)
        {
            register u32 allocationBytes asm("r4") = total * sizeof(DmaCommand);
            allocationResult = static_cast<DmaCommand *>(malloc(allocationBytes));
            bytes = allocationBytes;
            if (allocationResult == 0)
                allocationResult = static_cast<DmaCommand *>(func_080D3BC0(bytes));
        }
        else
        {
            allocationResult = 0;
            bytes = reinterpret_cast<u32>(allocationResult);
        }
        register DmaCommand * output asm("r4") = allocationResult;
        stack.allocation = output;
        register DmaCommand * input asm("r2") = queue->begin;
        register DmaCommand * copyOutput asm("r3") = output;
        if (input != position)
        {
            do
            {
                if (copyOutput != 0)
                    *copyOutput = *input;
                ++input;
                ++copyOutput;
            }
            while (input != position);
        }
        output = copyOutput;
        register u32 count asm("r0") = stack.insertCount;
        if (count == 1)
        {
            if (output != 0)
            {
                register DmaCommand * destination asm("r0") = output;
                register DmaCommand const * source asm("r1") = savedValue;
                *destination = *source;
            }
            ++output;
        }
        else
        {
            register u32 remaining asm("r3") = count;
            register DmaCommand * tail asm("r2") = output;
            while (remaining != 0)
            {
                if (tail != 0)
                    *tail = *savedValue;
                --remaining;
                ++tail;
            }
            output = tail;
        }
        register DmaCommand * destroyEnd asm("r2") = queue->end;
        register DmaCommand * destroyBegin asm("r0") = queue->begin;
        register DmaCommand * cursor asm("r1") = destroyBegin;
        if (destroyBegin != destroyEnd)
        {
            do
                ++cursor;
            while (cursor != destroyEnd);
        }
        if (destroyBegin != 0)
            free(destroyBegin);
        register u32 newEnd asm("r0") = reinterpret_cast<u32>(stack.allocation);
        newEnd += bytes;
        asm volatile("" : : "r"(newEnd) : "memory");
        register DmaCommand * newBegin asm("r7") = stack.allocation;
        queue->begin = newBegin;
        queue->end = output;
        queue->capacity_end = reinterpret_cast<DmaCommand *>(newEnd);
    }
}
