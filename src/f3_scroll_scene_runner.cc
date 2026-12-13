#include "prelude.h"

template <typename T>
struct SceneResultPtr
{
    struct MoveReference
    {
        MoveReference(T *& source, T * value) : source(source), value(value) {}
        T * Take() const
        {
            T * ptr = value;
            source = nullptr;
            return ptr;
        }
        T *& source;
        T * value;
    };

    explicit SceneResultPtr(T * ptr = nullptr) : inner(ptr) {}
    SceneResultPtr(SceneResultPtr & other) : inner(static_cast<MoveReference>(other).Take()) {}
    SceneResultPtr(MoveReference const & reference) : inner(reference.Take()) {}
    operator MoveReference() { return MoveReference(inner, inner); }
    ~SceneResultPtr() { delete inner; }
    T * Move()
    {
        T * tmp = inner;
        inner = nullptr;
        return tmp;
    }
    T * inner;
};

struct ScrollRunResult
{
    virtual ~ScrollRunResult();
};

struct ScrollRunScene
{
    STRUCT_PAD(0x00, 0x0c);
    SceneResultPtr<ScrollRunResult> result;
    STRUCT_PAD(0x10, 0xd0);
    u8 * vectorBegin;
    u8 * vectorEnd;
};

struct ScrollRunOuter
{
    STRUCT_PAD(0x00, 0x04);
    ScrollRunScene * scene;
};

EC void * HardwareContext_GetDisplayRegisters(ScrollRunScene *);
EC void func_0806EC94(ScrollRunScene *);
EC void func_0806EA78(ScrollRunScene *);
EC u32 HardwareContext_GetHeldKeys(ScrollRunScene *);
EC void func_0806EFC0(ScrollRunScene *, i32, i32);
EC u32 func_0805E8F0(void *);
EC void func_08070140(ScrollRunScene *);
EC void HardwareContext_CommitFrame(ScrollRunScene *);
EC void HardwareContext_UpdateKeys(ScrollRunScene *);
EC u32 HardwareContext_GetPressedKeys(ScrollRunScene *);
EC void func_0806EAF4(ScrollRunScene *);

EC SECTION(".text.f3_08070A08")
void * func_08070A08(void * output, ScrollRunOuter * self)
{
    struct Frame
    {
        void * temp;
        u16 control;
        u16 controlPadding;
        u32 held;
        void * moveReferenceSource;
        void * moveReferenceValue;
        void * outputCopy;
    } frame;

    register void * outputRegister asm("sl") = output;
    frame.outputCopy = output;
    register ScrollRunScene * scene asm("r6") = self->scene;
    u16 * display = static_cast<u16 *>(HardwareContext_GetDisplayRegisters(scene));
    {
        register u16 * controlPtr asm("r2");
        asm volatile("add %0, sp, #4" : "=r"(controlPtr));
        register u32 constant asm("r3");
        register u32 value asm("r1");
        constant = 0x1e40;
        asm volatile("" : "+r"(constant));
        value = constant;
        controlPtr[0] = value;
        display[0] = value;
        constant = 0xdc40;
        asm volatile("" : "+r"(constant));
        value = constant;
        controlPtr[0] = value;
        display[7] = value;
        constant = 0xd840;
        asm volatile("" : "+r"(constant));
        value = constant;
        controlPtr[0] = value;
        display[6] = value;
        constant = 0xd440;
        asm volatile("" : "+r"(constant));
        value = constant;
        controlPtr[0] = value;
        display[5] = value;
    }
    func_0806EC94(scene);
    func_0806EA78(scene);
    register void * moveReference asm("r9") = &frame.moveReferenceSource;
    goto test;
loop:
    {
        register u32 heldValue asm("r3") = HardwareContext_GetHeldKeys(scene);
        frame.held = heldValue;
        register i32 dx asm("r2") = 0;
        i32 dy = 0;
        register u32 diagonal asm("r4") = 0;
        u32 downShift = heldValue << 24;
        u32 upShift = heldValue << 25;
        u32 downKey = downShift >> 31;
        u32 upKey = upShift >> 31;
        if (downKey != upKey)
        {
            register u32 leftShift asm("r1") = heldValue << 26;
            register u32 rightShift asm("r0") = heldValue << 27;
            diagonal = leftShift >> 31;
            rightShift >>= 31;
            diagonal ^= rightShift;
        }
        register i32 speed asm("r5") = 0x400;
        if (diagonal != 0)
            speed = 0x2d4;
        register u8 * keys asm("r1");
        asm volatile("add %0, sp, #8" : "=r"(keys));
        register u32 highKeys asm("r3") = keys[1];
        register u32 keyTest asm("r0") = 1;
        keyTest &= highKeys;
        register u8 * savedKeys asm("r8") = keys;
        if (keyTest != 0)
            speed <<= 1;
        keyTest = 2;
        keyTest &= highKeys;
        if (keyTest != 0)
        {
            register i32 rounded asm("r0") = (i32)((u32)speed >> 31);
            rounded = speed + rounded;
            speed = rounded >> 1;
        }
        register u32 lowKeys asm("r1") = keys[0];
        keyTest = 0x80;
        keyTest &= lowKeys;
        if (keyTest != 0)
            dy = speed;
        keyTest = 0x40;
        keyTest &= lowKeys;
        if (keyTest != 0)
            dy -= speed;
        keyTest = 0x20;
        keyTest &= lowKeys;
        if (keyTest != 0)
            dx = -speed;
        keyTest = 0x10;
        keyTest &= lowKeys;
        if (keyTest != 0)
            dx += speed;
        func_0806EFC0(scene, dx, dy);
        asm volatile("" : "+r"(dy));
        u8 ** vector = &scene->vectorBegin;
        register u8 * current asm("r4") = vector[0];
        register u8 * end asm("r5") = vector[1];
        while (current != end)
        {
            func_0805E8F0(current + 8);
            current += 0x1c;
        }
        register u8 * savedKeysLow asm("r3") = savedKeys;
        if ((savedKeysLow[0] & 1) == 0)
            func_08070140(scene);
        HardwareContext_CommitFrame(scene);
    }
test:
    HardwareContext_UpdateKeys(scene);
    u32 pressedKeys = HardwareContext_GetPressedKeys(scene);
    register u32 exitMask asm("r1");
    asm volatile("movs %0, #2" : "=r"(exitMask));
    if ((pressedKeys & exitMask) == 0)
        goto loop;
    func_0806EAF4(scene);

    register ScrollRunResult * value asm("r0") = scene->result.inner;
    register ScrollRunResult * zero asm("r2") = nullptr;
    scene->result.inner = zero;
    frame.temp = value;
    frame.moveReferenceSource = &frame.temp;
    struct MoveReferenceFrame { void * source; void * value; };
    register MoveReferenceFrame * moveReferenceFrame asm("r3") = reinterpret_cast<MoveReferenceFrame *>(moveReference);
    moveReferenceFrame->value = value;
    asm volatile ("" : : : "memory");
    void ** moveSource = *reinterpret_cast<void ***>(&frame.moveReferenceSource);
    *moveSource = zero;
    *static_cast<void **>(frame.outputCopy) = value;
    if (frame.temp != nullptr)
        delete static_cast<ScrollRunResult *>(frame.temp);
    return outputRegister;
}
