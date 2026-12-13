// Small F3 menu object forwarding and destruction helpers.
#include "prelude.h"

EC void InventoryMenu_DestroyHardwareContext(void *, u32);
EC void func_080E3504(void *, u32);
EC u32 NextInventoryPage(u8 *);
EC u32 PreviousInventoryPage(u8 *);
EC const u32 vtable_unk_080E7C40[];
EC const u32 vtable_unk_080E7C78[];
EC const u32 vtable_unk_080E7C94[];
EC const u32 vtable_unk_080E7CB0[];
EC const u32 vtable_unk_080E7CE8[];
EC const u32 vtable_unk_080E7D14[];
EC const u32 vtable_unk_080E7D30[];
EC const u32 vtable_unk_080E7D4C[];
EC const u32 vtable_unk_080E7D68[];
EC const u32 vtable_unk_080E7D84[];
EC const u32 vtable_unk_080E7DA0[];
EC const u32 vtable_unk_080E7DD8[];
EC void func_0807D218(void *);
EC void func_0807DE3C(void *);
EC void func_0807E558(void *);
EC void func_08080540(void *);
EC void func_0808114C(void *);
EC void func_08084228(void *);
EC void func_0808A55C(void *);
EC void func_0808C0BC(void *);
EC void func_0808E6FC(void *);
EC void func_08090960(void *);
EC void func_08092D64(void *);
EC void func_080884F4(void *, u32);
EC void func_080884F4(void *, u32);
EC void func_0808C840(void *, u32);
EC void func_0808C840(void *, u32);
EC void func_0808EE9C(void *, u32);
EC void func_0808EE9C(void *, u32);

EC SECTION(".text.f3_0807E508") void func_0807E508(void * self, u32 flags) // 0x0807E508
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7C40);
    InventoryMenu_DestroyHardwareContext(self, flags);
}

EC SECTION(".text.f3_0807F670") void func_0807F670(void * self, u32 flags) // 0x0807F670
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7C78);
    InventoryMenu_DestroyHardwareContext(self, flags);
}

EC SECTION(".text.f3_0808052C") void func_0808052C(void * self, u32 flags) // 0x0808052C
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7C94);
    InventoryMenu_DestroyHardwareContext(self, flags);
}

EC SECTION(".text.f3_08080E54") void func_08080E54(void * self, u32 flags) // 0x08080E54
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7CB0);
    InventoryMenu_DestroyHardwareContext(self, flags);
}

EC SECTION(".text.f3_08082250") void func_08082250(void * self, u32 flags) // 0x08082250
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7CE8);
    InventoryMenu_DestroyHardwareContext(self, flags);
}

EC SECTION(".text.f3_08083C50") void func_08083C50(void * self, u32 flags) // 0x08083C50
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7D14);
    InventoryMenu_DestroyHardwareContext(self, flags);
}

EC SECTION(".text.f3_0808562C") void func_0808562C(void * self, u32 flags) // 0x0808562C
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7D30);
    InventoryMenu_DestroyHardwareContext(self, flags);
}

EC SECTION(".text.f3_08088304") void func_08088304(void * self, u32 flags) // 0x08088304
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7D4C);
    func_080E3504(self, flags);
}

EC SECTION(".text.f3_0808AC14") void func_0808AC14(void * self, u32 flags) // 0x0808AC14
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7D68);
    func_080E3504(self, flags);
}

EC SECTION(".text.f3_0808C650") void func_0808C650(void * self, u32 flags) // 0x0808C650
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7D84);
    func_080E3504(self, flags);
}

EC SECTION(".text.f3_0808EDB8") void func_0808EDB8(void * self, u32 flags) // 0x0808EDB8
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7DA0);
    func_080E3504(self, flags);
}

EC SECTION(".text.f3_08092690") void func_08092690(void * self, u32 flags) // 0x08092690
{
    *reinterpret_cast<void **>(static_cast<u8 *>(self) + 4) = const_cast<u32 *>(vtable_unk_080E7DD8);
    func_080E3504(self, flags);
}

EC SECTION(".text.f3_0807DDA8") void * func_0807DDA8(void * output, void * input) // 0x0807DDA8
{
    void * result = output;
    void * source = input;
    func_0807D218(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_0807E4B8") void * func_0807E4B8(void * output, void * input) // 0x0807E4B8
{
    void * result = output;
    void * source = input;
    func_0807DE3C(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_0807EE84") void * func_0807EE84(void * output, void * input) // 0x0807EE84
{
    void * result = output;
    void * source = input;
    func_0807E558(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_08080E04") void * func_08080E04(void * output, void * input) // 0x08080E04
{
    void * result = output;
    void * source = input;
    func_08080540(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_08081AB0") void * func_08081AB0(void * output, void * input) // 0x08081AB0
{
    void * result = output;
    void * source = input;
    func_0808114C(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_08085568") void * func_08085568(void * output, void * input) // 0x08085568
{
    void * result = output;
    void * source = input;
    func_08084228(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_0808ABA8") void * func_0808ABA8(void * output, void * input) // 0x0808ABA8
{
    void * result = output;
    void * source = input;
    func_0808A55C(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_0808C5DC") void * func_0808C5DC(void * output, void * input) // 0x0808C5DC
{
    void * result = output;
    void * source = input;
    func_0808C0BC(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_0808ED48") void * func_0808ED48(void * output, void * input) // 0x0808ED48
{
    void * result = output;
    void * source = input;
    func_0808E6FC(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_08090EC4") void * func_08090EC4(void * output, void * input) // 0x08090EC4
{
    void * result = output;
    void * source = input;
    func_08090960(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_08093220") void * func_08093220(void * output, void * input) // 0x08093220
{
    void * result = output;
    void * source = input;
    func_08092D64(*reinterpret_cast<void **>(static_cast<u8 *>(source) + 4));
    void * value = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 8);
    *reinterpret_cast<u32 *>(static_cast<u8 *>(source) + 8) = 0;
    *reinterpret_cast<void **>(result) = value;
    return result;
}

EC SECTION(".text.f3_08088574") void func_08088574(void * self) // 0x08088574
{
    func_080884F4(self, NextInventoryPage(*reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 0x94)));
}
asm(".section .text.f3_08088574\n\t.short 0");

EC SECTION(".text.f3_08088590") void func_08088590(void * self) // 0x08088590
{
    func_080884F4(self, PreviousInventoryPage(*reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 0x94)));
}
asm(".section .text.f3_08088590\n\t.short 0");

EC SECTION(".text.f3_0808C8BC") void func_0808C8BC(void * self) // 0x0808C8BC
{
    func_0808C840(self, NextInventoryPage(*reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 0x94)));
}
asm(".section .text.f3_0808C8BC\n\t.short 0");

EC SECTION(".text.f3_0808C8D8") void func_0808C8D8(void * self) // 0x0808C8D8
{
    func_0808C840(self, PreviousInventoryPage(*reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 0x94)));
}
asm(".section .text.f3_0808C8D8\n\t.short 0");

EC SECTION(".text.f3_0808EF30") void func_0808EF30(void * self) // 0x0808EF30
{
    func_0808EE9C(self, NextInventoryPage(*reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 0x94)));
}
asm(".section .text.f3_0808EF30\n\t.short 0");

EC SECTION(".text.f3_0808EF4C") void func_0808EF4C(void * self) // 0x0808EF4C
{
    func_0808EE9C(self, PreviousInventoryPage(*reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 0x94)));
}
asm(".section .text.f3_0808EF4C\n\t.short 0");
