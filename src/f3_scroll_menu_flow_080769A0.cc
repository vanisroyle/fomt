#include "prelude.h"

EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetHeldKeys(void *);
EC u32 HardwareContext_GetPressedKeys(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void DisplayFadeTask_Destroy(void *, u32);
EC i32 func_08076BEC(void *);
EC void func_08076BE0(void *, i32);
EC void func_0807628C(void *);
EC u32 gDisplayFadeTaskVtable[];

EC SECTION(".text.f3_080769A0")
void func_080769A0(void * self)
{
    u32 storage[6];
    register u8 * context asm("r6") = static_cast<u8 *>(self);
    register u8 * display asm("r0") = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(context));
    register u16 * zeroSlot asm("r1") = reinterpret_cast<u16 *>(storage);
    register u32 mask asm("r2") = 0x3f;
    zeroSlot[0] = mask;
    display += 0x50;
    *reinterpret_cast<u16 *>(display) = mask;
    register u8 * contextArg asm("r0") = context;
    display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(contextArg));
    register u8 * displayArg asm("r1") = display;
    register u8 * task asm("r4") = reinterpret_cast<u8 *>(&storage[1]);
    register u32 zero asm("r0") = 0;
    storage[1] = zero;
    *reinterpret_cast<u32 *>(task + 4) = zero;
    storage[3] = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    register void * fade asm("r0");
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    DisplayFade_Initialize(fade, displayArg);
    register u32 duration asm("r1") = 0x889;
    asm volatile("add %0, sp, #0x10" : "=r"(fade));
    register u32 one2 asm("r2") = 1;
    register u32 one3 asm("r3") = 1;
    DisplayFade_StartIn(fade, duration, one2, one3);
    contextArg = context;
    {
        register void * tasks asm("r0") = HardwareContext_GetFrameTasks(contextArg);
        typedef void (*TaskMethod)(void *, void *);
        register u8 * taskObject asm("r1") = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
        register TaskMethod method asm("r2") = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
        register u8 * taskArg asm("r1") = task;
        method(tasks, taskArg);
    }
    register i32 exitFlag asm("r8");
    zero = 0;
    exitFlag = zero;
    contextArg = context;
    register i32 scroll asm("r5") = func_08076BEC(contextArg) << 4;
    register u8 * taskCopy asm("sb") = task;

loop:
    contextArg = context;
    HardwareContext_CommitFrame(contextArg);
    contextArg = context;
    HardwareContext_UpdateKeys(contextArg);
    contextArg = context;
    storage[5] = HardwareContext_GetHeldKeys(contextArg);
    contextArg = context;
    register u32 pressed asm("r4") = HardwareContext_GetPressedKeys(contextArg);
    contextArg = context;
    register u32 repeated = HardwareContext_GetRepeatedKeys(contextArg);
    {
        register i32 state asm("r1") = storage[1];
        register i32 negated asm("r0") = -state;
        negated |= state;
        if (negated >= 0)
        {
            if (exitFlag != 0)
            {
                DisplayFadeTask_Destroy(taskCopy, 2);
                return;
            }
            if (pressed & 2)
            {
                exitFlag = 1;
                asm volatile("add %0, sp, #0x10" : "=r"(fade));
                duration = 0x889;
                DisplayFade_StartOut(fade, duration, 1, 1);
                contextArg = context;
                register void * tasks asm("r0") = HardwareContext_GetFrameTasks(contextArg);
                typedef void (*TaskMethod)(void *, void *);
                register u8 * taskObject asm("r1") = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
                register TaskMethod method asm("r2") = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
                register u8 * taskArg asm("r1") = taskCopy;
                method(tasks, taskArg);
            }
            else if (*reinterpret_cast<u8 *>(context + (0x8e << 1)) != 0 && (pressed & 4))
            {
                exitFlag = 1;
                asm volatile("add %0, sp, #0x10" : "=r"(fade));
                duration = 0x889;
                DisplayFade_StartOut(fade, duration, 1, 1);
                contextArg = context;
                register void * tasks asm("r0") = HardwareContext_GetFrameTasks(contextArg);
                typedef void (*TaskMethod)(void *, void *);
                register u8 * taskObject asm("r1") = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
                register TaskMethod method asm("r2") = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
                register u8 * taskArg asm("r1") = taskCopy;
                method(tasks, taskArg);
            }
        }
    }
    {
        register u8 * keysPtr asm("r3") = reinterpret_cast<u8 *>(storage + 5);
        register u32 heldKeys asm("r1") = keysPtr[0];
        u32 upPressed = heldKeys & 0x40;
        register u8 * keys2 asm("r2") = keysPtr;
        if (upPressed != 0)
        {
            if (scroll > 0)
            {
                register u32 high asm("r1") = keys2[1];
                if (high & 1)
                    scroll -= 0x80;
                else if (high & 2)
                    scroll -= 8;
                else
                    scroll -= 0x40;
            }
            if (scroll < 0)
                scroll = 0;
            func_08076BE0(context, scroll >> 4);
        }
        else if (heldKeys & 0x80)
        {
            register i32 limit asm("r2");
            asm volatile(
                "ldr r0, [r6, #8]\n\t"
                "ldr r0, [r0, #4]\n\t"
                "movs r1, #0xe\n\t"
                "ldrsh r0, [r0, r1]\n\t"
                "sub r0, #0xa0\n\t"
                "lsl r0, r0, #0x10\n\t"
                "asr r2, r0, #0x10"
                : "=r"(limit)
                :
                : "r0", "r1", "cc");
            if ((scroll >> 4) < limit)
            {
                register u8 * keys2 asm("r1") = keysPtr;
                register u32 high asm("r1") = keys2[1];
                if (high & 1)
                    scroll += 0x80;
                else if (high & 2)
                    scroll += 8;
                else
                    scroll += 0x40;
            }
            if ((scroll >> 4) > limit)
                scroll = limit << 4;
            func_08076BE0(context, scroll >> 4);
        }
        else
        {
            u32 bit4l = repeated << 0x1b;
            u32 bit5l = repeated << 0x1a;
            u32 bit4 = bit4l >> 0x1f;
            u32 bit5 = bit5l >> 0x1f;
            if (bit4 != bit5)
            {
                typedef void (*Method)(void *, u32);
                u8 * obj = *reinterpret_cast<u8 **>(context + 4);
                u32 nibble = (repeated << 0x18) >> 0x1c;
                u32 arg = 1;
                arg &= ~nibble;
                Method method = *reinterpret_cast<Method *>(obj + 0xc);
                method(context, arg);
                contextArg = context;
                scroll = func_08076BEC(contextArg) << 4;
            }
        }
    }
    contextArg = context;
    func_0807628C(contextArg);
    goto loop;
}
