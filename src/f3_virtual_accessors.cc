// Misc Harvest Moon F3 virtual-object accessors.
#include "prelude.h"

EC SECTION(".text.f3_08093F20") u32 func_08093F20(u8 * self) // 0x08093F20
{
    return self[0xd];
}

EC SECTION(".text.f3_08093F24") u32 func_08093F24(u8 * self) // 0x08093F24
{
    return *reinterpret_cast<u32 *>(self + 0x10);
}

struct F3VirtualObjectVtable
{
    u32 unknown_00[10];
    void (*run10)(void *);
    void (*run11)(void *);
    void (*run12)(void *);
};

struct F3VirtualObject
{
    F3VirtualObjectVtable * vtable;
};

EC SECTION(".text.f3_08093F28") void func_08093F28(F3VirtualObject * self) // 0x08093F28
{
    self->vtable->run10(self);
    self->vtable->run12(self);
}

asm(".section .text.f3_08093F28\n\t.short 0");


EC SECTION(".text.f3_080943BC") u32 func_080943BC(u8 * self) // 0x080943BC
{
    return self[0xd];
}

EC SECTION(".text.f3_080943C0") u32 func_080943C0(u8 * self) // 0x080943C0
{
    return *reinterpret_cast<u32 *>(self + 0x10);
}

EC SECTION(".text.f3_080943C4") void func_080943C4(F3VirtualObject * self) // 0x080943C4
{
    self->vtable->run10(self);
    self->vtable->run12(self);
}

asm(".section .text.f3_080943C4\n\t.short 0");

EC SECTION(".text.f3_080946A8") void func_080946A8(F3VirtualObject * self) // 0x080946A8
{
    reinterpret_cast<u8 *>(self)[0xd] = 1;
    self->vtable->run11(self);
}

EC SECTION(".text.f3_080946BC") void func_080946BC(void) // 0x080946BC
{
}

asm(".section .text.f3_080946BC\n\t.short 0");

EC SECTION(".text.f3_080946C0") void func_080946C0(void) // 0x080946C0
{
}

asm(".section .text.f3_080946C0\n\t.short 0");

EC SECTION(".text.f3_080948FC") void * func_080948FC(void * self) // 0x080948FC
{
    return static_cast<u8 *>(self) + 0xc;
}

EC SECTION(".text.f3_08094900") u32 func_08094900(u8 * self) // 0x08094900
{
    return *reinterpret_cast<u32 *>(self + 4);
}

EC SECTION(".text.f3_08094904") u32 func_08094904(void) // 0x08094904
{
    return 0x2b;
}

EC SECTION(".text.f3_08094908") u32 func_08094908(u8 * self) // 0x08094908
{
    return *reinterpret_cast<u32 *>(self + 8);
}

EC SECTION(".text.f3_0809490C") u32 func_0809490C(void) // 0x0809490C
{
    return 0x2f;
}

EC SECTION(".text.f3_08094910") u32 func_08094910(u8 * self) // 0x08094910
{
    return *reinterpret_cast<u32 *>(self + 0x14);
}

EC void func_08094A00(void *, void *, void *);

EC SECTION(".text.f3_08094914") void func_08094914(void * self, void * output)
{
    func_08094A00(self, output, *reinterpret_cast<void **>(static_cast<u8 *>(self) + 8));
}

EC SECTION(".text.f3_08094920") void func_08094920(void * self, void * output)
{
    func_08094A00(self, output, static_cast<void *>(static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 8)) + 0xd));
}
asm(".section .text.f3_08094920\n\t.short 0");

EC SECTION(".text.f3_08094930") void func_08094930(void * self, void * output)
{
    func_08094A00(self, output, static_cast<void *>(static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 8)) + 0x1a));
}
asm(".section .text.f3_08094930\n\t.short 0");

EC SECTION(".text.f3_08094940") void func_08094940(void * self, void * output) // 0x08094940
{
    func_08094A00(self, output, *reinterpret_cast<void **>(static_cast<u8 *>(self) + 8));
}

EC SECTION(".text.f3_0809494C") void func_0809494C(void * self, void * output) // 0x0809494C
{
    func_08094A00(self, output, static_cast<void *>(static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 8)) + 0xd));
}

EC SECTION(".text.f3_0809495C") void func_0809495C(void * self, void * output) // 0x0809495C
{
    func_08094A00(self, output, static_cast<void *>(static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 8)) + 0x1a));
}

EC SECTION(".text.f3_0809496C") void * func_0809496C(void * self) // 0x0809496C
{
    return static_cast<u8 *>(*reinterpret_cast<void **>(static_cast<u8 *>(self) + 8)) + 0x27;
}

asm(".section .text.f3_0809496C\n\t.short 0");

