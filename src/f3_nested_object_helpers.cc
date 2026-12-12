// F3 nested object construction and destruction helpers.
#include "prelude.h"
EC void * __builtin_new(u32);
EC void __builtin_delete(void *);
EC void InventoryMenu_DestroyHardwareContext(void *, u32);
EC void * func_0806D990(void *, void *);
EC const u32 vtable_unk_080E7AD0[];
EC const u32 vtable_unk_080E7C5C[];
EC const u32 vtable_unk_080E7CCC[];

EC SECTION(".text.f3_0806E9D8") void * func_0806E9D8(void * output, void * parameter)
{
    u8 * result = static_cast<u8 *>(output);
    *reinterpret_cast<void **>(result) = const_cast<u32 *>(vtable_unk_080E7AD0);
    *reinterpret_cast<void **>(result + 4) = func_0806D990(__builtin_new(0x454), parameter);
    return result;
}

EC SECTION(".text.f3_0807EED4") void func_0807EED4(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7C5C);
    __builtin_delete(*reinterpret_cast<void **>(object + 0x6ac));
    InventoryMenu_DestroyHardwareContext(self, flags);
}

EC SECTION(".text.f3_08081B00") void func_08081B00(void * self, u32 flags)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<void **>(object + 4) = const_cast<u32 *>(vtable_unk_080E7CCC);
    __builtin_delete(*reinterpret_cast<void **>(object + 0x6ac));
    InventoryMenu_DestroyHardwareContext(self, flags);
}
