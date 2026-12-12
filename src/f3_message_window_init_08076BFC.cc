#include "prelude.h"
#include "dma_queue.hh"
#include <stdlib.h>
#include <string.h>

EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC DmaTransferQueue * HardwareContext_GetDmaQueue(void *);
EC void * __builtin_new(u32);
EC void * func_08075B00(void *, void *, void *, void *, u32);
EC void * func_080D3BC0(u32);
EC void FillMessageTiles(u32, void *, u32);
EC void DrawMessageTileString(u32, void *, u32, u32, char const *);
EC u32 vtable_unk_080E7B88[];

EC SECTION(".text.f3_08076BFC")
void * func_08076BFC(void * self, void * hwctx, void * arg3, void * arg4, char const * text)
{
    register u8 * object asm("r9") = static_cast<u8 *>(self);
    register u8 * hardware asm("r7") = static_cast<u8 *>(hwctx);
    register void * third asm("r8") = arg3;
    register void * fourth asm("r6") = arg4;

    struct ConstructorStack
    {
        u32 outgoing[2];
        DmaCommand command;
        u32 params1;
        u32 params2;
        u32 params3;
        u32 queueSize;
        u32 insertCount;
        u32 positionSave;
        u32 allocation;
    } stack;

    *reinterpret_cast<void **>(object + 0x5b4) = vtable_unk_080E7B88;
    *reinterpret_cast<void **>(object) = hardware;
    u8 * resource = static_cast<u8 *>(__builtin_new(0x4c));
    void * tasks = HardwareContext_GetFrameTasks(hardware);
    void * display = HardwareContext_GetDisplayRegisters(hardware);
    {
        void * created = func_08075B00(resource, fourth, tasks, display, 0x0600f000);
        (void) created;
        asm volatile(
            "mov r1, r9\n\t"
            "str r0, [r1, #4]"
            :
            :
            : "r1", "memory");
    }
    register u8 * addr58c asm("r0") = object + 0x58c;
    register void * thirdCopy asm("r2") = third;
    asm volatile("str r2, [r0, #0]" : : "r"(addr58c), "r"(thirdCopy) : "memory");
    u16 * halfwordSlot = reinterpret_cast<u16 *>(object + (0xb2 << 3));
    register u32 zero asm("r0") = 0;
    *halfwordSlot = zero;
    {
        u8 * p594 = object + 0x594;
        *reinterpret_cast<u32 *>(p594) = zero;
        *reinterpret_cast<u32 *>(p594 + 4) = zero;
        u8 * p59c = object + 0x59c;
        *reinterpret_cast<u32 *>(p59c + 4) = zero;
        u8 * p5a4 = object + 0x5a4;
        *reinterpret_cast<u32 *>(p5a4) = zero;
        *reinterpret_cast<u32 *>(p5a4 + 4) = zero;
        u8 * p5ac = object + 0x5ac;
        *reinterpret_cast<u32 *>(p5ac + 4) = zero;
    }

    asm volatile(
        "add r0, sp, #0x1c\n\t"
        "mov r5, #0x16\n\t"
        "mov r6, #2\n\t"
        "strh r5, [r0]\n\t"
        "strh r6, [r0, #2]\n\t"
        "ldr r0, [sp, #0x1c]\n\t"
        "mov r4, r9\n\t"
        "add r4, #0xc\n\t"
        "add r1, r4, #0\n\t"
        "mov r2, #0\n\t"
        "bl FillMessageTiles"
        :
        :
        : "r0", "r1", "r2", "r3", "r4", "r5", "r6", "memory", "cc");
    register u32 length asm("r1");
    asm volatile(
        "ldr r0, [sp, #0x58]\n\t"
        "bl strlen\n\t"
        "add r1, r0, #0"
        : "=r"(length)
        :
        : "r0", "r2", "r3", "memory", "cc");
    register u32 parity asm("r0") = length & 1;
    if (parity == 0)
    {
        asm volatile(
            "sub r2, r5, r1\n\t"
            "lsl r2, r2, #2\n\t"
            "add r0, sp, #0x20\n\t"
            "strh r5, [r0]\n\t"
            "strh r6, [r0, #2]\n\t"
            "ldr r0, [sp, #0x20]\n\t"
            "ldr r3, [sp, #0x58]\n\t"
            "str r3, [sp]\n\t"
            "add r1, r4, #0\n\t"
            "mov r3, #0\n\t"
            "bl DrawMessageTileString"
            :
            :
            : "r0", "r1", "r2", "r3", "memory", "cc");
        goto drawDone;
    }
    asm volatile(
        "mov r2, #0x15\n\t"
        "sub r2, r2, r1\n\t"
        "lsl r2, r2, #2\n\t"
        "add r0, sp, #0x24\n\t"
        "strh r5, [r0]\n\t"
        "strh r6, [r0, #2]\n\t"
        "ldr r0, [sp, #0x24]\n\t"
        "ldr r5, [sp, #0x58]\n\t"
        "str r5, [sp]\n\t"
        "add r1, r4, #0\n\t"
        "mov r3, #0\n\t"
        "bl DrawMessageTileString"
        :
        :
        : "r0", "r1", "r2", "r3", "r5", "memory", "cc");
drawDone:
    DmaTransferQueue * queue = HardwareContext_GetDmaQueue(hardware);
    register u8 * tileArgument asm("r1") = object;
    tileArgument += 0xc;
    register u32 commandSize asm("r3") = 0xb0;
    commandSize <<= 3;
    register DmaTransferQueue * queueSaved asm("r6") = queue;
    register DmaCommand * initCommand asm("r0");
    asm volatile("add %0, sp, #0xc" : "=r"(initCommand));
    register void * vram asm("r2") = reinterpret_cast<void *>(0x06008020);
    DmaCommand_InitializeCopy(initCommand, tileArgument, vram, commandSize);
    register DmaCommand * valueCommand asm("r7") = reinterpret_cast<DmaCommand *>(&stack.command);
    register DmaCommand const * savedValue asm("r8") = valueCommand;
    register DmaCommand * end asm("r1") = queueSaved->end;
    register DmaCommand * capacity asm("r0") = queueSaved->capacity_end;
    if (end != capacity)
    {
        if (end != 0)
        {
            register DmaCommand * destination asm("r0") = end;
            register DmaCommand const * source asm("r1") = savedValue;
            *destination = *source;
        }
        ++queueSaved->end;
    }
    else
    {
        stack.positionSave = reinterpret_cast<u32>(end);
        stack.insertCount = 1;
        register DmaCommand * begin asm("r0") = queueSaved->begin;
        register DmaCommand * position asm("r5") = end;
        asm volatile("" : "+r"(position));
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
        register u32 bytes asm("sl");
        asm volatile(
            "cmp r0, #0\n\t"
            "beq 1f\n\t"
            "lsl r4, r0, #4\n\t"
            "add r0, r4, #0\n\t"
            "bl malloc\n\t"
            "mov sl, r4\n\t"
            "cmp r0, #0\n\t"
            "bne 2f\n\t"
            "mov r0, sl\n\t"
            "bl func_080D3BC0\n\t"
            "b 2f\n"
            "1:\n\t"
            "movs r0, #0\n\t"
            "mov sl, r0\n"
            "2:"
            : "+r"(total), "=r"(bytes)
            :
            : "r1", "r2", "r3", "r4", "memory", "cc");
        register DmaCommand * allocationResult asm("r0") = reinterpret_cast<DmaCommand *>(total);
        register DmaCommand * output asm("r5") = allocationResult;
        stack.allocation = reinterpret_cast<u32>(output);
        register DmaCommand * input asm("r2") = queueSaved->begin;
        register DmaCommand * copyOutput asm("r3") = output;
        register u32 positionReload asm("r7") = stack.positionSave;
        if (input != reinterpret_cast<DmaCommand *>(positionReload))
        {
            do
            {
                if (copyOutput != 0)
                    *copyOutput = *input;
                ++input;
                ++copyOutput;
            }
            while (input != reinterpret_cast<DmaCommand *>(stack.positionSave));
        }
        output = copyOutput;
        register u32 count asm("r0") = stack.insertCount;
        if (count == 1)
        {
            asm volatile(
                "cmp r5, #0\n\t"
                "beq 1f\n\t"
                "add r0, r5, #0\n\t"
                "mov r1, r8\n\t"
                "ldmia r1!, {r2, r3, r4}\n\t"
                "stmia r0!, {r2, r3, r4}\n\t"
                "ldr r1, [r1]\n\t"
                "str r1, [r0]\n"
                "1:\n\t"
                "add r5, #0x10"
                : "+r"(output)
                :
                : "r0", "r1", "r2", "r3", "r4", "memory", "cc");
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
        register DmaCommand * destroyEnd asm("r2") = queueSaved->end;
        register DmaCommand * destroyBegin asm("r0") = queueSaved->begin;
        register DmaCommand * cursor asm("r1") = destroyBegin;
        if (destroyBegin != destroyEnd)
        {
            do
                ++cursor;
            while (cursor != destroyEnd);
        }
        register DmaCommand * freeArg asm("r0") = destroyBegin;
        asm volatile(
            "cmp r0, #0\n\t"
            "beq 1f\n\t"
            "bl free\n"
            "1:"
            : "+r"(freeArg)
            :
            : "r1", "r2", "r3", "memory", "cc");
        register u32 newEnd asm("r0") = stack.allocation;
        newEnd += bytes;
        asm volatile("" : : "r"(newEnd) : "memory");
        register u32 allocReload asm("r7") = stack.allocation;
        asm volatile("" : "+r"(allocReload));
        queueSaved->begin = reinterpret_cast<DmaCommand *>(allocReload);
        queueSaved->end = output;
        queueSaved->capacity_end = reinterpret_cast<DmaCommand *>(newEnd);
    }
    return object;
}