EC SECTION(".text.f3_08094974") void func_08094974(void * self, u8 * output, u8 const * input, u32 count) // 0x08094974
{
    for (u32 index = 0; index < count; index++)
        output[index] = input[index];
}

#define F3_EMPTY_STUB(section_name, symbol) \
    EC SECTION(section_name) void symbol(void) \
    { \
    } \
    asm(".section " section_name "\n\t.short 0");

#define F3_ZERO_STUB(section_name, symbol) \
    EC SECTION(section_name) u32 symbol(void) \
    { \
        return 0; \
    }

#define F3_NESTED_STUB(section_name, symbol) \
    EC SECTION(section_name) void * symbol(void * self) \
    { \
        return *reinterpret_cast<void **>(*reinterpret_cast<u8 **>(static_cast<u8 *>(self) + 0x14) + 8); \
    } \
    asm(".section " section_name "\n\t.short 0");


F3_EMPTY_STUB(".text.f3_080946EC", func_080946EC)

F3_ZERO_STUB(".text.f3_080946F0", func_080946F0)

F3_EMPTY_STUB(".text.f3_080946F4", func_080946F4)

F3_EMPTY_STUB(".text.f3_080946F8", func_080946F8)

F3_ZERO_STUB(".text.f3_080946FC", func_080946FC)

F3_EMPTY_STUB(".text.f3_08094700", func_08094700)

F3_EMPTY_STUB(".text.f3_08094704", func_08094704)

F3_ZERO_STUB(".text.f3_08094708", func_08094708)

F3_EMPTY_STUB(".text.f3_0809470C", func_0809470C)

F3_EMPTY_STUB(".text.f3_08094710", func_08094710)

F3_ZERO_STUB(".text.f3_08094714", func_08094714)

F3_EMPTY_STUB(".text.f3_08094718", func_08094718)

F3_EMPTY_STUB(".text.f3_0809471C", func_0809471C)

F3_ZERO_STUB(".text.f3_08094720", func_08094720)

F3_EMPTY_STUB(".text.f3_08094724", func_08094724)

F3_EMPTY_STUB(".text.f3_08094728", func_08094728)

F3_ZERO_STUB(".text.f3_0809472C", func_0809472C)

F3_EMPTY_STUB(".text.f3_08094730", func_08094730)

F3_EMPTY_STUB(".text.f3_08094734", func_08094734)

F3_ZERO_STUB(".text.f3_08094738", func_08094738)

F3_EMPTY_STUB(".text.f3_0809473C", func_0809473C)

F3_EMPTY_STUB(".text.f3_08094740", func_08094740)

F3_ZERO_STUB(".text.f3_08094744", func_08094744)

F3_EMPTY_STUB(".text.f3_08094748", func_08094748)

F3_NESTED_STUB(".text.f3_0809474C", func_0809474C)

F3_EMPTY_STUB(".text.f3_08094754", func_08094754)

F3_ZERO_STUB(".text.f3_08094758", func_08094758)

F3_EMPTY_STUB(".text.f3_0809475C", func_0809475C)

F3_EMPTY_STUB(".text.f3_08094760", func_08094760)

F3_ZERO_STUB(".text.f3_08094764", func_08094764)

F3_EMPTY_STUB(".text.f3_08094768", func_08094768)

F3_EMPTY_STUB(".text.f3_0809476C", func_0809476C)

F3_ZERO_STUB(".text.f3_08094770", func_08094770)

F3_EMPTY_STUB(".text.f3_08094774", func_08094774)

F3_EMPTY_STUB(".text.f3_08094778", func_08094778)

F3_ZERO_STUB(".text.f3_0809477C", func_0809477C)

F3_EMPTY_STUB(".text.f3_08094780", func_08094780)

F3_EMPTY_STUB(".text.f3_08094784", func_08094784)

F3_ZERO_STUB(".text.f3_08094788", func_08094788)

F3_EMPTY_STUB(".text.f3_0809478C", func_0809478C)

F3_EMPTY_STUB(".text.f3_08094790", func_08094790)

F3_ZERO_STUB(".text.f3_08094794", func_08094794)

F3_EMPTY_STUB(".text.f3_08094798", func_08094798)

F3_EMPTY_STUB(".text.f3_0809479C", func_0809479C)

F3_ZERO_STUB(".text.f3_080947A0", func_080947A0)

F3_EMPTY_STUB(".text.f3_080947A4", func_080947A4)

F3_EMPTY_STUB(".text.f3_080947A8", func_080947A8)

F3_ZERO_STUB(".text.f3_080947AC", func_080947AC)

F3_EMPTY_STUB(".text.f3_080947B0", func_080947B0)

F3_NESTED_STUB(".text.f3_080947B4", func_080947B4)

#undef F3_EMPTY_STUB
#undef F3_ZERO_STUB
#undef F3_NESTED_STUB
