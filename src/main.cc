#include "prelude.h"

struct VBlankDispatcher
{
    void * state;
};

typedef void (*IrqHandler)(void);

EC void Irq_Initialize();
EC void Irq_SetHandler(u32, IrqHandler);
EC u16 Irq_AcknowledgeAndEnable(u16);
EC void SramProxy_Initialize(void *);
EC bool SaveHeader_IsValid(void *);
EC void SaveHeader_Initialize(void *);
EC void Boot_SoftResetFromKeys();
EC void Audio_Initialize();
EC VBlankDispatcher * VBlankDispatcher_Initialize(VBlankDispatcher *);
EC void VBlankDispatcher_Destroy(VBlankDispatcher *, u32);
EC void * __builtin_new(u32);
EC void * IntroScene_Initialize(void *) asm("func_080036F8");
EC void func_03000490();
EC void SceneMain(void *);

EC SECTION(".text.AgbMain") void AgbMain()
{
    u32 frame[7];
    *reinterpret_cast<u16 *>(0x04000204) = 0x4014;
    Irq_Initialize();
    Irq_SetHandler(0xd, func_03000490);
    Irq_AcknowledgeAndEnable(0x2000);
    void * proxy = frame + 3;
    SramProxy_Initialize(proxy);
    if (!SaveHeader_IsValid(proxy))
        SaveHeader_Initialize(proxy);
    Irq_SetHandler(0xc, Boot_SoftResetFromKeys);
    *reinterpret_cast<u16 *>(0x04000132) = 0xc00f;
    Irq_AcknowledgeAndEnable(0x1000);
    Audio_Initialize();
    VBlankDispatcher * dispatcher = reinterpret_cast<VBlankDispatcher *>(frame);
    VBlankDispatcher_Initialize(dispatcher);
    IntroScene_Initialize(__builtin_new(8));
    // Match the SmartPtr move construction and by-reference SceneMain argument.
    asm volatile("add r1, sp, #8\n\tstr r1, [sp, #0x14]\n\tstr r0, [sp, #0x18]\n\tmov r1, #0\n\tstr r1, [sp, #8]\n\tstr r0, [sp, #4]\n\tadd r0, sp, #4\n\tbl SceneMain"
        :
        :
        : "r0", "r1", "lr", "memory");
    u32 sceneObject = frame[2];
    if (sceneObject != 0)
    {
        u32 vtable = *reinterpret_cast<u32 *>(sceneObject);
        typedef void (*DestroyMethod)(void *, u32);
        DestroyMethod destroy = reinterpret_cast<DestroyMethod>(*reinterpret_cast<u32 *>(vtable + 8));
        destroy(reinterpret_cast<void *>(sceneObject), 3);
    }
    VBlankDispatcher_Destroy(dispatcher, 2);
}
