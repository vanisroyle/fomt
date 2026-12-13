#include "prelude.h"

EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetState(void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC void Dma3_Fill(u32, void *, u32);
EC void UpdateMessageWindow(void *, void *, void *, void *, void *, void *, u32);

EC SECTION(".text.g3_080B87C4") void func_080B87C4(void * self)
{
    u16 displayValue;
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u16 * display asm("r0") = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    asm volatile("" : "+m"(displayValue));
    register u32 value asm("r3") = 0xfa;
    value <<= 5;
    register u16 converted0 asm("r2");
    asm volatile("add %0, %1, #0\n\tstrh %0, [r1]" : "=r"(converted0) : "r"(value) : "r1", "memory");
    register u32 zero = 0;
    display[0] = converted0;
    display = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    asm volatile("add r2, sp, #0xc" : : : "r2");
    value = 0x1f45;
    register u16 converted asm("r1");
    asm volatile("add %0, %1, #0\n\tstrh %0, [r2]" : "=r"(converted) : "r"(value) : "r2", "memory");
    display[5] = converted;
    display = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    asm volatile("add r2, sp, #0xc" : : : "r2");
    value = 0x1e43;
    asm volatile("add %0, %1, #0\n\tstrh %0, [r2]" : "=r"(converted) : "r"(value) : "r2", "memory");
    display[6] = converted;
    display = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(object));
    asm volatile("add r2, sp, #0xc" : : : "r2");
    value = 0x1d46;
    asm volatile("add %0, %1, #0\n\tstrh %0, [r2]" : "=r"(converted) : "r"(value) : "r2", "memory");
    display[7] = converted;
    Dma3_Fill(0, reinterpret_cast<void *>(0x0600bfe0), 0x20);
    register void * window asm("sl") = *reinterpret_cast<void **>(object + 0x718);
    register void * input asm("sb") = HardwareContext_GetState(object);
    register void * oam asm("r8") = HardwareContext_GetOamBuffer(object);
    register void * displayRegs asm("r6") = HardwareContext_GetDisplayRegisters(object);
    register void * frameTasks asm("r5") = HardwareContext_GetFrameTasks(object);
    register void * vblankTasks = HardwareContext_GetVBlankTasks(object);
    UpdateMessageWindow(window, input, oam, displayRegs, frameTasks, vblankTasks, zero);
    register u8 * firstFlag asm("r1") = object;
    firstFlag += 0xdd;
    register u32 enabled asm("r0") = 1;
    firstFlag[0] = enabled;
    object += 0x9d;
    object[0] = enabled;
}
