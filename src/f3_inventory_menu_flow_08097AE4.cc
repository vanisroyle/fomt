#include "prelude.h"

#define F97_STORED_TASK (*reinterpret_cast<u8 **>(stack + 1))

EC void HardwareContext_ForceBlank(void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC void ResourceHandle_Release(void *, u32);
EC u32 ResourceHandle_Allocate(void *);
EC void func_080989DC(void *, void *);
EC void * __builtin_new(u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void SetMessageWindowText(void *, void const *);
EC void func_0809A9C0(void *, void *);
EC void func_08099144(void *, u32, u32, u32);
EC void InventoryMenu_UpdateMessageWindow(void *);
EC void func_08097D38(void *);
EC u32 gDisplayFadeTaskVtable[];
EC u8 gUnk_08100AC0[];

EC SECTION(".text.f3_08097AE4")
i32 func_08097AE4(void * context, u32 direction)
{
    register u8 * menu asm("r6") = static_cast<u8 *>(context);
    register u32 mode asm("r8") = direction;
    u32 stack[2];
    register i32 result asm("sb") = 0;
    i32 phase = 0;
    u8 * resource;
    u8 * task;
    u8 * fade;

    HardwareContext_ForceBlank(menu);
    resource = menu + (0xc8 << 2);
    ResourceHandle_Release(resource, *reinterpret_cast<u32 *>(resource + 4));
    *reinterpret_cast<u32 *>(resource + 4) = ResourceHandle_Allocate(resource);
    if (mode == 0)
        func_080989DC(menu, menu + (0xd2 << 2));
    else
        func_080989DC(menu, menu + (0xcd << 2));

    {
        u8 * display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(menu));
        register u16 * zeroSlot asm("r1") = reinterpret_cast<u16 *>(stack);
        register u32 mask asm("r2") = 0x3f;
        *zeroSlot = mask;
        *reinterpret_cast<u16 *>(display + 0x50) = mask;
    }

    task = static_cast<u8 *>(__builtin_new(0x10));
    {
        u8 * display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(menu));
        *reinterpret_cast<u32 *>(task) = 0;
        *reinterpret_cast<u32 *>(task + 4) = 0;
        *reinterpret_cast<void **>(task + 8) = gDisplayFadeTaskVtable;
        fade = task + 0xc;
        DisplayFade_Initialize(fade, display);
    }
    *reinterpret_cast<u8 **>(stack + 1) = task;
    DisplayFade_StartIn(fade, 0x889, 1, 1);
    {
        void * tasks = HardwareContext_GetFrameTasks(menu);
        typedef void (*TaskMethod)(void *, void *);
        asm volatile(
            "ldr r2, [r0, #8]\n\t"
            "ldr r1, [sp, #4]\n\t"
            "ldr r2, [r2, #0x10]\n\t"
            "bl _call_via_r2"
            :
            :
            : "r1", "r2", "r3", "memory", "cc");
    }
    *reinterpret_cast<u8 *>(menu + 0x33d2) = 2;
    register u32 finished asm("r4") = 0;

    do
    {
        HardwareContext_CommitFrame(menu);
        HardwareContext_UpdateKeys(menu);
        register i32 phaseTest asm("r0") = phase;
        switch (phaseTest)
        {
        case 0:
        {
            register u8 * storedTask asm("r0");
            asm volatile("ldr %0, [sp, #4]" : "=r"(storedTask));
            register i32 state asm("r1") = *reinterpret_cast<i32 *>(storedTask);
            register i32 negated asm("r0") = -state;
            negated |= state;
            if (negated < 0)
                break;
            if (mode == 0)
                *reinterpret_cast<u16 *>(menu + 0x33d4) = 8;
            else
                *reinterpret_cast<u16 *>(menu + 0x33d4) = 9;
            *reinterpret_cast<u8 *>(menu + 0x33d2) = 0;
            phase = 1;
            break;
        }
        case 1:
        {
            i8 status = *reinterpret_cast<i8 *>(menu + 0x33d2);
            if (status == 2)
            {
                i8 action = *reinterpret_cast<i8 *>(menu + 0x33d3);
                switch (action)
                {
                case 0:
                    func_0809A9C0(static_cast<u8 *>(*reinterpret_cast<void **>(menu + 0x8c)) + 0x2214, menu + (0xd2 << 2));
                    result = -1;
                    phase = 2;
                    break;
                case 1:
                    result = -1;
                    phase = 2;
                    break;
                case 2:
                    result = 1;
                    phase = 2;
                    break;
                }
            }
            break;
        }
        case 2:
            SetMessageWindowText(menu + 0x80, gUnk_08100AC0);
            {
                register u8 * fadeTask asm("r0");
                asm volatile("ldr %0, [sp, #4]" : "=r"(fadeTask));
                DisplayFade_StartOut(fadeTask + 0xc, 0x889, 1, 1);
            }
            {
                void * tasks = HardwareContext_GetFrameTasks(menu);
                typedef void (*TaskMethod)(void *, void *);
                asm volatile(
                "ldr r2, [r0, #8]\n\t"
                "ldr r1, [sp, #4]\n\t"
                "ldr r2, [r2, #0x10]\n\t"
                "bl _call_via_r2"
                :
                :
                : "r1", "r2", "r3", "memory", "cc");
            }
            phase = 3;
            break;
        case 3:
        {
            register u8 * storedTask asm("r0");
            asm volatile("ldr %0, [sp, #4]" : "=r"(storedTask));
            register i32 state asm("r1") = *reinterpret_cast<i32 *>(storedTask);
            register i32 negated asm("r0") = -state;
            negated |= state;
            if (negated >= 0)
                finished = 1;
            break;
        }
        }

        if (mode == 0)
        {
            u32 item = (u32)(*reinterpret_cast<u16 *>(menu + 0x35a) << 20) >> 20;
            u32 second = *reinterpret_cast<u8 *>(menu + (0xd7 << 2));
            func_08099144(menu, item, second, 0);
        }
        else
        {
            u32 item = (u32)(*reinterpret_cast<u16 *>(menu + 0x346) << 20) >> 20;
            u32 second = *reinterpret_cast<u8 *>(menu + (0xd7 << 2));
            func_08099144(menu, item, second, 0);
        }
        InventoryMenu_UpdateMessageWindow(menu);
        func_08097D38(menu);
    } while (finished == 0);

    resource = menu + (0xc8 << 2);
    ResourceHandle_Release(resource, *reinterpret_cast<u32 *>(resource + 4));
    *reinterpret_cast<u32 *>(resource + 4) = 0;
    finished = result;
    asm volatile(
        "ldr r1, [sp, #4]\n\t"
        "cmp r1, #0\n\t"
        "beq 1f\n\t"
        "ldr r0, [r1, #8]\n\t"
        "ldr r2, [r0, #0xc]\n\t"
        "add r0, r1, #0\n\t"
        "movs r1, #3\n\t"
        "bl _call_via_r2\n"
        "1:"
        :
        :
        : "r0", "r1", "r2", "r3", "memory", "cc");
    return finished;
}
