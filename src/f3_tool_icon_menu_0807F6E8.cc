#include "prelude.h"
#include "sprite_animation.hh"
#include "sprite_rendering.hh"
#include <string.h>

struct F3IconSpriteData;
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
    void (*read_frame)(F3IconFrame *, F3IconSpriteData const *, u32);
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
struct F3IconList
{
    enum { CAPACITY = 40 };
    u32 count;
    F3IconEntry entries[CAPACITY];
};
struct F3ToolIconMenu
{
    u8 pad00[0x1c];
    void * display;
    F3IconList icons;
    u32 itemCount;
    i32 itemKinds[1];
};


struct F3IconWork
{
    F3IconEntry entry;
    F3IconSprite sprite;
    F3IconFrame current;
};

#define F3_ICON_WORK_ADDRESS(pointer, member)     asm ("add %0, sp, %1" : "=l" (pointer) : "I" (offsetof(F3IconWork, member) + 8))

EC SpriteAnimationData *InitSpriteAnimationData(SpriteAnimationData *, void const *) asm("func_0805E6CC");
EC SpriteAnimator *InitSpriteAnimator(SpriteAnimator *, SpriteAnimationSource const *, u32, int) asm("func_0805E824");
EC void SetSpriteAnimatorClip(SpriteAnimator *, u32) asm("func_0805E860");
EC void func_08075DD4(void *);
EC void FillMessageTilemapRect(u16 *, u32, u32, u32, u32, u32);
EC void DrawTallMessageNumber(u32, u16 *, u32, u32, u32);
EC void __4ToolUi(void *, u32);
EC u32 GetIconId__C4Tool(void *);
EC void __7ArticleUi(void *, u32);
EC u32 GetIconId__C7Article(void *);
EC u8 const gUnk_086678A0[];
EC u32 const gUnk_080FE484[];
EC u8 const vtable_unk_080E5A28[];

struct F3LoopStorage
{
    u8 tool;
    u8 article;
    u16 pad;
    u32 itemId;
    u32 amount;
    u32 const * countPtr;
};

struct F3IconStack
{
    u32 outgoing[2];
    F3IconWork work;
    F3LoopStorage storage;
};

