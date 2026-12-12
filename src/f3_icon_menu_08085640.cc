
#include "prelude.h"
#include "sprite_animation.hh"
#include "sprite_rendering.hh"
#include <string.h>

template <typename T> struct F3IconFrameSlice
{
    T const * data;
    u16 length;
};
struct F3IconFrame
{
    F3IconFrameSlice<SpriteFrameObject> objects;
    F3IconFrameSlice<u8> tiles;
    F3IconFrameSlice<u16> palettes;
    F3IconFrameSlice<SpriteFrameExtra> extras;
};
struct F3IconSpriteDataVTable
{
    u32 prefix[4];
    void (*read_frame)(F3IconFrame *, void const *, u32);
};
struct F3IconSpriteData
{
    F3IconSpriteDataVTable const * vtable;
    u32 state[11];
};
struct F3IconAnimator
{
    F3IconSpriteData const * source;
    struct Clip { SpriteKeyframe const * keyframes; u16 length; } clip;
    u16 keyframe;
    u16 remaining_q8;
    i16 speed_q8;
    bool refresh_frame;
};
struct F3IconSprite
{
    F3IconSpriteData data;
    u16 position[2];
    F3IconAnimator animator;
    SpriteFrameDrawOptions draw;
    u8 active;
    F3IconFrame frame;
};
struct F3IconEntry
{
    u16 kind;
    u32 value;
    u8 const * tiles;
    u16 const * palettes;
};
struct F3B856Menu
{
    u8 pad00[0x1c];
    void * display;
    u32 iconCount;
    u8 pad24[0x280];
    u32 itemCount;
    i32 itemKinds[1];
};
struct F3B856Stack
{
    u32 outgoing[2];
    u32 tableEntry[5];
    F3IconEntry entry;
    F3IconSprite sprite;
    F3IconFrame current;
    u8 tool;
    u8 article;
    u16 pad;
    u32 row;
    u32 index;
    u32 tileOffset;
    F3IconEntry * entryPtr;
    u32 cursorOffset;
};

EC void FillMessageTilemapRect(u16 *, u32, u32, u32, u32, u32);
EC void DrawTallMessageNumber(u32, u16 *, u32, u32, u32);
EC u8 const vtable_unk_080E5A28[];

EC SECTION(".text.f3_08085640")
u32 func_08085640(F3B856Menu * self)
{
    register F3B856Menu * object asm("r6") = self;
    F3B856Stack stack;
    register u32 itemCount asm("r0");
    register u32 zero asm("r1");
    register u32 * countBase asm("r8");
    u32 pressureA;
    u32 pressureB;

    asm volatile(
        "movs r0, #4\n\t"
        "str r0, [sp, #0xd8]\n\t"
        "add r3, r6, #0\n\t"
        "add r3, #0x20\n\t"
        "add r5, r6, #0\n\t"
        "add r5, #0x24\n\t"
        "ldr r0, [r6, #0x20]\n\t"
        "lsl r0, r0, #4\n\t"
        "add r0, #4\n\t"
        "add r0, r3, r0\n\t"
        "add r2, r0, #0\n\t"
        "add r1, r5, #0\n\t"
        "ldr r4, [r3]\n\t"
        "cmp r1, r2\n\t"
        "beq 1f\n"
        "0:\n\t"
        "add r1, #0x10\n\t"
        "cmp r1, r2\n\t"
        "bne 0b\n"
        "1:\n\t"
        "sub r0, r0, r5\n\t"
        "asr r0, r0, #4\n\t"
        "sub r0, r4, r0\n\t"
        "str r0, [r3]\n\t"
        "movs r1, #0\n\t"
        "str r1, [sp, #0xdc]\n\t"
        "movs r2, #0xa9\n\t"
        "lsl r2, r2, #2\n\t"
        "add r0, r6, r2\n\t"
        "ldr r0, [r0]"
        : "=r"(itemCount), "=r"(zero), "=r"(pressureA), "=r"(pressureB)
        : "r"(object)
        : "r2", "r3", "r4", "r8", "sb", "sl", "memory", "cc");

    if (zero < itemCount)
    {
        asm volatile(
            "mov r3, sp\n\t"
            "add r3, #0x1c\n\t"
            "str r3, [sp, #0xe4]\n\t"
            "movs r5, #0\n\t"
            "movs r4, #4\n\t"
            "str r4, [sp, #0xe8]"
            :
            :
            : "r3", "r4", "r5", "memory", "cc");

        for (;;)
        {
            asm volatile(
        "movs r7, #0xa9\n\t"
        "lsl r7, r7, #2\n\t"
        "add r0, r6, r7\n\t"
        "ldr r1, [sp, #0xe8]\n\t"
        "add r0, r0, r1\n\t"
        "ldr r3, [r0]\n\t"
        "lsl r1, r3, #2\n\t"
        "add r1, r1, r3\n\t"
        "lsl r1, r1, #2\n\t"
        "ldr r2, Lb856_table_literal @ =gUnk_080FFB90\n\t"
        "add r0, sp, #8\n\t"
        "add r1, r1, r2\n\t"
        "ldm r1!, {r2, r4, r7}\n\t"
        "stm r0!, {r2, r4, r7}\n\t"
        "ldm r1!, {r2, r4}\n\t"
        "stm r0!, {r2, r4}\n\t"
        "lsl r0, r3, #1\n\t"
        "add r0, r0, r3\n\t"
        "lsl r0, r0, #3\n\t"
        "add r0, #0xd0\n\t"
        "str r0, [sp, #0xe0]\n\t"
        "ldr r0, [sp, #0x18]\n\t"
        "cmp r0, #0\n\t"
        "beq Lb856_icon\n\t"
        "cmp r0, #2\n\t"
        "beq Lb856_icon\n\t"
        "b Lb856_draw\n\t"
        "Lb856_icon:\n\t"
        "movs r0, #0x10\n\t"
        "ldr r7, [sp, #0xe4]\n\t"
        "str r0, [r7, #4]\n\t"
        "add r4, sp, #0x2c\n\t"
        "add r0, r4, #0\n\t"
        "ldr r1, Lb856_anim_literal @ =gUnk_086678A0\n\t"
        "bl func_0805E6CC\n\t"
        "add r0, sp, #0x5c\n\t"
        "strh r5, [r0]\n\t"
        "strh r5, [r0, #2]\n\t"
        "add r0, sp, #0x60\n\t"
        "add r1, r4, #0\n\t"
        "movs r2, #0\n\t"
        "movs r3, #0x80\n\t"
        "lsl r3, r3, #1\n\t"
        "bl func_0805E824\n\t"
        "add r0, sp, #0x74\n\t"
        "strh r5, [r0]\n\t"
        "strh r5, [r0, #2]\n\t"
        "strh r5, [r0, #4]\n\t"
        "strh r5, [r0, #6]\n\t"
        "strh r5, [r0, #8]\n\t"
        "str r5, [r0, #0xc]\n\t"
        "movs r1, #0\n\t"
        "strb r1, [r0, #0x10]\n\t"
        "strb r1, [r0, #0x11]\n\t"
        "str r5, [r0, #0x14]\n\t"
        "strb r1, [r0, #0x18]\n\t"
        "add r0, sp, #0x90\n\t"
        "strb r1, [r0]\n\t"
        "add r3, sp, #0x94\n\t"
        "str r5, [r3]\n\t"
        "strh r5, [r3, #4]\n\t"
        "add r2, sp, #0x9c\n\t"
        "str r5, [r2]\n\t"
        "strh r5, [r2, #4]\n\t"
        "add r1, sp, #0xa4\n\t"
        "str r5, [r1]\n\t"
        "strh r5, [r1, #4]\n\t"
        "add r0, sp, #0xac\n\t"
        "str r5, [r0]\n\t"
        "strh r5, [r0, #4]\n\t"
        "ldr r4, [sp, #0xd8]\n\t"
        "lsl r0, r4, #3\n\t"
        "strh r0, [r7]\n\t"
        "ldr r0, [sp, #0x18]\n\t"
        "add r7, sp, #0x1c\n\t"
        "mov r8, r3\n\t"
        "mov sb, r2\n\t"
        "mov sl, r1\n\t"
        "cmp r0, #0\n\t"
        "bne Lb856_tool\n\t"
        "add r4, sp, #0xd4\n\t"
        "ldr r1, [sp, #8]\n\t"
        "add r0, r4, #0\n\t"
        "bl __7ArticleUi\n\t"
        "add r0, r4, #0\n\t"
        "bl GetIconId__C7Article\n\t"
        "b Lb856_iconid_done\n\t"
        ".align 2, 0\n\t"
        "Lb856_table_literal: .4byte gUnk_080FFB90\n\t"
        "Lb856_anim_literal: .4byte gUnk_086678A0\n\t"
        "Lb856_tool:\n\t"
        "mov r4, sp\n\t"
        "add r4, #0xd5\n\t"
        "ldr r1, [sp, #8]\n\t"
        "add r0, r4, #0\n\t"
        "bl __4ToolUi\n\t"
        "add r0, r4, #0\n\t"
        "bl GetIconId__C4Tool\n\t"
        "Lb856_iconid_done:\n\t"
        "lsl r0, r0, #0x10\n\t"
        "lsr r1, r0, #0x10\n\t"
        "add r4, sp, #0x60\n\t"
        "add r0, r4, #0\n\t"
        "bl func_0805E860\n\t"
        "ldr r1, [sp, #0x60]\n\t"
        "ldr r3, [r1]\n\t"
        "ldrh r2, [r4, #0xc]\n\t"
        "lsl r2, r2, #2\n\t"
        "ldr r0, [sp, #0x64]\n\t"
        "add r0, r0, r2\n\t"
        "ldrh r2, [r0]\n\t"
        "add r0, sp, #0xb4\n\t"
        "ldr r3, [r3, #0x10]\n\t"
        "bl _call_via_r3\n\t"
        "add r4, sp, #0xb4\n\t"
        "add r0, r4, #0\n\t"
        "add r1, r4, #0\n\t"
        "movs r2, #0x20\n\t"
        "bl memcpy\n\t"
        "mov r0, r8\n\t"
        "ldm r4!, {r1, r2, r3}\n\t"
        "stm r0!, {r1, r2, r3}\n\t"
        "ldm r4!, {r1, r2, r3}\n\t"
        "stm r0!, {r1, r2, r3}\n\t"
        "ldm r4!, {r1, r2}\n\t"
        "stm r0!, {r1, r2}\n\t"
        "mov r3, sb\n\t"
        "ldr r0, [r3]\n\t"
        "str r0, [r7, #8]\n\t"
        "mov r4, sl\n\t"
        "ldr r0, [r4]\n\t"
        "str r0, [r7, #0xc]\n\t"
        "add r1, r6, #0\n\t"
        "add r1, #0x20\n\t"
        "ldr r0, [r6, #0x20]\n\t"
        "cmp r0, #0x27\n\t"
        "bhi Lb856_insert_done\n\t"
        "lsl r0, r0, #4\n\t"
        "add r0, #4\n\t"
        "add r0, r1, r0\n\t"
        "cmp r0, #0\n\t"
        "beq Lb856_increment_count\n\t"
        "add r1, r7, #0\n\t"
        "ldm r1!, {r2, r3, r7}\n\t"
        "stm r0!, {r2, r3, r7}\n\t"
        "ldr r1, [sp, #0x28]\n\t"
        "str r1, [r0]\n\t"
        "Lb856_increment_count:\n\t"
        "ldr r0, [r6, #0x20]\n\t"
        "add r0, #1\n\t"
        "str r0, [r6, #0x20]\n\t"
        "Lb856_insert_done:\n\t"
        "ldr r0, =vtable_unk_080E5A28\n\t"
        "str r0, [sp, #0x2c]\n\t"
        "Lb856_draw:\n\t"
        "ldr r0, [r6, #0x1c]\n\t"
        "ldr r0, [r0, #0x18]\n\t"
        "ldr r7, [sp, #0xd8]\n\t"
        "lsl r4, r7, #6\n\t"
        "add r0, r0, r4\n\t"
        "add r0, #4\n\t"
        "ldr r2, [sp, #0xe0]\n\t"
        "lsl r1, r2, #0x10\n\t"
        "lsr r1, r1, #0x10\n\t"
        "movs r3, #0\n\t"
        "mov sb, r3\n\t"
        "str r3, [sp]\n\t"
        "movs r7, #0x20\n\t"
        "str r7, [sp, #4]\n\t"
        "movs r2, #0xc\n\t"
        "movs r3, #2\n\t"
        "bl FillMessageTilemapRect\n\t"
        "movs r0, #0xa9\n\t"
        "lsl r0, r0, #2\n\t"
        "add r0, r0, r6\n\t"
        "mov r8, r0\n\t"
        "ldr r0, [sp, #0xe8]\n\t"
        "add r0, r8\n\t"
        "ldr r0, [r0]\n\t"
        "cmp r0, #6\n\t"
        "bhi Lb856_amount_done\n\t"
        "ldr r0, [r6, #0x1c]\n\t"
        "ldr r1, [r0, #0x18]\n\t"
        "add r1, r1, r4\n\t"
        "add r1, #0x32\n\t"
        "ldr r0, [sp, #0x10]\n\t"
        "str r7, [sp]\n\t"
        "movs r2, #0xa0\n\t"
        "movs r3, #0\n\t"
        "bl DrawTallMessageNumber\n\t"
        "ldr r0, [r6, #0x1c]\n\t"
        "ldr r0, [r0, #0x18]\n\t"
        "add r0, r0, r4\n\t"
        "add r0, #0x34\n\t"
        "mov r1, sb\n\t"
        "str r1, [sp]\n\t"
        "str r7, [sp, #4]\n\t"
        "movs r1, #0x20\n\t"
        "movs r2, #2\n\t"
        "movs r3, #2\n\t"
        "bl FillMessageTilemapRect\n\t"
        "Lb856_amount_done:"
                : "=r"(countBase)
                : "r"(object)
                : "r0", "r1", "r2", "r3", "r4", "sb", "sl", "memory", "cc");
            asm volatile("" : : "r"(pressureA), "r"(pressureB));

            register u32 countNow asm("r0");
            register u32 indexNow asm("r4");
            asm volatile(
                "ldr r2, [sp, #0xd8]\n\t"
                "add r2, #2\n\t"
                "str r2, [sp, #0xd8]\n\t"
                "ldr r3, [sp, #0xe8]\n\t"
                "add r3, #4\n\t"
                "str r3, [sp, #0xe8]\n\t"
                "ldr r4, [sp, #0xdc]\n\t"
                "add r4, #1\n\t"
                "str r4, [sp, #0xdc]\n\t"
                "mov r7, r8\n\t"
                "ldr r0, [r7]"
                : "=r"(countNow), "=r"(indexNow)
                :
                : "r2", "r3", "memory", "cc");
            if (indexNow >= countNow)
                goto loopEnd;
            asm volatile("" : : : "memory");
        }
    loopEnd: ;
    }
    register u32 result asm("r0");
    asm volatile("ldr r0, [sp, #0xd8]" : "=r"(result) : : "memory");
    return result;
}