EC SECTION(".text.f3_0807F6E8")
u32 func_0807F6E8(F3ToolIconMenu * self)
{
    F3ToolIconMenu * object = self;
    register u32 row asm("sl");
    F3IconStack stack;

    stack.work.entry.value = 0x10;
    asm volatile("movs r0, #4\n\tmov sl, r0" : "=r"(row) : : "r0", "cc");

    register F3IconSpriteData * data asm("r6");
    F3_ICON_WORK_ADDRESS(data, sprite.data);
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(data), gUnk_086678A0);
    asm volatile(
        "add r0, sp, #0x48\n\t"
        "movs r5, #0\n\t"
        "movs r4, #0\n\t"
        "strh r4, [r0]\n\t"
        "strh r4, [r0, #2]\n\t"
        "add r0, sp, #0x4c\n\t"
        "add r1, r6, #0\n\t"
        "movs r2, #0\n\t"
        "movs r3, #0x80\n\t"
        "lsl r3, r3, #1\n\t"
        "bl func_0805E824\n\t"
        "add r0, sp, #0x60\n\t"
        "strh r4, [r0]\n\t"
        "strh r4, [r0, #2]\n\t"
        "strh r4, [r0, #4]\n\t"
        "strh r4, [r0, #6]\n\t"
        "strh r4, [r0, #8]\n\t"
        "str r4, [r0, #0xc]\n\t"
        "strb r5, [r0, #0x10]\n\t"
        "strb r5, [r0, #0x11]\n\t"
        "str r4, [r0, #0x14]\n\t"
        "strb r5, [r0, #0x18]\n\t"
        "add r0, sp, #0x7c\n\t"
        "strb r5, [r0]\n\t"
        "add r3, sp, #0x80\n\t"
        "str r4, [sp, #0x80]\n\t"
        "strh r4, [r3, #4]\n\t"
        "add r2, sp, #0x88\n\t"
        "str r4, [r2]\n\t"
        "strh r4, [r2, #4]\n\t"
        "add r1, sp, #0x90\n\t"
        "str r4, [r1]\n\t"
        "strh r4, [r1, #4]\n\t"
        "add r0, sp, #0x98\n\t"
        "str r4, [r0]\n\t"
        "strh r4, [r0, #4]\n\t"
        "add r6, r7, #0\n\t"
        "add r6, #0x20\n\t"
        "movs r4, #0x24\n\t"
        "add r4, r4, r7\n\t"
        "mov ip, r4\n\t"
        "ldr r0, [r7, #0x20]\n\t"
        "lsl r0, r0, #4\n\t"
        "add r0, #4\n\t"
        "add r0, r6, r0\n\t"
        "add r4, r0, #0\n\t"
        "mov r5, ip\n\t"
        "add r1, r5, #0\n\t"
        "ldr r2, [r6]\n\t"
        "ldr r3, [r7, #0x1c]\n\t"
        "cmp r1, r4\n\t"
        "beq 1f\n"
        "0:\n\t"
        "add r1, #0x10\n\t"
        "cmp r1, r4\n\t"
        "bne 0b\n"
        "1:\n\t"
        "mov r1, ip\n\t"
        "sub r0, r0, r1\n\t"
        "asr r0, r0, #4\n\t"
        "sub r0, r2, r0\n\t"
        "str r0, [r6]\n\t"
        "add r0, r3, #0\n\t"
        "bl func_08075DD4"
        : "=r"(row)
        :
        : "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r12", "memory", "cc");

    {
        register u32 index asm("r8");
        asm volatile("movs r2, #0\n\tmov r8, r2" : "=r"(index) : : "r2", "cc");
        register u32 countOffset asm("r3") = 0x2a4;
        register u32 itemCount asm("r0") = *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(object) + countOffset);
        if (index < itemCount)
        {
            register u32 *countPtr asm("r4");
            asm volatile(
                "add r4, r3, #0\n\t"
                "add r4, r7, r4\n\t"
                "str r4, [sp, #0xcc]"
                : "=r"(countPtr)
                : "r"(countOffset)
                : "memory", "cc");
            register u32 *tableStorage asm("r5") = &stack.storage.itemId;
            register i32 *kindCursor asm("r6");
            register F3IconAnimator *animator asm("sb");
            asm volatile(
                "movs r0, #0xaa\n\t"
                "lsl r0, r0, #2\n\t"
                "add r6, r7, r0\n\t"
                "add r1, sp, #0x4c\n\t"
                "mov sb, r1"
                : "=r"(kindCursor), "=r"(animator)
                :
                : "r0", "r1", "cc");
            asm volatile("" : "+r"(tableStorage), "+r"(kindCursor), "+r"(animator));
            u32 currentCount;
            for (;;)
            {
                asm volatile(
                    "add r1, sp, #8\n\t"
                    "mov r2, sl\n\t"
                    "lsl r0, r2, #3\n\t"
                    "strh r0, [r1]"
                    :
                    :
                    : "r0", "r1", "r2", "memory", "cc");
                register i32 kind asm("r2") = *kindCursor;
                register u32 scaledKind asm("r0") = kind * 8;
                register u32 const *table asm("r1") = gUnk_080FE484;
                asm volatile("add %0, %0, %1" : "+r"(scaledKind) : "r"(table) : "cc");
                register u32 const * entryTable asm("r0") = reinterpret_cast<u32 const *>(scaledKind);
                register u32 amountValue asm("r1") = entryTable[1];
                register u32 itemValue asm("r0") = entryTable[0];
                tableStorage[0] = itemValue;
                tableStorage[1] = amountValue;
                register u32 useArticle asm("r0") = 0;
                if (kind <= 2)
                    useArticle = 1;
                u32 icon;
                if (useArticle == 0)
                {
                    register u8 *tool asm("r4");
                    asm volatile("add %0, sp, #0xc0" : "=r"(tool));
                    register u32 toolItem asm("r1") = tableStorage[0];
                    register u8 *toolOut asm("r0") = tool;
                    __4ToolUi(toolOut, toolItem);
                    icon = GetIconId__C4Tool(tool);
                }
                else
                {
                    register u8 *article asm("r4");
                    asm volatile("mov %0, sp\n\tadd %0, #0xc1" : "=r"(article));
                    register u32 articleItem asm("r1") = tableStorage[0];
                    register u8 *articleOut asm("r0") = article;
                    __7ArticleUi(articleOut, articleItem);
                    icon = GetIconId__C7Article(article);
                }
                register u32 clip asm("r1");
                asm volatile(
                    "lsl r0, r0, #0x10\n\t"
                    "lsr %0, r0, #0x10\n\t"
                    "mov r0, sb\n\t"
                    "bl func_0805E860"
                    : "=r"(clip)
                    :
                    : "r0", "r2", "r3", "memory", "cc");
                asm volatile(
                    "ldr r1, [sp, #0x4c]\n\t"
                    "ldr r3, [r1]\n\t"
                    "mov r4, sb\n\t"
                    "ldrh r2, [r4, #0xc]\n\t"
                    "lsl r2, r2, #2\n\t"
                    "ldr r0, [sp, #0x50]\n\t"
                    "add r0, r0, r2\n\t"
                    "ldrh r2, [r0]\n\t"
                    "add r0, sp, #0xa0\n\t"
                    "ldr r3, [r3, #0x10]\n\t"
                    "bl _call_via_r3\n\t"
                    "add r4, sp, #0xa0\n\t"
                    "add r0, r4, #0\n\t"
                    "add r1, r4, #0\n\t"
                    "movs r2, #0x20\n\t"
                    "bl memcpy\n\t"
                    "add r0, sp, #0x80\n\t"
                    "ldm r4!, {r1, r2, r3}\n\t"
                    "stm r0!, {r1, r2, r3}\n\t"
                    "ldm r4!, {r1, r2, r3}\n\t"
                    "stm r0!, {r1, r2, r3}\n\t"
                    "ldm r4!, {r1, r2}\n\t"
                    "stm r0!, {r1, r2}"
                    :
                    :
                    : "r0", "r1", "r2", "r3", "r4", "memory", "cc");
                asm volatile(
                    "ldr r0, [sp, #0x88]\n\t"
                    "str r0, [sp, #0x10]\n\t"
                    "ldr r0, [sp, #0x90]\n\t"
                    "str r0, [sp, #0x14]"
                    :
                    :
                    : "r0", "memory");
                u8 * iconsBase;
                u32 iconCount;
                asm volatile(
                    "add %0, r7, #0\n\t"
                    "add %0, #0x20\n\t"
                    "ldr %1, [r7, #0x20]"
                    : "=r"(iconsBase), "=r"(iconCount)
                    :
                    : "memory");
                if (iconCount < F3IconList::CAPACITY)
                {
                    F3IconEntry *slot = reinterpret_cast<F3IconEntry *>(iconsBase + ((iconCount << 4) + 4));
                    if (slot != nullptr)
                        *slot = stack.work.entry;
                    ++*reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(object) + 0x20);
                }
                asm volatile(
                    "ldr r0, [r7, #0x1c]\n\t"
                    "ldr r1, [r0, #0x18]\n\t"
                    "mov r3, sl\n\t"
                    "lsl r4, r3, #6\n\t"
                    "add r1, r1, r4\n\t"
                    "add r1, #0x32\n\t"
                    "ldr r0, [r5, #4]\n\t"
                    "movs r2, #0x20\n\t"
                    "str r2, [sp]\n\t"
                    "movs r2, #0xa0\n\t"
                    "movs r3, #0\n\t"
                    "bl DrawTallMessageNumber\n\t"
                    "ldr r0, [r7, #0x1c]\n\t"
                    "ldr r0, [r0, #0x18]\n\t"
                    "add r0, r0, r4\n\t"
                    "add r0, #0x34\n\t"
                    "movs r1, #0\n\t"
                    "str r1, [sp]\n\t"
                    "movs r3, #0x20\n\t"
                    "str r3, [sp, #4]\n\t"
                    "movs r1, #0x20\n\t"
                    "movs r2, #2\n\t"
                    "movs r3, #2\n\t"
                    "bl FillMessageTilemapRect"
                    :
                    :
                    : "r0", "r1", "r2", "r3", "r4", "memory", "cc");
                asm volatile(
                    "movs r4, #2\n\t"
                    "add sl, r4\n\t"
                    "add r6, #4\n\t"
                    "movs r0, #1\n\t"
                    "add r8, r0"
                    : "+r"(row), "+r"(kindCursor), "+r"(index)
                    :
                    : "r0", "r4", "cc");
                asm volatile(
                    "ldr r1, [sp, #0xcc]\n\t"
                    "ldr %0, [r1]"
                    : "=r"(currentCount)
                    :
                    : "r1", "memory");
                if (index >= currentCount)
                    goto loopEnd;
                asm volatile("" : : : "memory");
            }
        loopEnd: ;
        }
    }
    stack.work.sprite.data.vtable = reinterpret_cast<F3IconSpriteDataVTable const *>(vtable_unk_080E5A28);
    return row;
}
