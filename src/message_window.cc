#include "prelude.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include "gbasvc.h"
#include "sprite_animation.hh"
#include "g5_font.hh"
#if defined(NONMATCHING) && NONMATCHING != 0
#include "smart_ptr.hh"
#include "dma_queue.hh"
#include "sprite_rendering.hh"
#endif

struct PACKED MessageWindowFlags
{
    u8 visible : 1;
    u8 dirty : 1;
    u8 unused : 6;
};

struct PACKED MessageWindowInputFlags
{
    u32 buttons : 6;
    u32 unused : 2;
};

struct MessageTileSize
{
    u16 width, height;
    MessageTileSize(u16 w, u16 h) : width(w), height(h) {}
};

struct MessageGlyphTile
{
    void * tileBuffer; // Four-byte header followed by 4bpp glyph pixels.
    u32 allocation[2];
    u8 dirty;
    u8 padding[3];
};

// Three rotating rows of seven 32x16-pixel tiles hold 28 half-width columns.
struct MessageTextCursor
{
    void * vtable;
    void * fontPalette; // Shared resource handle for the glyph tiles.
    MessageGlyphTile * rows[3];
    u16 column; // Half-width character cells, modulo 28.
    u16 row;    // Visible line, modulo 3.
    u8 firstRow;
    u8 needsClear;
    u8 changed;
    u8 printedNonSpace;
};

struct MessageNumberCommand
{
    u32 state;
    u32 unknown_04;
    void * vtable;
    u32 value;
    u16 * tilemap;
    u16 firstTile;
    u16 palette;
    u32 stride;
};

struct MessageTileCopyCommand
{
    u32 state;
    u32 unknown_04;
    void * vtable;
    u32 * source;
    u32 * destination;
    u16 tileCount : 14;
    u16 alternate : 1;
    u16 masked : 1;
};

struct MessageTilemapRectCommand
{
    u32 state;
    u32 unknown_04;
    void * vtable;
    u16 * tilemap;
    u16 palette;
    u16 firstTile;
    u32 width, height, stride;
};

// The public dialogue handle owns a separately allocated text-window state.
struct MessageWindowState
{
    u32 background;
    u32 style;
    i32 phase;
    u8 animationFrame;
    u8 instantText;
    u8 unknown_0e[0xd0 - 0xe];
    MessageTextCursor textCursor;
    u8 textParser[0x158 - 0xec];
    u32 selection;
    u32 choiceLayout;
    u8 unknown_160[0x1dc - 0x160];
    MessageWindowFlags portraitFlags;
    u8 unknown_1dd[3];
    u32 portraitId;
    u8 portraitResource[0xc];
    MessageWindowFlags speakerNameFlags;
    u8 unknown_1f1[3];
    struct { u32 fontPalette; u8 pixels[0x100]; } speakerNameTiles[3];
    u8 indicatorVisible;
    u8 unknown_501[0x550 - 0x501];
    MessageWindowInputFlags inputFlags;
};
struct MessageWindow { MessageWindowState * state; };
struct MessageTextAdvanceGate
{
    void * vtable;
    u8 enabled;
    u8 unknown_05[3];
    bool ready;
    u8 GetEnabled() const { return enabled; }
    bool IsEnabled() const { return GetEnabled(); }
};

EC void __builtin_delete(void *);
EC void FillMessageTiles(MessageTileSize, void *, u32);
EC u32 DrawMessageGlyph(MessageTileSize, void *, u32, u32, u32);
EC u32 DrawMessageGlyphWithColors(MessageTileSize, void *, u32, u32, u32, u32, u32);
EC void DrawMessageTileString(MessageTileSize, void *, u32, u32, const char *);
EC void DrawMessageChoiceText(MessageWindowState *, const u8 &, const char *, const void *);
EC u32 GetMessageChoicePosition(u32, u32);
EC void func_0805E850(void *, void *, u32);
EC void ResourceHandle_Release(void *, u32);
EC void ResourceHandles_Destroy(void *, u32);
EC void TileHandle_Release(void *, u32);
EC void TileHeapOwner_Destroy(void *, u32);
EC void TaskNode_Destroy(void *, u32);
struct MessageCursorTiles;
EC void DestroyMessageCursorTiles(MessageCursorTiles *, u32);
EC void TaskList_Destroy(void *, u32);
EC u8 vtable_unk_080E5A28[];
EC u8 vtable_unk_080E7868[], vtable_unk_080E7858[], vtable_unk_080E7848[], vtable_unk_080E7838[];
EC MessageWindowState * InitializeMessageWindowState(MessageWindowState *, u32, u32, u32, u32, void *, void *);
EC void ClearMessageTextCursor(MessageTextCursor *);
EC void TaskList_Append(void *, void *);
struct MessageScript;
EC void StartMessageScript(MessageScript &, const char *, const void *);
EC void SetMessageScriptRate(MessageScript &, u16);
struct MessagePortraitResources
{
    u32 const * volatile vtable;
    STRUCT_PAD(0x04, 0x20);
    u16 clipCount;
    STRUCT_PAD(0x22, 0x30);
};

struct MessagePortraitClip
{
    void const * keyframes;
    u16 length;
};

struct MessagePortraitClips
{
    MessagePortraitClip * entries;
};

struct PACKED MessageGraphicsFlags
{
    u32 screenBase : 5;
    u32 firstTile : 10;
    u32 palette : 4;
    u32 spritePalette : 4;
    u32 unused : 9;
};
struct MessageWindowGraphics
{
    u32 unknown[3];
    MessageGraphicsFlags flags;
};
struct MessageGraphicsFrame
{
    u32 unknown[4];
    const void * palette;
    u32 tail[3];
};
struct MessageWindowGraphicsScratch
{
    u32 fill;
    MessageGraphicsFrame frame;
    MessagePortraitResources resources;
};

EC void DrawMessageFrame(u16 *, u32, u32, u32, u32, u32, u32);
EC const void * gUnk_080F9F78;
EC const u8 gUnk_08728208[];
EC void func_0805E790(MessageGraphicsFrame *, MessagePortraitResources *, u32);

EC void func_0805E6CC(MessagePortraitResources *, void const *);
EC u8 const gUnk_0852D984[];
EC void func_0805E860(void *, u32);
EC const u8 gUnk_080F9F3C[];
EC void DestroyMessageWindowState(MessageWindowState *, u32);
EC u32 UpdateMessageWindowState(MessageWindowState *, u32, u32, u32, u32, u32, u32);
EC void BeginMessageWindowOpening(MessageWindowState *);
EC void CompleteMessageWindowOpening(MessageWindowState *);
EC void BeginMessageWindowClosing(MessageWindowState *);
EC void HideMessageWindowState(MessageWindowState *);
EC void ClearMessageWindowStatePortrait(MessageWindowState *);
EC void ClearMessageWindowStateSpeakerName(MessageWindowState *);
EC void ClearMessageWindowStateIndicator(MessageWindowState *);
EC void SetMessageWindowStateText(MessageWindowState *, const char *, u16, const void *);
EC void SetMessageWindowStateChoices(MessageWindowState *, const char *, const char *, const char *, const char *, const char *, const char *, const void *);
EC void SetMessageWindowStatePromptChoices(MessageWindowState *, const char *, const char *, const char *, const char *, const char *, const void *);
EC void SetMessageWindowStatePortrait(MessageWindowState *, u32);
EC void SetMessageWindowStateSpeakerName(MessageWindowState *, const char *);
EC void SetMessageWindowStateIndicator(MessageWindowState *, u32);

struct MessagePortraitClipSet
{
    MessagePortraitClip clips[4];
};

struct MessagePortraitAnimationMethods
{
    STRUCT_PAD(0, 0xC);
    void (*getClip)(SpriteAnimationClip *, MessagePortraitResources const *, u32);
    void (*getFrame)(SpriteFrameView *, MessagePortraitResources const *, u32);
};

EC void * CopyMessagePortraitFrameBytes(void *, void const *, unsigned) asm("memcpy");

EC i32 __divsi3(i32, i32);
EC i32 __modsi3(i32, i32);
EC void FormatDecimalDigits(u32 number, char * buffer);
EC u8 gDigitGlyphBase[];
EC u8 gGlyphSpace[];
EC u8 gGlyphMinus[];
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u8 vtable_unk_080E78E0[];

EC SECTION(".text.message_rendering.0804EB64") void func_0804EB64(i32 valueArg, u8 * outputArg, u32 widthArg)
{
    register i32 value asm("r6");
    register u8 * output asm("r9");
    u32 width;
    asm("add %0, %1, #0" : "=r"(value) : "r"(valueArg));
    asm("mov %0, %1" : "=r"(output) : "r"(outputArg));
    asm("add %0, %1, #0" : "=r"(width) : "r"(widthArg));
    char formatted[11];
    char digits[12];
    if (width != 0)
    {
        register u32 negative asm("sl") = 0;
        if (value < 0)
        {
            value = -value;
            asm("movs r1, #1\n\tmov %0, r1" : "+r"(negative));
        }
        register u32 count asm("r5") = 0;
        register u32 scratch4 asm("r4");
        register u32 scratch8 asm("r8");
        asm volatile(
            "mov r0, sp\n"
            "\tadd r0, r0, r7\n"
            "\tstr r0, [sp, #0x18]\n"
            "\tcmp r5, r7\n"
            "\tbcs 3f\n"
            "\tadd r1, sp, #0xc\n"
            "\tmov r8, r1\n"
            "1:\n"
            "\tmov r0, r8\n"
            "\tadd r4, r0, r5\n"
            "\tmov r0, r6\n"
            "\tmov r1, #0xa\n"
            "\tbl __modsi3\n"
            "\tadd r0, r0, #0x30\n"
            "\tstrb r0, [r4]\n"
            "\tmov r0, r6\n"
            "\tmov r1, #0xa\n"
            "\tbl __divsi3\n"
            "\tmov r6, r0\n"
            "\tcmp r6, #0\n"
            "\tbne 2f\n"
            "\tadd r5, r5, #1\n"
            "\tcmp r5, r7\n"
            "\tbcs 3f\n"
            "\tmov r4, r8\n"
            "\tmov r1, #0x20\n"
            "4:\n"
            "\tadd r0, r4, r5\n"
            "\tstrb r1, [r0]\n"
            "\tadd r5, r5, #1\n"
            "\tcmp r5, r7\n"
            "\tbcc 4b\n"
            "\tb 3f\n"
            "2:\n"
            "\tadd r5, r5, #1\n"
            "\tcmp r5, r7\n"
            "\tbcc 1b\n"
            "3:"
            : "+r"(width), "+r"(value), "+r"(count), "+r"(scratch4), "+r"(scratch8) : : "r0", "r1", "r2", "r3");
        u8 * volatile end;
        asm("" : "+m"(end));
        register u32 negativeCheck asm("r1") = negative;
        asm("" : "+r"(negativeCheck));
        if (negativeCheck != 0)
            digits[count] = '-';
        u32 index = 0;
        while (index < width)
        {
            formatted[width - 1 - index] = digits[index];
            index++;
        }
        asm volatile("movs r0, #0\n\tldr r6, [sp, #0x18]\n\tstrb r0, [r6]");
    }
    else
    {
        register i32 number asm("r2") = value;
        char * write = formatted;
        if (number < 0)
        {
            *write = '-';
            write++;
            number = -number;
        }
        FormatDecimalDigits(number, write);
        formatted[10] = width;
    }
    register char * scan asm("r2") = formatted;
    register u8 * digitGlyphs asm("r5") = gDigitGlyphBase;
    register u8 * spaceGlyph asm("r4") = gGlyphSpace;
    register u8 * minusGlyph asm("r3") = gGlyphMinus;
    register u32 current asm("r1");
    register u8 * copyOut asm("r6");
    goto test;
copy:
    {
        u32 first = reinterpret_cast<u8 *>(current)[0];
        copyOut = output;
        copyOut[0] = first;
        copyOut[1] = reinterpret_cast<u8 *>(current)[1];
    }
    asm("movs r0, #2\n\tadd %0, %0, r0" : "+r"(output));
    scan++;
test:
    current = *reinterpret_cast<u8 *>(scan);
    if (current == 0)
        goto done;
    if (static_cast<u8>(current - '0') <= 9)
    {
        current = current * 3 + reinterpret_cast<u32>(digitGlyphs);
        goto copy;
    }
    if (current == ' ')
    {
        current = reinterpret_cast<u32>(spaceGlyph);
        goto copy;
    }
    if (current == '-')
    {
        current = reinterpret_cast<u32>(minusGlyph);
        goto copy;
    }
done:
    register u32 finalZero asm("r0") = 0;
    register u8 * finalOut asm("r1") = output;
    *finalOut = finalZero;
}

EC SECTION(".text.080ADCA4") void LoadMessagePortraitAnimationFrame(MessagePortraitClips & owner, u32 portraitId)
{
    struct PortraitFrameLookup
    {
        MessagePortraitClipSet frame;
        MessagePortraitResources resources;
        MessagePortraitClip clip;
    } lookup;
    register u32 clipId asm("r8") = portraitId;
    asm ("" : "+h" (clipId));
    register MessagePortraitClipSet * destination asm("r4") = reinterpret_cast<MessagePortraitClipSet *>(owner.entries);
    asm ("" : "+l" (destination));
    register void const * data asm("r1") = gUnk_0852D984;
    asm ("" : "+l" (data));
    register MessagePortraitResources * initialize asm("r0") = &lookup.resources;
    asm ("" : "+l" (initialize));
    func_0805E6CC(initialize, data);
    register MessagePortraitResources * resources asm("r6");
    asm ("add %0, sp, %2" : "=l" (resources) : "m" (lookup.resources.vtable), "I" (offsetof(PortraitFrameLookup, resources)));
    register MessagePortraitAnimationMethods const * methods asm("r5") =
        reinterpret_cast<MessagePortraitAnimationMethods const *>(lookup.resources.vtable);
    asm ("" : "+l" (methods));
    register SpriteAnimationClip * clip asm("r0") = reinterpret_cast<SpriteAnimationClip *>(&lookup.clip);
    asm ("" : "+l" (clip));
    methods->getClip(clip, resources, clipId);
    register unsigned frameId asm("r2") = static_cast<SpriteKeyframe const *>(lookup.clip.keyframes)->frame;
    asm ("" : "+l" (frameId));
    register SpriteFrameView * frame asm("r0") = reinterpret_cast<SpriteFrameView *>(&lookup.frame);
    asm ("" : "+l" (frame));
    methods->getFrame(frame, resources, frameId);
    lookup.resources.vtable = reinterpret_cast<u32 const *>(vtable_unk_080E5A28);
    frame = reinterpret_cast<SpriteFrameView *>(&lookup.frame);
    asm ("" : "+l" (frame));
    register MessagePortraitClipSet * frameSource asm("r1") = &lookup.frame;
    asm ("" : "+l" (frameSource));
    CopyMessagePortraitFrameBytes(frame, frameSource, sizeof(*frame));
    *destination = lookup.frame;
}

static inline void ClearMessagePortraitClipLength(MessagePortraitClip * clip, unsigned zero)
{
    asm ("strh %1, [%2, #4]" : "=m" (clip->length) : "l" (zero), "l" (clip));
}

EC SECTION(".text.080ADC00") MessagePortraitClips * CreateMessagePortraitClips(MessagePortraitClips * owner)
{
    register MessagePortraitClipSet * set asm("r2") =
        static_cast<MessagePortraitClipSet *>(operator new(sizeof(MessagePortraitClipSet)));
    asm ("" : "+l" (set));
    register unsigned zero asm("r0") = 0;
    asm ("" : "+l" (zero));
    set->clips[0].keyframes = reinterpret_cast<void *>(zero);
    ClearMessagePortraitClipLength(set->clips, zero);
    register MessagePortraitClip * clip asm("r1") = set->clips;
    asm ("" : "+l" (clip));
    ++clip;
    asm ("" : "+l" (clip));
    set->clips[1].keyframes = reinterpret_cast<void *>(zero);
    ClearMessagePortraitClipLength(clip, zero);
    ++clip;
    asm ("" : "+l" (clip));
    set->clips[2].keyframes = reinterpret_cast<void *>(zero);
    ClearMessagePortraitClipLength(clip, zero);
    ++clip;
    asm ("" : "+l" (clip));
    set->clips[3].keyframes = reinterpret_cast<void *>(zero);
    ClearMessagePortraitClipLength(clip, zero);
    owner->entries = set->clips;
    return owner;
}

EC SECTION(".text.080ADD08") MessagePortraitClipSet & CopyMessagePortraitClips(MessagePortraitClipSet & output, MessagePortraitClips const & owner)
{
    register MessagePortraitClipSet * original asm("r0") = &output;
    register MessagePortraitClipSet * destination asm("r2") = original;
    asm ("" : "+l" (destination) : "l" (original));
    register MessagePortraitClipSet const * source asm("r1") = reinterpret_cast<MessagePortraitClipSet const *>(owner.entries);
    asm ("" : "+l" (source));
    *destination = *source;
    return *original;
}

// 0x080ADC30
EC SECTION(".text.080ADC30") SpriteFrameView ** CreateMessagePortraitFrame(SpriteFrameView ** output, u32 clip_id)
{
    struct PortraitFrameLookup
    {
        MessagePortraitResources resources;
        SpriteKeyframe const * keyframes;
        u16 length;
    } lookup;
    register SpriteFrameView ** result asm("r8") = output;
    register u32 clip asm("r5") = clip_id;
    SpriteFrameView * frame = static_cast<SpriteFrameView *>(operator new(sizeof(SpriteFrameView)));
    func_0805E6CC(&lookup.resources, gUnk_0852D984);
    MessagePortraitAnimationMethods const * methods = reinterpret_cast<MessagePortraitAnimationMethods const *>(lookup.resources.vtable);
    methods->getClip(reinterpret_cast<SpriteAnimationClip *>(&lookup.keyframes), &lookup.resources, clip);
    u32 frame_id = lookup.keyframes->frame;
    register SpriteFrameView * frame_arg asm("r0") = frame;
    register void (*get_frame)(SpriteFrameView *, MessagePortraitResources const *, u32) asm("r3") = methods->getFrame;
    get_frame(frame_arg, &lookup.resources, frame_id);
    lookup.resources.vtable = reinterpret_cast<u32 const *>(vtable_unk_080E5A28);
    *result = frame;
    return result;
}

EC SECTION(".text.080ADC84") void DestroyMessagePortraitClips(MessagePortraitClips * clips, unsigned flags)
{
    __builtin_delete(clips->entries);
    if (flags & 1)
        __builtin_delete(clips);
}

EC SECTION(".text.080ADD20") u32 GetMessagePortraitCount()
{
    MessagePortraitResources resources;
    func_0805E6CC(&resources, gUnk_0852D984);
    u32 count = resources.clipCount;
    resources.vtable = reinterpret_cast<u32 const *>(vtable_unk_080E5A28);
    return count;
}


EC SECTION(".text.message_window.080510E8") void func_080510E8(void * self)
{
    register u8 * object asm("r8") = static_cast<u8 *>(self);
    register i32 row asm("r1") = 0;
    do
    {
        i32 slot = 0;
        register u32 rowOffset asm("r0") = static_cast<u32>(row) << 2;
        row++;
        register u32 rowCopy asm("r9") = row;
        register u8 * rowPointer asm("r6") = reinterpret_cast<u8 *>(rowOffset + reinterpret_cast<u32>(object));
        rowPointer += 8;
        do
        {
            asm("" : "+r"(slot));
            u8 * entries = static_cast<u8 *>(*reinterpret_cast<void * volatile *>(rowPointer));
            u8 * entry = entries + (static_cast<u32>(slot) << 4);
            if (entry[12] != 0)
            {
                register u8 * handle asm("r2") = entry + 4;
                register u32 sourceWord asm("r1") = *reinterpret_cast<u32 *>(handle + 4);
                u32 nonzero = sourceWord | -sourceWord;
                if (static_cast<i32>(nonzero) < 0)
                {
                    u8 * sourcePixels = *reinterpret_cast<u8 **>(entry) + 4;
                    u32 index = TileHandle_GetTileIndex(handle, sourceWord);
                    index <<= 5;
                    void * destination = reinterpret_cast<void *>(index + 0x06010000);
                    CpuFastSet(sourcePixels, destination, 64);
                }
                entry[12] = 0;
            }
            slot++;
        } while (slot <= 6);
        row = rowCopy;
    } while (row <= 2);
    register u8 * flagPointer asm("r1") = object;
    if (*reinterpret_cast<volatile u8 *>(flagPointer + 25) != 0)
        *reinterpret_cast<volatile u8 *>(flagPointer + 25) = 0;
    flagPointer = object;
    if (*reinterpret_cast<volatile u8 *>(flagPointer + 26) != 0)
        *reinterpret_cast<volatile u8 *>(flagPointer + 26) = 0;
}

EC SECTION(".text.message_window.080512B8") u32 func_080512B8(void * self, u32 row)
{
    i32 value = row + *(static_cast<u8 *>(self) + 24);
    if (value > 2)
        value -= 3;
    return value;
}

EC SECTION(".text.message_window.080512C8") void * func_080512C8(void * self, u32 row)
{
    return *reinterpret_cast<void **>(static_cast<u8 *>(self) + row * 4 + 8);
}

EC SECTION(".text.message_window.080512D0") void * func_080512D0(void * self, u32 row)
{
    return *reinterpret_cast<void **>(static_cast<u8 *>(self) + row * 4 + 8);
}

struct MessageWindowPackedThird
{
    u16 third : 14;
    u16 unused : 2;
};

struct MessageWindowPackedFlag
{
    u8 unused : 6;
    u8 clear : 1;
    u8 flag : 1;
};

EC SECTION(".text.message_window.080512D8") void * func_080512D8(void * self, u32 first, u32 second, u32 third, u32 unusedFlag)
{
    u8 * object = static_cast<u8 *>(self);
    register u32 flagValue asm("r5");
    asm volatile("add r4, sp, #0xc\n\tldrb %0, [r4]" : "=r"(flagValue));
    u32 zero = 0;
    *reinterpret_cast<u32 *>(object) = zero;
    *reinterpret_cast<u32 *>(object + 4) = zero;
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(vtable_unk_080E78E0);
    *reinterpret_cast<u32 *>(object + 12) = first;
    *reinterpret_cast<u32 *>(object + 16) = second;
    reinterpret_cast<MessageWindowPackedThird *>(object + 20)->third = third;
    MessageWindowPackedFlag * packedFlag = reinterpret_cast<MessageWindowPackedFlag *>(object + 21);
    packedFlag->clear = 0;
    packedFlag->flag = flagValue;
    return self;
}

EC SECTION(".text.message_window.08050C70") void * func_08050C70(void * output)
{
    u8 data[9];
    u8 * end = data + 8;
    *end = 0;
    memset(data, 0, end - data);
    asm volatile("mov r0, sp\n\tadd r0, r0, #2\n\tmov r2, #1\n\tstrb r2, [r0]\n\tmov r1, sp\n\tadd r1, r1, #3\n\tmov r0, #0x15\n\tstrb r0, [r1]\n\tmov r0, sp\n\tadd r0, r0, #7\n\tstrb r2, [r0]");
    register u8 * copyOut asm("r1") = static_cast<u8 *>(output);
    register u8 * copyIn asm("r0") = data;
    register u32 first asm("r2");
    register u32 second asm("r3");
    asm volatile("ldmia %0!, {%2, %3}\n\tstmia %1!, {%2, %3}" : "+r"(copyIn), "+r"(copyOut), "=r"(first), "=r"(second));
    return output;
}

EC SECTION(".text.message_window.08050CB0") u32 func_08050CB0(u32 first, u32 second, u32 flags)
{
    register u32 value asm("r2") = flags;
    register u32 three asm("r1") = 3;
    value &= 0xffffff00;
    value |= three;
    return value;
}


EC u8 vtable_unk_080E7878[];
EC u8 vtable_unk_080E78A8[];
EC u32 __umodsi3(u32, u32);

struct PackedMessageCommandFields
{
    u32 first : 5;
    u32 second : 10;
    u32 third : 4;
    u32 fourth : 4;
    u32 unused : 9;
};

EC SECTION(".text.message_window.08050EE4") void * func_08050EE4(void * self, u32 first, u32 second, u32 third, u32 fourth)
{
    u8 * object = static_cast<u8 *>(self);
    u32 zero = 0;
    *reinterpret_cast<u32 *>(object) = zero;
    *reinterpret_cast<u32 *>(object + 4) = zero;
    *reinterpret_cast<u32 *>(object + 8) = reinterpret_cast<u32>(vtable_unk_080E7878);
    PackedMessageCommandFields * packed = reinterpret_cast<PackedMessageCommandFields *>(object + 12);
    packed->first = first;
    packed->second = second;
    packed->third = third;
    {
        register u32 mask15 asm("r1") = 15;
        fourth &= mask15;
        fourth <<= 3;
    }
    register u32 high asm("r2") = object[14];
    register u32 masked asm("r1");
    asm("mov %0, #0x79\n\tneg %0, %0" : "=r"(masked));
    masked &= high;
    masked |= fourth;
    object[14] = masked;
    return self;
}

EC SECTION(".text.message_window.08050F4C") u32 func_08050F4C(void * self)
{
    u8 value = *(static_cast<u8 *>(self) + 4);
    register u32 result asm("r1") = value;
    if (value != 0)
        result = 1;
    return result;
}
asm(".section .text.message_window.08050F4C\n\t.short 0");

EC SECTION(".text.message_window.08050F60") void func_08050F60(void * self, void * input, u8 value)
{
    u8 * object = static_cast<u8 *>(self);
    *reinterpret_cast<u8 **>(object) = vtable_unk_080E78A8;
    *reinterpret_cast<u32 *>(object + 4) = *reinterpret_cast<u32 *>(input);
    object[8] = value;
}

EC SECTION(".text.message_window.08050F70") u32 func_08050F70(void * self)
{
    return *(static_cast<u8 *>(self) + 26);
}

EC SECTION(".text.message_window.08050F74") void func_08050F74(void * self, u32 second, u32 third)
{
    register u8 * object asm("r4") = static_cast<u8 *>(self);
    register u32 row asm("r5") = second;
    register u32 value asm("r0") = third;
    if (value > 2)
        value = __umodsi3(value, 3);
    *reinterpret_cast<u16 *>(object + 22) = value;
    value = row;
    if (value > 27)
        value = __umodsi3(value, 28);
    *reinterpret_cast<u16 *>(object + 20) = value;
    object[25] = 0;
}

EC SECTION(".text.message_window.08050D34") i32 GetMessageWindowPhase(MessageWindow * handle)
{
    return handle->state->phase;
}

EC SECTION(".text.message_window.08050D3C") u32 UpdateMessageWindow(MessageWindow * handle, u32 input, u32 a, u32 b, u32 c, u32 d, u32 e)
{
    return UpdateMessageWindowState(handle->state, input, a, b, c, d, e);
}

EC SECTION(".text.message_window.08050D5C") void OpenMessageWindow(MessageWindow * handle)
{
    BeginMessageWindowOpening(handle->state);
}

EC SECTION(".text.message_window.08050D68") void FinishOpeningMessageWindow(MessageWindow * handle)
{
    CompleteMessageWindowOpening(handle->state);
}

EC SECTION(".text.message_window.08050D74") void CloseMessageWindow(MessageWindow * handle)
{
    BeginMessageWindowClosing(handle->state);
}

EC SECTION(".text.message_window.08050D80") void HideMessageWindow(MessageWindow * handle)
{
    HideMessageWindowState(handle->state);
}

EC SECTION(".text.message_window.08050D8C") void SetMessageWindowText(MessageWindow * handle, const char * text)
{
    SetMessageWindowStateText(handle->state, text, 256, 0);
}

EC SECTION(".text.message_window.08050DA0") void SetMessageWindowTextSubstitutions(MessageWindow * handle, const char * text, const void * substitutions)
{
    SetMessageWindowStateText(handle->state, text, 256, substitutions);
}

EC SECTION(".text.message_window.08050DB4") void SetMessageWindowTextSpeed(MessageWindow * handle, const char * text, u16 speed)
{
    SetMessageWindowStateText(handle->state, text, speed, 0);
}

EC SECTION(".text.message_window.08050DC8") void SetMessageWindowTextOptions(MessageWindow * handle, const char * text, u16 speed, const void * substitutions)
{
    SetMessageWindowStateText(handle->state, text, speed, substitutions);
}

EC SECTION(".text.message_window.08050DD8") u8 DisableMessageWindowInstantText(MessageWindow * handle)
{
    MessageWindowState * state = handle->state;
    u8 previous = state->instantText;
    state->instantText = 0;
    return previous;
}

EC SECTION(".text.message_window.08050DE4") u8 EnableMessageWindowInstantText(MessageWindow * handle)
{
    MessageWindowState * state = handle->state;
    u8 previous = state->instantText;
    state->instantText = 1;
    return previous;
}

EC SECTION(".text.message_window.08050DF0") u32 GetMessageWindowSelection(MessageWindow * handle)
{
    MessageWindowState * state = handle->state;
    return state->phase != 6 ? state->selection : 0;
}

EC SECTION(".text.message_window.08050E0C") void ConfigureMessageWindowChoices(MessageWindow * handle, const char * first, const char * second, const char * third, const char * fourth, const char * fifth, const char * sixth, const void * substitutions)
{
    SetMessageWindowStateChoices(handle->state, first, second, third, fourth, fifth, sixth, substitutions);
}

EC SECTION(".text.message_window.08050E30") void ConfigureMessageWindowPromptChoices(MessageWindow * handle, const char * prompt, const char * first, const char * second, const char * third, const char * fourth, const void * substitutions)
{
    SetMessageWindowStatePromptChoices(handle->state, prompt, first, second, third, fourth, substitutions);
}

EC SECTION(".text.message_window.08050E50") void SetMessageWindowPortrait(MessageWindow * handle, u32 portrait)
{
    SetMessageWindowStatePortrait(handle->state, portrait);
}

EC SECTION(".text.message_window.08050E5C") void ClearMessageWindowPortrait(MessageWindow * handle)
{
    ClearMessageWindowStatePortrait(handle->state);
}

EC SECTION(".text.message_window.08050E68") void SetMessageWindowSpeakerName(MessageWindow * handle, const char * name)
{
    SetMessageWindowStateSpeakerName(handle->state, name);
}

EC SECTION(".text.message_window.08050E74") void ClearMessageWindowSpeakerName(MessageWindow * handle)
{
    ClearMessageWindowStateSpeakerName(handle->state);
}

EC SECTION(".text.message_window.08050E80") void SetMessageWindowIndicator(MessageWindow * handle, u32 indicator)
{
    SetMessageWindowStateIndicator(handle->state, indicator);
}

EC SECTION(".text.message_window.08050E8C") void ClearMessageWindowIndicator(MessageWindow * handle)
{
    ClearMessageWindowStateIndicator(handle->state);
}

EC SECTION(".text.message_window.0805039C") void BeginMessageWindowOpening(MessageWindowState * window) // 0x0805039C
{
    if (window->phase == 0)
    {
        ClearMessageTextCursor(&window->textCursor);
        u32 style = window->style;
        void * commands = (u8 *) window + 0x20;
        if (style != 1)
            TaskList_Append(commands, (u8 *) window + 0x130);
        TaskList_Append(commands, (u8 *) window + 0x148);
        window->animationFrame = 0;
    }
    if (window->phase < 0) return;
    if (window->phase > 2) return;
    window->phase = 1;
}

EC SECTION(".text.message_window.080503E4") void CompleteMessageWindowOpening(MessageWindowState * window) // 0x080503E4
{
    BeginMessageWindowOpening(window);
    window->phase = 3;
    window->animationFrame = 9;
}

EC SECTION(".text.message_window.080503FC") void BeginMessageWindowClosing(MessageWindowState * window) // 0x080503FC
{
    if (window->phase != 0)
        window->phase = 2;
}

EC SECTION(".text.message_window.08050410") void HideMessageWindowState(MessageWindowState * window) // 0x08050410
{
    if (window->phase != 0)
        window->phase = 0;
}

EC SECTION(".text.message_window.08050424") void SetMessageWindowStateText(MessageWindowState * window, const char * text, u16 speed, const void * substitutions) // 0x08050424
{
    if (window->phase >= 0)
    {
        if (window->phase <= 2)
            CompleteMessageWindowOpening(window);
        else if (window->phase <= 6)
            ClearMessageTextCursor(&window->textCursor);
    }
    MessageScript * parser = (MessageScript *) ((u8 *) window + 0xec);
    StartMessageScript(*parser, text, substitutions);
    SetMessageScriptRate(*parser, speed);
    window->phase = 4;
}

struct MessageChoicePrintContext
{
    void * volatile vtable;
};

struct PACKED MessageChoicePosition
{
    u8 row : 2;
    u8 column : 5;
    u8 unused : 1;
};

EC u8 vtable_unk_080E78F0[];
EC u32 UpdateMessageScript(MessageScript &, MessageTextCursor *, MessageChoicePrintContext *);

inline u32 WrapChoiceCoordinate(u32 coordinate, u32 limit)
{
    if (coordinate > limit - 1) coordinate %= limit;
    return coordinate;
}

inline void SetChoiceCursorPosition(MessageTextCursor * input, u32 column, u32 row)
{
    register MessageTextCursor * cursor asm("r5") = input;
    cursor->row = WrapChoiceCoordinate(row, 3);
    asm ("" : : "r" (cursor));
    cursor->column = WrapChoiceCoordinate(column, 28);
    cursor->needsClear = 0;
}

inline void FlushChoiceText(MessageScript & script, MessageTextCursor * cursor)
{
    register MessageTextCursor * activeCursor asm("r6") = cursor;
    asm ("" : "+r" (activeCursor));
    register MessageScript * activeScript asm("r5") = &script;
    asm ("" : "+r" (activeScript));
    register void * methods asm("r4") = vtable_unk_080E78F0;
    asm ("" : "+r" (methods));
    u32 result;
    do
    {
        MessageChoicePrintContext context;
        context.vtable = methods;
        result = UpdateMessageScript(*activeScript, activeCursor, &context);
        context.vtable = methods;
    } while (result == 1);
}

EC SECTION(".text.message_window.080507F8") void DrawMessageChoiceText(MessageWindowState * window, const u8 & position, const char * text, const void * substitutions)
{
    asm ("" : : "r" (window));
    const MessageChoicePosition & cell = reinterpret_cast<const MessageChoicePosition &>(position);
    u32 column = cell.column;
    u32 row = cell.row;
    register MessageTextCursor * cursor asm("r5") = &window->textCursor;
    SetChoiceCursorPosition(cursor, column, row);
    MessageScript & script = *reinterpret_cast<MessageScript *>(window->textParser);
    StartMessageScript(script, text, substitutions);
    FlushChoiceText(script, cursor);
}

inline void ClearMessageCursorGlyphTile(MessageGlyphTile * base, u32 column)
{
    MessageGlyphTile * tile = base;
    tile += column;
    register void * const * allocation asm("r4") = &tile->tileBuffer;
    asm ("" : "+r" (allocation));
    void * buffer = *allocation++;
    register u32 columns asm("r0") = 4;
    asm ("" : "+r" (columns));
    FillMessageTiles(MessageTileSize(columns, 2), (u8 *) buffer + 4, 0);
    tile->dirty = reinterpret_cast<const u32 *>(allocation)[1] != 0;
}

EC SECTION(".text.message_rendering.0804F0E0") void ClearMessageTextCursor(MessageTextCursor * cursor)
{
    MessageGlyphTile *** currentRow;
    int changed;
    i32 row;
    MessageTextCursor * clearedCursor;
    i32 nextRow;
    for (row = 0; row <= 2; row = nextRow)
    {
        i32 column = 0;
        register u32 offset asm("r0") = row * 4;
        asm ("" : : "r" (offset));
        nextRow = row + 1;
        register MessageGlyphTile ** tiles asm("r6") =
            (MessageGlyphTile **) (offset + (u32) cursor);
        asm ("" : "+r" (tiles));
        tiles += 2;
        for (; column <= 6; ++column)
        {
            currentRow = &tiles;
            ClearMessageCursorGlyphTile(*(*currentRow), column);
        }
    }
    cursor->row = 0;
    cursor->column = 0;
    cursor->needsClear = 1;
    changed = 1;
    clearedCursor = cursor;
    clearedCursor->changed = changed;
    clearedCursor->printedNonSpace = 0;
}

EC SECTION(".text.message_window.080507D0") u32 GetMessageChoicePosition(u32 layout, u32 choice) // 0x080507D0
{
    if (layout > 7) layout = 0;
    if (choice - 1 > 5) choice = 1;
    return *(const u8 *) (layout * 6 + choice + (u32) gUnk_080F9F3C);
}

inline u32 GetMessagePortraitMinimum()
{
    union
    {
        u32 value;
        u16 halves[2];
    } bound;
    // Preserve the original unsigned lower-bound check.
    bound.halves[0] = 0;
    bound.halves[1] = 0;
    return bound.value;
}

inline u32 MaskHorizontalMessageChoiceButtons(u32 buttons)
{
    register u32 horizontal asm("r2") = buttons;
    horizontal &= 0x30;
    asm ("" : "+r" (horizontal));
    return horizontal;
}

inline u32 MaskMessageChoiceButtons(u32 buttons, u32 mask)
{
    register u32 bits asm("r1") = mask;
    asm ("" : "+r" (bits));
    u32 held = buttons;
    held &= bits;
    return held;
}

EC SECTION(".text.message_window.08050868") u32 UpdateMessageChoiceSelection(u32 layout, i32 selection, u32 buttons)
{
    switch (layout)
    {
    case 0:
    case 5:
        if (MaskMessageChoiceButtons(buttons, 0xc0))
        {
            switch (selection)
            {
            case 1: return 2;
            case 2: return 1;
            }
        }
        else if (MaskHorizontalMessageChoiceButtons(buttons))
        {
            return selection;
        }
        break;
    case 1:
        if (MaskMessageChoiceButtons(buttons, 0x80))
        {
            switch (selection)
            {
            case 1: return 2;
            case 2: return 3;
            case 3: return 1;
            }
        }
        else if (MaskMessageChoiceButtons(buttons, 0x40))
        {
            switch (selection)
            {
            case 1: return 3;
            case 2: return 1;
            case 3: return 2;
            }
        }
        else if (MaskHorizontalMessageChoiceButtons(buttons))
        {
            return selection;
        }
        break;
    case 6:
        if (MaskMessageChoiceButtons(buttons, 0x80))
        {
            switch (selection)
            {
            case 1: return 2;
            case 2: return 1;
            case 3: return 2;
            }
        }
        else if (MaskMessageChoiceButtons(buttons, 0x40))
        {
            switch (selection)
            {
            case 1: return 2;
            case 2: return 1;
            case 3: return 2;
            }
        }
        else if (MaskHorizontalMessageChoiceButtons(buttons))
        {
            switch (selection)
            {
            case 1: return 3;
            case 2: return 3;
            case 3: return 1;
            }
        }
        break;
    case 2:
    case 7:
        if (MaskMessageChoiceButtons(buttons, 0x80))
        {
            switch (selection)
            {
            case 1: return 2;
            case 2: return 1;
            case 3: return 4;
            case 4: return 3;
            }
        }
        else if (MaskMessageChoiceButtons(buttons, 0x40))
        {
            switch (selection)
            {
            case 1: return 2;
            case 2: return 1;
            case 3: return 4;
            case 4: return 3;
            }
        }
        else if (MaskHorizontalMessageChoiceButtons(buttons))
        {
            switch (selection)
            {
            case 1: return 3;
            case 2: return 4;
            case 3: return 1;
            case 4: return 2;
            }
        }
        break;
    case 3:
        if (MaskMessageChoiceButtons(buttons, 0x80))
        {
            switch (selection)
            {
            case 1: return 2;
            case 2: return 3;
            case 3: return 1;
            case 4: return 5;
            case 5: return 4;
            }
        }
        else if (MaskMessageChoiceButtons(buttons, 0x40))
        {
            switch (selection)
            {
            case 1: return 3;
            case 2: return 1;
            case 3: return 2;
            case 4: return 5;
            case 5: return 4;
            }
        }
        else if (MaskHorizontalMessageChoiceButtons(buttons))
        {
            switch (selection)
            {
            case 1: return 4;
            case 2: return 5;
            case 3: return 5;
            case 4: return 1;
            case 5: return 2;
            }
        }
        break;
    case 4:
        if (MaskMessageChoiceButtons(buttons, 0x80))
        {
            switch (selection)
            {
            case 1: return 2;
            case 2: return 3;
            case 3: return 1;
            case 4: return 5;
            case 5: return 6;
            case 6: return 4;
            }
        }
        else if (MaskMessageChoiceButtons(buttons, 0x40))
        {
            switch (selection)
            {
            case 1: return 3;
            case 2: return 1;
            case 3: return 2;
            case 4: return 6;
            case 5: return 4;
            case 6: return 5;
            }
        }
        else if (MaskHorizontalMessageChoiceButtons(buttons))
        {
            switch (selection)
            {
            case 1: return 4;
            case 2: return 5;
            case 3: return 6;
            case 4: return 1;
            case 5: return 2;
            case 6: return 3;
            }
        }
        break;
    }
    return 1;
}

EC SECTION(".text.message_window.08050AD8") void SetMessageWindowStatePortrait(MessageWindowState * window, u32 portrait)
{
    if (portrait < GetMessagePortraitMinimum() || portrait >= GetMessagePortraitCount())
    {
        ClearMessageWindowStatePortrait(window);
        return;
    }
    switch (window->portraitFlags.visible)
    {
    case 1:
        if (window->portraitId == portrait) return;
        break;
    default:
        window->portraitFlags.visible = 1;
    }
    LoadMessagePortraitAnimationFrame(*(MessagePortraitClips *) window->portraitResource, portrait);
    window->portraitId = portrait;
    window->portraitFlags.dirty = 1;
}

EC SECTION(".text.message_window.08050B3C") void ClearMessageWindowStatePortrait(MessageWindowState * window) // 0x08050B3C
{
    window->portraitFlags.visible = 0;
}

EC SECTION(".text.message_window.08050B50") void SetMessageWindowStateSpeakerName(MessageWindowState * inputWindow, const char * inputName)
{
    register MessageWindowState * window = inputWindow;
    register const char * name = inputName;
    register u32 length asm("r6") = name ? strlen(name) : 0;
    if (length - 1 > 11)
    {
        ClearMessageWindowStateSpeakerName(window);
        return;
    }
    register const char * source = name;
    register u32 tile asm("r5") = 0;
    register u32 tileWidth = 4;
    register u32 tileHeight = 2;
    do
    {
        register u8 * tileBase asm("r1") = (u8 *) window + tile * sizeof(window->speakerNameTiles[0]);
        MessageTileSize size(tileWidth, tileHeight);
        asm ("" : : "r" (size));
        register u8 * pixels asm("r4") = tileBase + offsetof(MessageWindowState, speakerNameTiles[0].pixels);
        asm ("" : : "r" (size));
        FillMessageTiles(size, pixels, 0);
        ++tile;
        if (length)
        {
            char chunk[5];
            register char * destination asm("r2") = chunk;
            register u8 * target asm("r1") = pixels;
            asm ("" : "+r" (target), "+r" (destination));
            do
            {
                *destination++ = *source++;
                --length;
            } while (length && destination != chunk + 4);
            *destination = 0;
            DrawMessageTileString(MessageTileSize(tileWidth, tileHeight), target, 0, 0, chunk);
        }
    } while (tile <= 2);
    window->speakerNameFlags.visible = 1;
    window->speakerNameFlags.dirty = 1;
}

EC SECTION(".text.message_window.08050C18") void ClearMessageWindowStateSpeakerName(MessageWindowState * window) // 0x08050C18
{
    window->speakerNameFlags.visible = 0;
}

EC SECTION(".text.message_window.08050C2C") void SetMessageWindowStateIndicator(MessageWindowState * window, u32 indicator) // 0x08050C2C
{
    void * resource = (u8 *) window + 0x504;
    if (indicator >= *(u16 *) ((u8 *) resource + 0x20))
        ClearMessageWindowStateIndicator(window);
    else
    {
        window->indicatorVisible = 1;
        func_0805E860((u8 *) window + 0x534, indicator);
    }
}

EC SECTION(".text.message_window.08050C64") void ClearMessageWindowStateIndicator(MessageWindowState * window) // 0x08050C64
{
    window->indicatorVisible = 0;
}

EC SECTION(".text.message_window.08050D0C") void DestroyMessageWindow(MessageWindow * window, u32 flags) // 0x08050D0C
{
    register MessageWindow * self asm("r4") = window;
    register u32 deleteFlags asm("r5") = flags;
    if (self->state != nullptr)
        DestroyMessageWindowState(self->state, 3);
    if (deleteFlags & 1)
        operator delete(self);
}

EC SECTION(".text.message_window.08050478") void SetMessageWindowStateChoices(MessageWindowState * window, const char * first, const char * second, const char * third, const char * fourth, const char * fifth, const char * sixth, const void * substitutions) // 0x08050478
{
    if (window->phase >= 0)
    {
        if (window->phase <= 2) CompleteMessageWindowOpening(window);
        else if (window->phase <= 6) ClearMessageTextCursor(&window->textCursor);
    }
    u32 layout = 4;
    u32 lineWidth = 12; // Choice widths are limits in encoded bytes.
    if (sixth == nullptr)
    {
        layout = 3;
        if (fifth == nullptr)
        {
            layout = 2;
            if (fourth == nullptr)
            {
                lineWidth = 26;
                layout = ((u32) third | -(u32) third) >> 31;
            }
        }
    }
    switch (layout)
    {
    default: layout = 0;
    case 4: if (sixth == nullptr || strlen(sixth) > lineWidth) sixth = (const char *) gUnk_080F9F3C;
    case 3: if (fifth == nullptr || strlen(fifth) > lineWidth) fifth = (const char *) gUnk_080F9F3C;
    case 2: if (fourth == nullptr || strlen(fourth) > lineWidth) fourth = (const char *) gUnk_080F9F3C;
    case 1: if (third == nullptr || strlen(third) > lineWidth) third = (const char *) gUnk_080F9F3C;
    case 0:
        if (second == nullptr || strlen(second) > lineWidth) second = (const char *) gUnk_080F9F3C;
        if (first == nullptr || strlen(first) > lineWidth) first = (const char *) gUnk_080F9F3C;
    }
    switch (layout)
    {
    case 4:
    { u8 sixthPosition = GetMessageChoicePosition(layout, 6);
        DrawMessageChoiceText(window, sixthPosition, sixth, substitutions); }
    case 3:
    { u8 fifthPosition = GetMessageChoicePosition(layout, 5);
        DrawMessageChoiceText(window, fifthPosition, fifth, substitutions); }
    case 2:
    { u8 fourthPosition = GetMessageChoicePosition(layout, 4);
        DrawMessageChoiceText(window, fourthPosition, fourth, substitutions); }
    case 1:
    { u8 thirdPosition = GetMessageChoicePosition(layout, 3);
        DrawMessageChoiceText(window, thirdPosition, third, substitutions); }
    case 0:
    { u8 secondPosition = GetMessageChoicePosition(layout, 2);
        DrawMessageChoiceText(window, secondPosition, second, substitutions);
        u8 firstPosition = GetMessageChoicePosition(layout, 1);
        DrawMessageChoiceText(window, firstPosition, first, substitutions);
        break; }
    default: layout = 0;
    }
    window->choiceLayout = layout;
    window->selection = 1;
    window->phase = 6;
    func_0805E850((u8 *) window + 0x1c0, (u8 *) window + 0x160, 0);
}

EC SECTION(".text.message_window.08050664") void SetMessageWindowStatePromptChoices(MessageWindowState * window, const char * prompt, const char * first, const char * inputSecond, const char * inputThird, const char * inputFourth, const void * substitutions)
{
    register const char * second = inputSecond;
    register const char * third = inputThird;
    register const char * fourth asm("r6") = inputFourth;
    if (prompt == nullptr || strlen(prompt) > 28) prompt = (const char *) gUnk_080F9F3C;
    register i32 layout = 7;
    register u32 lineWidth = 12;
    if (fourth == nullptr)
    {
        layout = 6;
        if (third == nullptr)
        {
            lineWidth = 26;
            layout = 5;
        }
    }
    switch (layout)
    {
    default: layout = 5;
    case 7: if (fourth == nullptr || strlen(fourth) > lineWidth) fourth = (const char *) gUnk_080F9F3C;
    case 6: if (third == nullptr || strlen(third) > lineWidth) third = (const char *) gUnk_080F9F3C;
    case 5:
        if (second == nullptr || strlen(second) > lineWidth) second = (const char *) gUnk_080F9F3C;
        if (first == nullptr || strlen(first) > lineWidth) first = (const char *) gUnk_080F9F3C;
    }
    ClearMessageTextCursor(&window->textCursor);
    u8 promptPosition = 0;
    DrawMessageChoiceText(window, promptPosition, prompt, substitutions);
    switch (layout)
    {
    case 7:
    { u8 fourthPosition = GetMessageChoicePosition(layout, 4);
        DrawMessageChoiceText(window, fourthPosition, fourth, substitutions); }
    case 6:
    { u8 thirdPosition = GetMessageChoicePosition(layout, 3);
        DrawMessageChoiceText(window, thirdPosition, third, substitutions); }
    case 5:
    { u8 secondPosition = GetMessageChoicePosition(layout, 2);
        DrawMessageChoiceText(window, secondPosition, second, substitutions);
        u8 firstPosition = GetMessageChoicePosition(layout, 1);
        DrawMessageChoiceText(window, firstPosition, first, substitutions);
        break; }
    default: layout = 5;
    }
    window->choiceLayout = layout;
    window->selection = 1;
    window->phase = 6;
    func_0805E850((u8 *) window + 0x1c0, (u8 *) window + 0x160, 0);
}

EC SECTION(".text.message_window.0804F69C") void DestroyMessageWindowState(MessageWindowState * window, u32 flags) // 0x0804F69C
{
    register void * resource asm("r4") = (u8 *) window + 0x548;
    ResourceHandle_Release(resource, *((u32 *) resource + 1));
    ResourceHandles_Destroy(resource, 2);
    *(void **) ((u8 *) window + 0x504) = vtable_unk_080E5A28;
    resource = (u8 *) window + 0x1e8;
    ResourceHandle_Release(resource, *((u32 *) resource + 1));
    ResourceHandles_Destroy(resource, 2);
    DestroyMessagePortraitClips(reinterpret_cast<MessagePortraitClips *>((u8 *) window + 0x1e4), 2);
    resource = (u8 *) window + 0x1d4;
    TileHandle_Release(resource, *((u32 *) resource + 1));
    TileHeapOwner_Destroy(resource, 2);
    *(void **) ((u8 *) window + 0x190) = vtable_unk_080E5A28;
    *(void **) ((u8 *) window + 0x160) = vtable_unk_080E5A28;
    TaskNode_Destroy((u8 *) window + 0x148, 2);
    TaskNode_Destroy((u8 *) window + 0x130, 2);
    TaskNode_Destroy((u8 *) window + 0x120, 2);
    DestroyMessageCursorTiles(reinterpret_cast<MessageCursorTiles *>(&window->textCursor), 2);
    TaskNode_Destroy((u8 *) window + 0xc0, 2);
    u8 * end = (u8 *) window + 0x3c;
    end += *(u32 *) end * 16 + 4;
    for (u8 * transfer = (u8 *) window + 0x40; transfer != end; transfer += 16) {}
    TaskList_Destroy((u8 *) window + 0x20, 2);
    resource = (u8 *) window + 0x18;
    TileHandle_Release(resource, *((u32 *) resource + 1));
    TileHeapOwner_Destroy(resource, 2);
    resource = (u8 *) window + 0x10;
    ResourceHandle_Release(resource, *((u32 *) resource + 1));
    ResourceHandles_Destroy(resource, 2);
    if (flags & 1) operator delete(window);
}

inline bool IsMessageGlyphPixelAligned(u32 position) { return (position & 7) == 0; }
inline u8 * GetMessageGlyphTilePixels(void * pixels, u32 columns, u32 column, u32 row)
{
    return (u8 *) ((columns * row + column) * 32 + (u32) pixels);
}
EC u32 DrawUnalignedMessageGlyph(MessageTileSize, void *, u32, u32, const void *);

EC SECTION(".text.message_rendering.0804E4AC") u32 DrawMessageGlyph(MessageTileSize size, void * pixels, u32 x, u32 y, u32 glyph)
{
    i32 cachedColumn;
    u32 tiles[4][8];
    u32 rowStep;
    u32 * columnAddress;
    u8 * rightPixels;
    u8 * bottomPixels;
    u32 boundsRows;
    u32 width = Font_DecodeGlyph(tiles, glyph);
    i32 bottomRightTile;
    if (width - 1 <= 1)
    {
        u32 column = x >> 3;
        u32 row = y >> 3;
        register u32 columns = size.width;
        u16 rows = size.height;
        bottomRightTile = 3;
        rowStep = 1;
        boundsRows = rows;
        columnAddress = &column;
        cachedColumn = *columnAddress;
        if (*columnAddress < columns && row < boundsRows)
        {
            if (IsMessageGlyphPixelAligned(x) && IsMessageGlyphPixelAligned(y))
            {
                i32 right = 0;
                if (*columnAddress + 1 < columns)
                {
                    register u32 rightValue asm("r1") = 1;
                    asm ("" : "+r" (rightValue));
                    right = rightValue;
                }
                bool bottom = row + rowStep < rows;
                register u32 firstOffset asm("r0") = (columns * row + *columnAddress) * 32;
                register u32 firstBase asm("r2") = (u32) pixels;
                asm ("" : "+r" (firstOffset), "+r" (firstBase));
                u8 * destination = (u8 *) (firstOffset + firstBase);
                CpuFastSet(tiles[0], destination, 8);
                if (bottom)
                {
                    bottomPixels = GetMessageGlyphTilePixels(pixels, size.width, *columnAddress, row + rowStep);
                    CpuFastSet(tiles[2], bottomPixels, 8);
                }
                if (right)
                {
                    register u32 glyphWidth asm("r1") = width;
                    asm ("" : "+r" (glyphWidth));
                    if (glyphWidth > 1)
                    {
                        rightPixels = destination + 32;
                        CpuFastSet(tiles[1], rightPixels, 8);
                        if (bottom)
                        {
                            register u32 product asm("r0") = columns * (row + rowStep);
                            register u32 copyColumn asm("r2") = cachedColumn;
                            asm ("" : "+r" (product), "+r" (copyColumn));
                            register u32 tileIndex asm("r1") = copyColumn + product;
                            asm ("" : "+r" (tileIndex));
                            register u32 byteOffset asm("r0") = tileIndex * 32;
                            register u32 pixelBase asm("r2") = (u32) pixels;
                            asm ("" : "+r" (byteOffset), "+r" (pixelBase));
                            u8 * copyDestination = (u8 *) (byteOffset + pixelBase + 32);
                            column = 8;
                            CpuFastSet(tiles[bottomRightTile], copyDestination, column);
                        }
                    }
                }
            }
            else
            {
                DrawUnalignedMessageGlyph(size, pixels, x, y, tiles);
            }
        }
        return width;
    }
    return 0;
}

EC SECTION(".text.message_rendering.0804E7A0") void FillMessageTiles(MessageTileSize size, void * pixels, u32 color) // 0x0804E7A0
{
    color &= 15;
    color |= color << 4;
    color |= color << 8;
    color |= color << 16;
    u32 width = size.width;
    u32 bytes = size.height * 32;
    bytes *= width;
    u32 fill = color;
    CpuFastSet(&fill, pixels, ((bytes >> 2) & 0x1fffff) | 0x1000000);
}

EC SECTION(".text.message_rendering.0804E8F0") void DrawMessageTileString(MessageTileSize size, void * pixels, u32 x, u32 y, const char * text) // 0x0804E8F0
{
    u32 lineWidth = size.width * 8;
    u32 code = 0;
    u32 byte = *(const u8 *) text;
    while (byte != 0 && x < lineWidth)
    {
        code |= byte;
        switch (DrawMessageGlyph(size, pixels, x, y, code))
        {
        case 1: code = 0; x += 8; break;
        case 2: code = 0; x += 16; break;
        case 0: break;
        default: return;
        }
        text++;
        byte = *(const u8 *) text;
        code <<= 8;
    }
}

EC SECTION(".text.message_rendering.0804E958") void DrawMessageTileStringWithColors(MessageTileSize size, void * pixels, u32 x, u32 y, const char * text, u32 foreground, u32 background) // 0x0804E958
{
    u32 lineWidth = size.width * 8;
    u32 code = 0;
    u32 byte = *(const u8 *) text;
    while (byte != 0 && x < lineWidth)
    {
        code |= byte;
        switch (DrawMessageGlyphWithColors(size, pixels, x, y, code, foreground, background))
        {
        case 1: code = 0; x += 8; break;
        case 2: code = 0; x += 16; break;
        case 0: break;
        default: return;
        }
        text++;
        byte = *(const u8 *) text;
        code <<= 8;
    }
}

EC SECTION(".text.message_rendering.0804E9F4") void FillMessageTilemapRect(u16 * tilemap, u16 firstTile, u32 width, u32 height, u16 palette, u32 stride) // 0x0804E9F4
{
    u16 * row = tilemap;
    for (u32 y = 0; y < height; y++)
    {
        for (u32 x = 0; x < width; x++)
            *tilemap++ = firstTile++ | (palette << 12);
        row += stride;
        tilemap = row;
    }
}

EC SECTION(".text.message_rendering.0804EA58") MessageTilemapRectCommand * InitializeMessageTilemapRectCommand(MessageTilemapRectCommand * command, u16 * tilemap, u16 firstTile, u32 width, u32 height, u16 palette, u32 stride) // 0x0804EA58
{
    command->state = 0;
    command->unknown_04 = 0;
    command->vtable = vtable_unk_080E7868;
    command->tilemap = tilemap;
    command->firstTile = firstTile;
    command->width = width;
    command->height = height;
    command->palette = palette;
    command->stride = stride;
    return command;
}

EC SECTION(".text.message_rendering.0804EA80") void DestroyMessageTilemapRectCommand(MessageTilemapRectCommand * command, u32 flags) // 0x0804EA80
{
    command->vtable = vtable_unk_080E7868;
    TaskNode_Destroy(command, flags);
}

union MessageSpriteTemplate
{
    u64 value;
    u32 words[2];
};

EC SECTION(".text.message_rendering.0804EA94") MessageSpriteTemplate InitializeMessageSpriteAttributes(u32 x, u32 y, u32 tile, u32 palette, u32 priority, u32 size, u32 shape)
{
    MessageSpriteTemplate attributes;
    attributes.value = 0;
    asm ("" : "+m" (attributes));
    register u32 mosaic asm("r4") = 0x1000;
    asm ("" : "+r" (mosaic));
    u32 firstWord = attributes.words[0] | mosaic;
    attributes.words[0] = firstWord;
    u32 wrappedY = (u8) (*(u8 *) &attributes + y);
    u32 positionedY = (firstWord & 0xffffff00) | wrappedY;
    u32 positionXBits = ((positionedY << 7) >> 23) + x;
    positionXBits &= 0x1ff;
    positionXBits <<= 16;
    asm ("" : "+r" (positionXBits));
    u32 positionedX = (positionedY & 0xfe00ffff) | positionXBits;
    u32 secondWord = attributes.words[1];
    u32 tileIndex = ((((secondWord << 22) >> 22) + tile) << 22) >> 22;
    register u32 tileAttributes asm("r3") = 0xfffffc00;
    asm ("" : "+r" (tileAttributes));
    tileAttributes &= secondWord;
    tileAttributes |= tileIndex;
    asm ("" : : "r" (tileAttributes));
    u16 paletteIndex = ((tileAttributes << 16) >> 28) + palette;
    asm ("" : "+r" (paletteIndex));
    u32 paletteBits = (paletteIndex & 15) << 12;
    asm ("" : "+r" (paletteBits));
    register u32 paletteAttributes asm("r4") = (tileAttributes & 0xffff0fff) | paletteBits;
    asm ("" : : "r" (paletteAttributes));
    u16 priorityIndex = ((paletteAttributes << 20) >> 30) + priority;
    asm ("" : "+r" (priorityIndex));
    u32 priorityBits = (priorityIndex & 3) << 10;
    asm ("" : "+r" (priorityBits));
    attributes.words[1] = (paletteAttributes & 0xfffff3ff) | priorityBits;
    u32 shapeIndex = ((positionedX << 16) >> 30) + shape;
    u32 shapeBits = (shapeIndex & 3) << 14;
    asm ("" : "+r" (shapeBits));
    register u32 shapeAttributes asm("r3") = 0xffff3fff;
    asm ("" : "+r" (shapeAttributes));
    shapeAttributes &= positionedX;
    shapeAttributes |= shapeBits;
    asm ("" : : "r" (shapeAttributes));
    register u32 sizeIndex asm("r2") = (shapeAttributes >> 30) + size;
    sizeIndex <<= 30;
    asm ("" : "+r" (sizeIndex));
    attributes.words[0] = (shapeAttributes & 0x3fffffff) | sizeIndex;
    return attributes;
}

EC SECTION(".text.message_rendering.0804EDA0") void DestroyLargeMessageNumberCommand(MessageNumberCommand * command, u32 flags) // 0x0804EDA0
{
    command->vtable = vtable_unk_080E7858;
    TaskNode_Destroy(command, flags);
}

EC SECTION(".text.message_rendering.0804EE1C") void DestroyTallMessageNumberCommand(MessageNumberCommand * command, u32 flags) // 0x0804EE1C
{
    command->vtable = vtable_unk_080E7848;
    TaskNode_Destroy(command, flags);
}

EC SECTION(".text.message_rendering.0804EE88") void DestroySmallMessageNumberCommand(MessageNumberCommand * command, u32 flags) // 0x0804EE88
{
    command->vtable = vtable_unk_080E7838;
    TaskNode_Destroy(command, flags);
}

EC SECTION(".text.message_rendering.0804ED28") void DrawLargeMessageNumber(u32 value, u16 * tilemap, u32 firstTileArg, u32 paletteArg, u32 stride) // 0x0804ED28
{
    u16 firstTile = firstTileArg;
    u16 palette = paletteArg;
    u16 * destination = tilemap;
    u32 paletteBits = palette << 12;
    do
    {
        u32 quotient = value / 10;
        u32 tile = firstTile + (value - quotient * 10) * 4;
        destination[0] = (tile + 1) | paletteBits;
        destination[-1] = paletteBits | tile;
        destination[stride] = (tile + 3) | paletteBits;
        destination[stride - 1] = (tile + 2) | paletteBits;
        value = quotient;
        destination -= 2;
    } while (value != 0);
}

EC SECTION(".text.message_rendering.0804EDB4") void DrawTallMessageNumber(u32 value, u16 * tilemap, u32 firstTileArg, u32 paletteArg, u32 stride) // 0x0804EDB4
{
    u16 firstTile = firstTileArg;
    u16 palette = paletteArg;
    u16 * destination = tilemap;
    u32 paletteBits = palette << 12;
    do
    {
        u32 quotient = value / 10;
        u32 tile = firstTile + (value - quotient * 10) * 2;
        destination[0] = paletteBits | tile;
        destination[stride] = (tile + 1) | paletteBits;
        value = quotient;
        destination -= 1;
    } while (value != 0);
}

EC SECTION(".text.message_rendering.0804EE30") void DrawSmallMessageNumber(u32 value, u16 * tilemap, u32 firstTileArg, u32 paletteArg, u32 stride) // 0x0804EE30
{
    u16 firstTile = firstTileArg;
    u16 palette = paletteArg;
    u16 * destination = tilemap;
    u32 paletteBits = palette << 12;
    do
    {
        u32 quotient = value / 10;
        u32 tile = firstTile + (value - quotient * 10) * 1;
        destination[0] = paletteBits | tile;
        value = quotient;
        destination -= 1;
    } while (value != 0);
}

EC SECTION(".text.message_rendering.0804EE64") MessageNumberCommand * InitializeSmallMessageNumberCommand(MessageNumberCommand * command, u32 value, u16 * tilemap, u16 firstTile, u16 palette, u32 stride) // 0x0804EE64
{
    command->state = 0;
    command->unknown_04 = 0;
    command->vtable = vtable_unk_080E7838;
    command->value = value;
    command->tilemap = tilemap;
    command->firstTile = firstTile;
    command->palette = palette;
    command->stride = stride;
    return command;
}

EC SECTION(".text.message_rendering.0804EE9C") u32 RunSmallMessageNumberCommand(MessageNumberCommand * command) // 0x0804EE9C
{
    DrawSmallMessageNumber(command->value, command->tilemap, command->firstTile, command->palette, command->stride);
    return 0;
}

EC SECTION(".text.message_rendering.0804EEBC") u32 RunTallMessageNumberCommand(MessageNumberCommand * command) // 0x0804EEBC
{
    DrawTallMessageNumber(command->value, command->tilemap, command->firstTile, command->palette, command->stride);
    return 0;
}

EC SECTION(".text.message_rendering.0804EEDC") u32 RunLargeMessageNumberCommand(MessageNumberCommand * command) // 0x0804EEDC
{
    DrawLargeMessageNumber(command->value, command->tilemap, command->firstTile, command->palette, command->stride);
    return 0;
}

EC SECTION(".text.message_rendering.0804EEFC") u32 RunMessageTilemapRectCommand(MessageTilemapRectCommand * command) // 0x0804EEFC
{
    FillMessageTilemapRect(command->tilemap, command->firstTile, command->width, command->height, command->palette, command->stride);
    return 0;
}

EC SECTION(".text.message_rendering.0804F15C") u8 IsMessageTextCursorCleared(MessageTextCursor * cursor) // 0x0804F15C
{
    return cursor->needsClear;
}

EC SECTION(".text.message_rendering.0804F174") bool AllowMessageTextAdvance(MessageTextAdvanceGate * gate) // 0x0804F174
{
    return true;
}

EC SECTION(".text.message_window.08050CC0") MessageWindow * CreateMessageWindow(MessageWindow * window, u32 background, u32 tiles, u32 palette, u32 style, void * graphics, void * font) // 0x08050CC0
{
    MessageWindowState * state = (MessageWindowState *) operator new(0x554);
    window->state = InitializeMessageWindowState(state, background, tiles, palette, style, graphics, font);
    return window;
}

EC SECTION(".text.message_rendering.0804E9C8") u32 DrawUnalignedMessageGlyph(MessageTileSize, void *, u32, u32, const void *)
{
    return 0;
}

EC SECTION(".text.message_rendering.0804E9CC") u32 DrawUnalignedMessageGlyphWithColors(MessageTileSize, void *, u32, u32, const void *, u32, u32)
{
    return 0;
}

EC SECTION(".text.message_rendering.0804F160") bool IsMessageTextAdvanceEnabled(MessageTextAdvanceGate * gate)
{
    return gate->IsEnabled();
}

EC SECTION(".text.message_rendering.0804F178") bool ShouldMessageTextAdvance(MessageTextAdvanceGate * gate)
{
    return gate->ready && gate->IsEnabled();
}

EC SECTION(".text.message_rendering.0804E9D0") void CopyMessageTiles(MessageTileSize size, void * destination, const void * source)
{
    CpuFastSet(source, destination, ((size.width * size.height * 32u) >> 2) & 0x1fffff);
}

EC SECTION(".text.message_rendering.0804EC84") void FormatMessageInteger(i32 value, char * output, u32 width)
{
    char digits[12];
    u32 negative = (u32) value >> 31;
    u32 count = 0;
    i32 number = value;
    if (number < 0) number = (i32) (0 - (u32) number);
    u32 next = 1;
    for (;;)
    {
        digits[count] = number % 10 + '0';
        count = next;
        number /= 10;
        if (number > 0)
        {
            register u32 nextCount asm("r0") = count + 1;
            asm ("" : "+r" (nextCount));
            next = nextCount;
            if (next <= 10) continue;
        }
        break;
    }
    if (width != 0)
    {
        if (width < count) count = width;
        else while (width > count) digits[count++] = ' ';
    }
    if (negative) digits[count++] = '-';
    --count;
    while (count != (u32) -1)
    {
        *output++ = digits[count];
        --count;
    }
    *output = 0;
}

EC SECTION(".text.message_rendering.0804ED7C") MessageNumberCommand * InitializeLargeMessageNumberCommand(MessageNumberCommand * command, u32 value, u16 * tilemap, u16 firstTile, u16 palette, u32 stride)
{
    command->state = 0;
    command->unknown_04 = 0;
    command->vtable = vtable_unk_080E7858;
    command->value = value;
    command->tilemap = tilemap;
    command->firstTile = firstTile;
    command->palette = palette;
    command->stride = stride;
    return command;
}

EC SECTION(".text.message_rendering.0804EDF8") MessageNumberCommand * InitializeTallMessageNumberCommand(MessageNumberCommand * command, u32 value, u16 * tilemap, u16 firstTile, u16 palette, u32 stride)
{
    command->state = 0;
    command->unknown_04 = 0;
    command->vtable = vtable_unk_080E7848;
    command->value = value;
    command->tilemap = tilemap;
    command->firstTile = firstTile;
    command->palette = palette;
    command->stride = stride;
    return command;
}

inline u32 PrintMessageCursorTile(MessageGlyphTile * tile, u32 inputColumn, u32 glyph)
{
    register u32 column = inputColumn;
    switch (column)
    {
    case 0: case 1: case 2: case 3:
    {
        void * buffer = tile->tileBuffer;
        u32 x = (column & 3) * 8;
        u32 width = DrawMessageGlyph(MessageTileSize(4, 2), (u8 *) buffer + 4, x, 0, glyph);
        if (width - 1 <= 1) tile->dirty = tile->allocation[1] != 0;
        return width;
    }
    }
    return 0;
}

EC SECTION(".text.message_rendering.0804EFAC") u32 PrintMessageCursorGlyph(MessageTextCursor * cursor, u32 glyph)
{
    u32 column = cursor->column;
    i32 row = cursor->row + cursor->firstRow;
    if (row > 2) row -= 3;
    MessageGlyphTile * line = *((MessageGlyphTile **) ((u8 *) cursor + row * 4) + 2);
    MessageGlyphTile * tile = line + (column >> 2);
    register u32 tileColumn asm("r2") = column & 3;
    u32 width = PrintMessageCursorTile(tile, tileColumn, glyph);
    if (width == 0) return 0;
    if (width > 2) return 0;
    u32 nextColumn = column + width;
    if (nextColumn > 27) nextColumn %= 28;
    cursor->column = nextColumn;
    if (glyph != 0x20 && glyph != 0x8140) cursor->printedNonSpace = 1;
    cursor->changed = 1;
    return 1;
}

EC SECTION(".text.message_rendering.0804F058") void ResetMessageTextColumn(MessageTextCursor * cursor)
{
    cursor->column = 0;
}

EC SECTION(".text.message_rendering.0804EF20") bool RunMessageTileCopyCommand(MessageTileCopyCommand * command)
{
    u32 * source = command->source;
    u32 * destination = command->destination;
    if (command->masked)
    {
        u32 * end = destination + command->tileCount * 8;
        u32 alternate = command->alternate ^ 1;
        command->alternate = alternate;
        u32 mask = 0x0f0f0f0f << (alternate * 4);
        u32 inverse = ~mask;
        do
        {
            *destination++ = *source++ & mask;
            *destination++ = *source++ & inverse;
            *destination++ = *source++ & mask;
            *destination++ = *source++ & inverse;
            *destination++ = *source++ & mask;
            *destination++ = *source++ & inverse;
            *destination++ = *source++ & mask;
            *destination++ = *source++ & inverse;
        } while (destination != end);
        return true;
    }
    CpuFastSet(source, destination, command->tileCount * 8);
    return false;
}

inline void FillMessageGraphicsMap(void * destination, u32 count, u32 pattern, u32 & fill)
{
    fill = pattern;
    CpuFastSet(&fill, destination, count | 0x1000000);
}

inline void LoadMessageFramePalette(u32 bank)
{
    CpuFastSet(gUnk_080F9F78, (void *) (0x5000000 + bank * 32), 8);
}

EC SECTION(".text.message_rendering.0804F19C") u32 LoadMessageWindowGraphics(MessageWindowGraphics * graphics)
{
    MessageWindowGraphicsScratch scratch;
    u16 tile = ((graphics->flags.firstTile + 3) & 0x3ff) | (graphics->flags.palette << 12);
    u32 pattern = tile | (tile << 16);
    FillMessageGraphicsMap((void *) (0x6000000 + graphics->flags.screenBase * 0x800), 0xa0, pattern, scratch.fill);
    DrawMessageFrame((u16 *) (0x6000000 + graphics->flags.screenBase * 0x800), 16, 0, 14, 3, graphics->flags.firstTile, graphics->flags.palette);
    DrawMessageFrame((u16 *) (0x6000000 + graphics->flags.screenBase * 0x800), 0, 3, 30, 7, graphics->flags.firstTile, graphics->flags.palette);
    LoadMessageFramePalette(graphics->flags.palette);
    register MessagePortraitResources * resources asm("r4") = &scratch.resources;
    func_0805E6CC(resources, gUnk_08728208);
    func_0805E790(&scratch.frame, resources, 0);
    CpuFastSet(scratch.frame.palette, (void *) (0x5000200 + graphics->flags.spritePalette * 32), 8);
    scratch.resources.vtable = (const u32 *) vtable_unk_080E5A28;
    return 0;
}

EC SECTION(".text.message_window.08050E98") u32 ClearMessageWindowButtonMask(MessageWindow * window, u32 mask)
{
    MessageWindowState * state = window->state;
    u32 previous = state->inputFlags.buttons;
    state->inputFlags.buttons = previous & ~mask;
    return previous;
}

EC SECTION(".text.message_window.08050EBC") u32 SetMessageWindowButtonMask(MessageWindow * window, u32 mask)
{
    u32 previous = window->state->inputFlags.buttons;
    window->state->inputFlags.buttons = mask | previous;
    return previous;
}

inline void ClearMessageGlyphTile(MessageGlyphTile * tile)
{
    void * buffer = tile->tileBuffer;
    FillMessageTiles(MessageTileSize(4, 2), (u8 *) buffer + 4, 0);
    tile->dirty = tile->allocation[1] != 0;
}

inline void ClearMessageGlyphRow(MessageGlyphTile * tiles)
{
    for (i32 column = 0; column <= 6; ++column)
        ClearMessageGlyphTile(tiles + column);
}

EC SECTION(".text.message_rendering.0804F060") void AdvanceMessageTextLine(MessageTextCursor * cursor)
{
    if (cursor->row <= 1)
    {
        ++cursor->row;
        return;
    }
    ++cursor->firstRow;
    if (cursor->firstRow > 2) cursor->firstRow = 0;
    i32 physicalRow = cursor->firstRow + 2;
    if (physicalRow > 2) physicalRow = cursor->firstRow - 1;
    ClearMessageGlyphRow(*((MessageGlyphTile **) ((u8 *) cursor + physicalRow * 4) + 2));
    cursor->needsClear = 1;
    cursor->changed = 1;
}

inline bool IsMessagePixelAligned(u32 value) { return (value & 7) == 0; }

inline u32 ExpandMessagePixelColor(u32 color)
{
    color &= 15;
    color |= color << 4;
    color |= color << 8;
    color |= color << 16;
    return color;
}

EC SECTION(".text.message_rendering.0804E7DC") void FillMessagePixelRect(MessageTileSize size, void * pixels, u32 x, u32 y, u32 width, u32 height, u32 color)
{
    register u32 pattern = ExpandMessagePixelColor(color);
    u32 fill;
    u32 columns = size.width;
    u32 rows = size.height;
    u32 pixelWidth = columns * 8;
    u32 pixelHeight = rows * 8;
    i32 columnBytes;
    if (x == 0 && y == 0 && width >= pixelWidth && height >= pixelHeight)
    {
        columnBytes = rows * 32;
        u32 bufferBytes = columns * columnBytes;
        fill = pattern;
        CpuFastSet(&fill, pixels, ((bufferBytes >> 2) & 0x1fffff) | 0x1000000);
        return;
    }
    if (x < columns && y < rows)
    {
        if (x + width >= pixelWidth)
        {
            // matches original codegen
            do { width = pixelWidth - x; } while (0);
        }
        if (y + height >= pixelHeight) height = pixelHeight - y;
        if (IsMessagePixelAligned(x) && IsMessagePixelAligned(y) && IsMessagePixelAligned(width) && IsMessagePixelAligned(height))
        {
            u32 count = height >> 3;
            u8 * destination = (u8 *) pixels + (((y >> 3) * columns + (x >> 3)) * 32);
            u32 stride = columns * 32;
            u32 words = (((width >> 3) * 32) >> 2) & 0x1fffff;
            do
            {
                fill = pattern;
                CpuFastSet(&fill, destination, words | 0x1000000);
                destination += stride;
            } while (--count);
        }
    }
}

EC SECTION(".text.festival_results.08051320") void DrawMessageFrame(u16 * inputTilemap, u32 inputX, u32 inputY, u32 inputWidth, volatile u32 height, u32 tile, u32 palette)
{
    struct BorderScratch
    {
        u32 startOffset, bottomRight, endX;
    };
    volatile BorderScratch saved;
    register u16 * tilemap asm("r10") = inputTilemap;
    register u32 x asm("r6") = inputX;
    u32 y = inputY;
    register u32 width asm("r12") = inputWidth;
    asm ("" : "+r" (tilemap), "+r" (x), "+r" (y), "+r" (width));
    x &= 31;
    if (x + inputWidth > 32) width = 32 - x;
    y &= 31;
    register u32 availableHeight asm("r1") = height;
    asm ("" : "+r" (availableHeight));
    register u32 bottomY asm("r0") = y + availableHeight;
    asm ("" : "+r" (bottomY));
    if (bottomY > 32) height = 32 - y;
    register u32 mask asm("r2") = 0x3ff;
    asm ("" : "+r" (mask));
    register u32 filter asm("r1") = mask;
    asm ("" : "+r" (filter));
    register u32 tileValue asm("r0") = tile;
    asm ("" : "+r" (tileValue));
    register u32 base asm("r4") = tileValue;
    asm ("" : "+r" (base));
    base &= filter;
    register u32 paletteValue asm("r0") = palette << 12;
    asm ("" : "+r" (paletteValue));
    mask = 0xf000;
    asm ("" : "+r" (mask));
    filter = mask;
    asm ("" : "+r" (filter));
    base |= paletteValue & filter;
    register u32 rowOffset asm("r0") = y * 64;
    asm ("" : "+r" (rowOffset));
    register u8 * topMapBase asm("r1") = (u8 *) tilemap;
    asm ("" : "+r" (topMapBase));
    register u16 * row asm("r5") = (u16 *) (topMapBase + rowOffset);
    asm ("" : "+r" (row));
    register u32 topMiddle asm("r8") = (u16) (base + 1);
    asm ("" : "+r" (topMiddle));
    register u32 topRight asm("r9") = (u16) (base + 4);
    asm ("" : "+r" (topRight));
    register u32 startOffset asm("r2") = x * 2;
    asm ("" : "+r" (startOffset));
    register u16 * column asm("r3") = (u16 *) ((u8 *) row + startOffset);
    asm ("" : "+r" (column));
    *column++ = base;
    register u32 endX asm("r1") = x + width;
    asm ("" : "+r" (endX));
    register u16 * right asm("r0") = (u16 *) ((u8 *) row + (endX * 2 - 2));
    asm ("" : "+r" (right));
    saved.endX = endX;
    y += height;
    saved.startOffset = startOffset;
    do
    {
        register u32 topTile asm("r2") = topMiddle;
        asm ("" : "+r" (topTile));
        *column++ = topTile;
    } while (column != right);
    register u32 topRightTile asm("r0") = topRight;
    asm ("" : "+r" (topRightTile));
    *column = topRightTile;
    row += 32;
    register u32 middleLeft asm("r9") = (u16) (base + 2);
    asm ("" : "+r" (middleLeft));
    register u32 middleValue asm("r0") = (base + 3) << 16;
    asm ("" : "+r" (middleValue));
    register u32 middle asm("r6") = middleValue >> 16;
    asm ("" : "+r" (middle));
    register u32 middleRight asm("r8") = (u16) (base + 8);
    asm ("" : "+r" (middleRight));
    register u32 bottomOffset asm("r0") = y * 64 - 64;
    asm ("" : "+r" (bottomOffset));
    register u8 * bottomMapBase asm("r1") = (u8 *) tilemap;
    asm ("" : "+r" (bottomMapBase));
    register u16 * bottom asm("r2") = (u16 *) (bottomMapBase + bottomOffset);
    asm ("" : "+r" (bottom));
    register u32 bottomLeftValue asm("r0") = base + 5;
    asm ("" : "+r" (bottomLeftValue));
    register u32 bottomLeft asm("r12") = bottomLeftValue;
    asm ("" : "+r" (bottomLeft));
    register u32 bottomMiddleValue asm("r1") = base + 7;
    asm ("" : "+r" (bottomMiddleValue));
    register u32 bottomMiddle asm("r10") = bottomMiddleValue;
    asm ("" : "+r" (bottomMiddle));
    saved.bottomRight = base + 6;
    u32 leftOffset = saved.startOffset;
    asm ("" : "+r" (leftOffset));
    register u32 lastColumn asm("r1") = saved.endX;
    asm ("" : "+r" (lastColumn));
    register u32 lastColumnOffset asm("r0") = lastColumn * 2;
    asm ("" : "+r" (lastColumnOffset));
    register u32 endOffset asm("r4") = lastColumnOffset - 2;
    asm ("" : "+r" (endOffset));
    register u16 * next asm("r3");
    do
    {
        register u16 * cursor asm("r0") = (u16 *) ((u8 *) row + leftOffset);
        asm ("" : "+r" (cursor));
        register u32 firstTile asm("r1") = middleLeft;
        asm ("" : "+r" (firstTile));
        *cursor++ = firstTile;
        register u16 * edge asm("r1") = (u16 *) ((u8 *) row + endOffset);
        asm ("" : "+r" (edge));
        next = row + 32;
        asm ("" : "+r" (next));
        do
        {
            *cursor++ = middle;
        } while (cursor != edge);
        *cursor = middleRight;
        row = next;
    } while (next != bottom);
    register u32 finalMiddleValue asm("r2") = bottomMiddle;
    asm ("" : "+r" (finalMiddleValue));
    register u32 finalMiddleBits asm("r0") = finalMiddleValue << 16;
    asm ("" : "+r" (finalMiddleBits));
    register u32 lastMiddle asm("r4") = finalMiddleBits >> 16;
    asm ("" : "+r" (lastMiddle));
    register u32 finalRightValue asm("r1") = saved.bottomRight;
    asm ("" : "+r" (finalRightValue));
    register u32 finalRightBits asm("r0") = finalRightValue << 16;
    asm ("" : "+r" (finalRightBits));
    register u32 lastRight asm("r5") = finalRightBits >> 16;
    asm ("" : "+r" (lastRight));
    register u32 finalOffset asm("r0") = saved.startOffset;
    asm ("" : "+r" (finalOffset));
    register u16 * cursor asm("r2") = (u16 *) ((u8 *) next + finalOffset);
    asm ("" : "+r" (cursor));
    register u32 finalLeft asm("r1") = bottomLeft;
    asm ("" : "+r" (finalLeft));
    *cursor++ = finalLeft;
    register u32 finalEndX asm("r1") = saved.endX;
    asm ("" : "+r" (finalEndX));
    register u16 * edge asm("r0") = (u16 *) ((u8 *) next + (finalEndX * 2 - 2));
    asm ("" : "+r" (edge));
    do
    {
        *cursor++ = lastMiddle;
    } while (cursor != edge);
    *cursor = lastRight;
}

#if defined(NONMATCHING) && NONMATCHING != 0

inline void RecolorMessageGlyphTile(const u32 * source, u32 * destination, u32 foreground, u32 colorDifference)
{
    u32 foregroundPattern = foreground & 15;
    foregroundPattern |= foregroundPattern << 4;
    foregroundPattern |= foregroundPattern << 8;
    foregroundPattern |= foregroundPattern << 16;
    for (u32 scanline = 0; scanline < 8; ++scanline)
    {
        u32 packedPixels = source[scanline];
        // Expand the bit planes into 4bpp colors; the high plane adds an edge shade.
        u32 lowPlane = packedPixels & 0x11111111;
        u32 highPlane = (packedPixels >> 1) & 0x11111111;
        destination[scanline] = foregroundPattern + (lowPlane | highPlane) * colorDifference + highPlane;
    }
}

EC SECTION(".text.message_rendering.0804E5AC") u32 DrawMessageGlyphWithColors(MessageTileSize size, void * pixels, u32 x, u32 y, u32 glyph, u32 foreground, u32 background)
{
    u32 decodedTiles[4][8];
    u32 width = Font_DecodeGlyph(decodedTiles, glyph);
    if (width - 1 > 1) return 0;

    u32 column = x >> 3;
    u32 row = y >> 3;
    if (column >= size.width || row >= size.height) return width;

    if (!IsMessageGlyphPixelAligned(x) || !IsMessageGlyphPixelAligned(y))
    {
        DrawUnalignedMessageGlyphWithColors(size, pixels, x, y, decodedTiles, foreground, background);
        return width;
    }

    u32 colorDifference = background - foreground;
    RecolorMessageGlyphTile(decodedTiles[0], (u32 *) GetMessageGlyphTilePixels(pixels, size.width, column, row), foreground, colorDifference);
    if (row + 1 < size.height)
        RecolorMessageGlyphTile(decodedTiles[2], (u32 *) GetMessageGlyphTilePixels(pixels, size.width, column, row + 1), foreground, colorDifference);
    if (column + 1 < size.width && width > 1)
    {
        RecolorMessageGlyphTile(decodedTiles[1], (u32 *) GetMessageGlyphTilePixels(pixels, size.width, column + 1, row), foreground, colorDifference);
        if (row + 1 < size.height)
            RecolorMessageGlyphTile(decodedTiles[3], (u32 *) GetMessageGlyphTilePixels(pixels, size.width, column + 1, row + 1), foreground, colorDifference);
    }
    return width;
}

struct MessageWindowTaskNode
{
    void * previous;
    void * next;
    void * vtable;
};

struct MessageWindowTaskList
{
    MessageWindowTaskNode node;
    MessageWindowTaskNode * first;
    MessageWindowTaskNode sentinel;
    void * tail;
};

struct MessageWindowCallbackTask
{
    MessageWindowTaskNode node;
    void * data;
};

struct MessageWindowGlyphPixels
{
    u32 fontPalette;
    u8 pixels[0x100];
};

EC void * ResourcePool_Acquire(void *, void *);
EC void * TilePool_Acquire(void *, void *, u32);
EC void * TileHeapOwner_Initialize(void *);
EC u32 TileHandle_Retain(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC void ResetMessageScript(void *);
EC void func_0805E824(void *, void *, u32, u32);
EC u8 gTaskListVtable[], vtable_unk_080E5BD8[], vtable_unk_080E7898[];
EC u8 vtable_unk_080E78C0[], vtable_unk_080E7888[], vtable_unk_080E78E0[], vtable_unk_080E7878[];
EC const u8 gUnk_0872937C[], gUnk_08728320[];
EC u32 gUnk_080F9F70, gUnk_080F9F74;

struct MessageWindowTileOwner
{
    u32 heap;
    u32 handle;

    MessageWindowTileOwner()
    {
        TileHeapOwner_Initialize(this);
        handle = 0;
    }
    MessageWindowTileOwner(void * pool, u32 order)
    {
        TilePool_Acquire(this, pool, order);
    }
    ~MessageWindowTileOwner()
    {
        TileHandle_Release(this, handle);
        TileHeapOwner_Destroy(this, 2);
    }
    MessageWindowTileOwner & operator=(const MessageWindowTileOwner & source)
    {
        if (this != &source)
        {
            TileHandle_Release(this, handle);
            handle = TileHandle_Retain(this, source.handle);
        }
        return *this;
    }
};

struct MessageWindowGlyphStorage
{
    SmartPtr<MessageWindowGlyphPixels> buffer;
    MessageWindowTileOwner tiles;
    u8 dirty;
    u8 padding[3];

    MessageWindowGlyphStorage() : buffer(new MessageWindowGlyphPixels), dirty(0) {}
};

struct MessageWindowGlyphRow
{
    MessageWindowGlyphStorage tiles[7];
};

struct MessageWindowGraphicsCopyTask
{
    MessageWindowTaskNode node;
    void * source;
    void * destination;
    u16 tileCount : 14;
    u16 alternate : 1;
    u16 masked : 1;
};

struct MessageWindowGraphicsDrawTask
{
    MessageWindowTaskNode node;
    u32 screenBase : 5;
    u32 firstTile : 10;
    u32 palette : 4;
    u32 fontPalette : 4;
    u32 reserved : 9;
};

typedef char MessageWindowGlyphRowSizeCheck[sizeof(MessageWindowGlyphRow) == 0x70 ? 1 : -1];
typedef char MessageWindowGlyphPixelsSizeCheck[sizeof(MessageWindowGlyphPixels) == 0x104 ? 1 : -1];

inline void InitializeMessageWindowTaskNode(MessageWindowTaskNode * node, void * vtable)
{
    node->previous = 0;
    node->next = 0;
    node->vtable = vtable;
}

EC SECTION(".text.message_window.0804F288") MessageWindowState * InitializeMessageWindowState(MessageWindowState * window, u32 layer, u32 screenBase, u32 palette, u32 style, void * tilePool, void * palettePool)
{
    u32 firstTile = ((screenBase & 7) << 6) + 20;
    window->background = (window->background & 0xff800000) | (layer & 3) | ((screenBase & 31) << 2)
        | (((screenBase >> 3) & 3) << 7) | (firstTile << 9) | ((palette & 15) << 19);
    window->style = style;
    window->phase = 0;
    window->animationFrame = 0;
    window->instantText = 1;
    void * paletteOwner = (u8 *) window + 0x10;
    ResourcePool_Acquire(paletteOwner, palettePool);
    TilePool_Acquire((u8 *) window + 0x18, tilePool, 2);

    MessageWindowTaskList * tasks = (MessageWindowTaskList *) ((u8 *) window + 0x20);
    InitializeMessageWindowTaskNode(&tasks->node, gTaskListVtable);
    tasks->first = &tasks->sentinel;
    InitializeMessageWindowTaskNode(&tasks->sentinel, vtable_unk_080E5BD8);
    tasks->sentinel.previous = &tasks->first;
    tasks->sentinel.next = &tasks->sentinel;
    tasks->tail = 0;
    MessageWindowCallbackTask * transferTask = (MessageWindowCallbackTask *) ((u8 *) window + 0xc0);
    InitializeMessageWindowTaskNode(&transferTask->node, vtable_unk_080E7898);
    transferTask->data = &tasks->tail;

    MessageTextCursor * cursor = &window->textCursor;
    cursor->vtable = vtable_unk_080E78C0;
    cursor->fontPalette = paletteOwner;
    for (u32 row = 0; row < 3; ++row) cursor->rows[row] = 0;
    cursor->column = 0;
    cursor->row = 0;
    cursor->firstRow = 0;
    cursor->needsClear = 0;
    cursor->changed = 0;
    cursor->printedNonSpace = 0;
    for (u32 row = 0; row < 3; ++row)
    {
        MessageWindowGlyphRow * allocatedRow = new MessageWindowGlyphRow;
        MessageWindowGlyphRow * oldRow = (MessageWindowGlyphRow *) cursor->rows[row];
        if (allocatedRow != oldRow) delete oldRow;
        cursor->rows[row] = (MessageGlyphTile *) allocatedRow;
        for (u32 column = 0; column < 7; ++column)
        {
            MessageWindowGlyphStorage * glyph = &((MessageWindowGlyphRow *) cursor->rows[row])->tiles[column];
            {
                MessageWindowTileOwner allocatedTiles(tilePool, 3);
                glyph->tiles = allocatedTiles;
            }
            bool valid = glyph->tiles.handle != 0;
            if (valid)
                FillMessageTiles(MessageTileSize(4, 2), glyph->buffer->pixels, 0);
            glyph->dirty = valid;
        }
    }
    cursor->changed = 1;
    ResetMessageScript(window->textParser);
    MessageWindowCallbackTask * completionTask = (MessageWindowCallbackTask *) ((u8 *) window + 0x120);
    InitializeMessageWindowTaskNode(&completionTask->node, vtable_unk_080E7888);
    completionTask->data = cursor;

    u32 characterBase = (window->background >> 7) & 3;
    firstTile = (window->background >> 9) & 1023;
    MessageWindowGraphicsCopyTask * copyTask = (MessageWindowGraphicsCopyTask *) ((u8 *) window + 0x130);
    InitializeMessageWindowTaskNode(&copyTask->node, vtable_unk_080E78E0);
    copyTask->source = (void *) gUnk_080F9F70;
    copyTask->destination = (void *) (0x06000000 + (characterBase << 14) + (firstTile << 5));
    copyTask->tileCount = gUnk_080F9F74 >> 5;
    copyTask->alternate = 0;
    copyTask->masked = style == 1;
    u32 mapBase = (window->background >> 2) & 31;
    firstTile = (window->background >> 9) & 1023;
    u32 textPalette = (window->background >> 19) & 15;
    u32 fontPalette = ResourceHandle_GetIndex(paletteOwner, ((u32 *) paletteOwner)[1]);
    MessageWindowGraphicsDrawTask * drawTask = (MessageWindowGraphicsDrawTask *) ((u8 *) window + 0x148);
    InitializeMessageWindowTaskNode(&drawTask->node, vtable_unk_080E7878);
    drawTask->screenBase = mapBase;
    drawTask->firstTile = firstTile;
    drawTask->palette = textPalette;
    drawTask->fontPalette = fontPalette;
    window->selection = 0;
    func_0805E6CC((MessagePortraitResources *) ((u8 *) window + 0x160), gUnk_08728208);
    void * portraitAnimation = (u8 *) window + 0x190;
    func_0805E6CC((MessagePortraitResources *) portraitAnimation, gUnk_0872937C);
    func_0805E824((u8 *) window + 0x1c0, portraitAnimation, 0, 0x100);
    TilePool_Acquire((u8 *) window + 0x1d4, tilePool, 7);
    window->portraitFlags.visible = 0;
    window->portraitFlags.dirty = 0;
    CreateMessagePortraitClips((MessagePortraitClips *) ((u8 *) window + 0x1e4));
    ResourcePool_Acquire((u8 *) window + 0x1e8, palettePool);
    window->speakerNameFlags.visible = 0;
    window->speakerNameFlags.dirty = 0;
    window->indicatorVisible = 0;
    void * indicatorAnimation = (u8 *) window + 0x504;
    func_0805E6CC((MessagePortraitResources *) indicatorAnimation, gUnk_08728320);
    func_0805E824((u8 *) window + 0x534, indicatorAnimation, 0, 0x100);
    ResourcePool_Acquire((u8 *) window + 0x548, palettePool);
    window->inputFlags.buttons = 0x3f;
    return window;
}

#else

EC SECTION(".text.message_rendering.0804E5AC") u32 NAKED DrawMessageGlyphWithColors(MessageTileSize, void *, u32, u32, u32, u32, u32)
{
    asm_unified(
        "	push {r4, r5, r6, r7, lr}\n"
        "	mov r7, sl\n"
        "	mov r6, sb\n"
        "	mov r5, r8\n"
        "	push {r5, r6, r7}\n"
        "	sub sp, #0xa0\n"
        "	adds r4, r0, #0\n"
        "	mov sl, r1\n"
        "	adds r5, r2, #0\n"
        "	adds r6, r3, #0\n"
        "	ldr r1, [sp, #0xc0]\n"
        "	add r0, sp, #0xc\n"
        "	bl Font_DecodeGlyph\n"
        "	str r0, [sp, #0x8c]\n"
        "	subs r0, #1\n"
        "	cmp r0, #1\n"
        "	bls .L0804E5D2\n"
        "	b .L0804E78C\n"
        ".L0804E5D2:\n"
        "	lsrs r0, r5, #3\n"
        "	mov ip, r0\n"
        "	lsrs r3, r6, #3\n"
        "	lsls r0, r4, #0x10\n"
        "	lsrs r0, r0, #0x10\n"
        "	mov r8, r0\n"
        "	lsrs r0, r4, #0x10\n"
        "	adds r7, r0, #0\n"
        "	cmp ip, r8\n"
        "	blo .L0804E5E8\n"
        "	b .L0804E788\n"
        ".L0804E5E8:\n"
        "	cmp r3, r0\n"
        "	blo .L0804E5EE\n"
        "	b .L0804E788\n"
        ".L0804E5EE:\n"
        "	movs r1, #0\n"
        "	movs r2, #7\n"
        "	adds r0, r5, #0\n"
        "	ands r0, r2\n"
        "	cmp r0, #0\n"
        "	bne .L0804E5FC\n"
        "	movs r1, #1\n"
        ".L0804E5FC:\n"
        "	cmp r1, #0\n"
        "	bne .L0804E602\n"
        "	b .L0804E770\n"
        ".L0804E602:\n"
        "	movs r1, #0\n"
        "	adds r0, r6, #0\n"
        "	ands r0, r2\n"
        "	cmp r0, #0\n"
        "	bne .L0804E60E\n"
        "	movs r1, #1\n"
        ".L0804E60E:\n"
        "	cmp r1, #0\n"
        "	bne .L0804E614\n"
        "	b .L0804E770\n"
        ".L0804E614:\n"
        "	movs r1, #0\n"
        "	mov r0, ip\n"
        "	adds r0, #1\n"
        "	cmp r0, r8\n"
        "	bhs .L0804E620\n"
        "	movs r1, #1\n"
        ".L0804E620:\n"
        "	str r1, [sp, #0x90]\n"
        "	movs r0, #0\n"
        "	adds r1, r3, #1\n"
        "	str r1, [sp, #0x98]\n"
        "	cmp r1, r7\n"
        "	bhs .L0804E62E\n"
        "	movs r0, #1\n"
        ".L0804E62E:\n"
        "	str r0, [sp, #0x94]\n"
        "	mov r0, r8\n"
        "	muls r0, r3, r0\n"
        "	adds r3, r0, #0\n"
        "	mov r1, ip\n"
        "	adds r2, r3, r1\n"
        "	lsls r2, r2, #5\n"
        "	ldr r0, [sp, #0xc8]\n"
        "	ldr r1, [sp, #0xc4]\n"
        "	subs r6, r0, r1\n"
        "	movs r0, #0xf\n"
        "	ands r0, r1\n"
        "	lsls r1, r0, #4\n"
        "	orrs r0, r1\n"
        "	lsls r1, r0, #8\n"
        "	orrs r0, r1\n"
        "	lsls r5, r0, #0x10\n"
        "	orrs r5, r0\n"
        "	mov r0, sl\n"
        "	adds r7, r2, r0\n"
        "	add r4, sp, #0xc\n"
        "	add r2, sp, #0x2c\n"
        "	str r3, [sp, #0x9c]\n"
        "	mov sb, r6\n"
        "	cmp r4, r2\n"
        "	beq .L0804E67C\n"
        "	ldr r3, .L0804E76C @ =0x11111111\n"
        ".L0804E664:\n"
        "	ldm r4!, {r0}\n"
        "	adds r1, r0, #0\n"
        "	ands r1, r3\n"
        "	lsrs r0, r0, #1\n"
        "	ands r0, r3\n"
        "	orrs r1, r0\n"
        "	muls r1, r6, r1\n"
        "	adds r1, r5, r1\n"
        "	adds r1, r1, r0\n"
        "	stm r7!, {r1}\n"
        "	cmp r4, r2\n"
        "	bne .L0804E664\n"
        ".L0804E67C:\n"
        "	ldr r1, [sp, #0x94]\n"
        "	cmp r1, #0\n"
        "	beq .L0804E6C6\n"
        "	ldr r0, [sp, #0x98]\n"
        "	mov r2, r8\n"
        "	muls r2, r0, r2\n"
        "	add r2, ip\n"
        "	lsls r2, r2, #5\n"
        "	mov r7, sb\n"
        "	movs r0, #0xf\n"
        "	ldr r1, [sp, #0xc4]\n"
        "	ands r0, r1\n"
        "	lsls r1, r0, #4\n"
        "	orrs r0, r1\n"
        "	lsls r1, r0, #8\n"
        "	orrs r0, r1\n"
        "	lsls r3, r0, #0x10\n"
        "	orrs r3, r0\n"
        "	mov r0, sl\n"
        "	adds r6, r2, r0\n"
        "	add r2, sp, #0x4c\n"
        "	add r4, sp, #0x6c\n"
        "	cmp r2, r4\n"
        "	beq .L0804E6C6\n"
        "	ldr r5, .L0804E76C @ =0x11111111\n"
        ".L0804E6AE:\n"
        "	ldm r2!, {r0}\n"
        "	adds r1, r0, #0\n"
        "	ands r1, r5\n"
        "	lsrs r0, r0, #1\n"
        "	ands r0, r5\n"
        "	orrs r1, r0\n"
        "	muls r1, r7, r1\n"
        "	adds r1, r3, r1\n"
        "	adds r1, r1, r0\n"
        "	stm r6!, {r1}\n"
        "	cmp r2, r4\n"
        "	bne .L0804E6AE\n"
        ".L0804E6C6:\n"
        "	ldr r1, [sp, #0x90]\n"
        "	cmp r1, #0\n"
        "	beq .L0804E788\n"
        "	ldr r0, [sp, #0x8c]\n"
        "	cmp r0, #1\n"
        "	bls .L0804E788\n"
        "	ldr r3, [sp, #0x9c]\n"
        "	add r3, ip\n"
        "	lsls r0, r3, #5\n"
        "	mov r1, sl\n"
        "	adds r3, r0, r1\n"
        "	mov r7, sb\n"
        "	movs r0, #0xf\n"
        "	ldr r1, [sp, #0xc4]\n"
        "	ands r0, r1\n"
        "	lsls r1, r0, #4\n"
        "	orrs r0, r1\n"
        "	lsls r1, r0, #8\n"
        "	orrs r0, r1\n"
        "	lsls r2, r0, #0x10\n"
        "	orrs r2, r0\n"
        "	adds r6, r3, #0\n"
        "	adds r6, #0x20\n"
        "	add r5, sp, #0x2c\n"
        "	adds r4, r5, #0\n"
        "	adds r4, #0x20\n"
        "	cmp r5, r4\n"
        "	beq .L0804E718\n"
        "	ldr r3, .L0804E76C @ =0x11111111\n"
        ".L0804E700:\n"
        "	ldm r5!, {r0}\n"
        "	adds r1, r0, #0\n"
        "	ands r1, r3\n"
        "	lsrs r0, r0, #1\n"
        "	ands r0, r3\n"
        "	orrs r1, r0\n"
        "	muls r1, r7, r1\n"
        "	adds r1, r2, r1\n"
        "	adds r1, r1, r0\n"
        "	stm r6!, {r1}\n"
        "	cmp r5, r4\n"
        "	bne .L0804E700\n"
        ".L0804E718:\n"
        "	ldr r0, [sp, #0x94]\n"
        "	cmp r0, #0\n"
        "	beq .L0804E788\n"
        "	ldr r1, [sp, #0x98]\n"
        "	mov r0, r8\n"
        "	muls r0, r1, r0\n"
        "	mov r1, ip\n"
        "	adds r2, r1, r0\n"
        "	lsls r0, r2, #5\n"
        "	mov r1, sl\n"
        "	adds r2, r0, r1\n"
        "	mov r7, sb\n"
        "	movs r0, #0xf\n"
        "	ldr r1, [sp, #0xc4]\n"
        "	ands r0, r1\n"
        "	lsls r1, r0, #4\n"
        "	orrs r0, r1\n"
        "	lsls r1, r0, #8\n"
        "	orrs r0, r1\n"
        "	lsls r4, r0, #0x10\n"
        "	orrs r4, r0\n"
        "	adds r6, r2, #0\n"
        "	adds r6, #0x20\n"
        "	add r3, sp, #0x6c\n"
        "	add r2, sp, #0x8c\n"
        "	cmp r3, r2\n"
        "	beq .L0804E788\n"
        "	ldr r5, .L0804E76C @ =0x11111111\n"
        ".L0804E750:\n"
        "	ldm r3!, {r0}\n"
        "	adds r1, r0, #0\n"
        "	ands r1, r5\n"
        "	lsrs r0, r0, #1\n"
        "	ands r0, r5\n"
        "	orrs r1, r0\n"
        "	muls r1, r7, r1\n"
        "	adds r1, r4, r1\n"
        "	adds r1, r1, r0\n"
        "	stm r6!, {r1}\n"
        "	cmp r3, r2\n"
        "	bne .L0804E750\n"
        "	b .L0804E788\n"
        "	.align 2, 0\n"
        ".L0804E76C: .4byte 0x11111111\n"
        ".L0804E770:\n"
        "	add r0, sp, #0xc\n"
        "	str r0, [sp]\n"
        "	ldr r1, [sp, #0xc4]\n"
        "	str r1, [sp, #4]\n"
        "	ldr r0, [sp, #0xc8]\n"
        "	str r0, [sp, #8]\n"
        "	adds r0, r4, #0\n"
        "	mov r1, sl\n"
        "	adds r2, r5, #0\n"
        "	adds r3, r6, #0\n"
        "	bl DrawUnalignedMessageGlyphWithColors\n"
        ".L0804E788:\n"
        "	ldr r0, [sp, #0x8c]\n"
        "	b .L0804E78E\n"
        ".L0804E78C:\n"
        "	movs r0, #0\n"
        ".L0804E78E:\n"
        "	add sp, #0xa0\n"
        "	pop {r3, r4, r5}\n"
        "	mov r8, r3\n"
        "	mov sb, r4\n"
        "	mov sl, r5\n"
        "	pop {r4, r5, r6, r7}\n"
        "	pop {r1}\n"
        "	bx r1\n"
        "	.align 2, 0\n"
    );
}

EC NAKED SECTION(".text.message_window.0804F288") MessageWindowState * InitializeMessageWindowState(MessageWindowState *, u32, u32, u32, u32, void *, void *)
{
    asm_unified(
        "	push {r4, r5, r6, r7, lr}\n"
        "	mov r7, sl\n"
        "	mov r6, sb\n"
        "	mov r5, r8\n"
        "	push {r5, r6, r7}\n"
        "	sub sp, #0x20\n"
        "	mov r8, r0\n"
        "	movs r0, #3\n"
        "	ands r1, r0\n"
        "	mov r0, r8\n"
        "	ldrb r4, [r0]\n"
        "	movs r0, #4\n"
        "	rsbs r0, r0, #0\n"
        "	ands r0, r4\n"
        "	orrs r0, r1\n"
        "	movs r4, #0x1f\n"
        "	adds r1, r2, #0\n"
        "	ands r1, r4\n"
        "	lsls r1, r1, #2\n"
        "	movs r4, #0x7d\n"
        "	rsbs r4, r4, #0\n"
        "	ands r0, r4\n"
        "	orrs r0, r1\n"
        "	mov r1, r8\n"
        "	strb r0, [r1]\n"
        "	lsrs r1, r2, #3\n"
        "	movs r0, #3\n"
        "	ands r1, r0\n"
        "	lsls r1, r1, #7\n"
        "	mov r0, r8\n"
        "	ldrh r4, [r0]\n"
        "	ldr r0, .L0804F64C @ =0xFFFFFE7F\n"
        "	ands r0, r4\n"
        "	orrs r0, r1\n"
        "	mov r1, r8\n"
        "	strh r0, [r1]\n"
        "	movs r0, #7\n"
        "	ands r0, r2\n"
        "	lsls r0, r0, #6\n"
        "	adds r0, #0x14\n"
        "	lsls r0, r0, #9\n"
        "	ldr r1, [r1]\n"
        "	ldr r2, .L0804F650 @ =0xFFF801FF\n"
        "	ands r1, r2\n"
        "	orrs r1, r0\n"
        "	mov r2, r8\n"
        "	str r1, [r2]\n"
        "	movs r0, #0xf\n"
        "	ands r3, r0\n"
        "	lsls r3, r3, #3\n"
        "	ldrb r1, [r2, #2]\n"
        "	movs r0, #0x79\n"
        "	rsbs r0, r0, #0\n"
        "	ands r0, r1\n"
        "	orrs r0, r3\n"
        "	strb r0, [r2, #2]\n"
        "	ldr r0, [sp, #0x40]\n"
        "	str r0, [r2, #4]\n"
        "	movs r4, #0\n"
        "	str r4, [r2, #8]\n"
        "	strb r4, [r2, #0xc]\n"
        "	movs r0, #1\n"
        "	strb r0, [r2, #0xd]\n"
        "	mov r5, r8\n"
        "	adds r5, #0x10\n"
        "	adds r0, r5, #0\n"
        "	ldr r1, [sp, #0x48]\n"
        "	bl ResourcePool_Acquire\n"
        "	mov r0, r8\n"
        "	adds r0, #0x18\n"
        "	ldr r1, [sp, #0x44]\n"
        "	movs r2, #2\n"
        "	bl TilePool_Acquire\n"
        "	mov r2, r8\n"
        "	adds r2, #0x20\n"
        "	mov r1, r8\n"
        "	str r4, [r1, #0x20]\n"
        "	str r4, [r2, #4]\n"
        "	ldr r0, .L0804F654 @ =gTaskListVtable\n"
        "	str r0, [r2, #8]\n"
        "	adds r1, #0x30\n"
        "	str r1, [r2, #0xc]\n"
        "	mov r0, r8\n"
        "	str r4, [r0, #0x30]\n"
        "	str r4, [r1, #4]\n"
        "	ldr r0, .L0804F658 @ =vtable_unk_080E5BD8\n"
        "	str r0, [r1, #8]\n"
        "	mov r0, r8\n"
        "	adds r0, #0x2c\n"
        "	str r0, [r2, #0x10]\n"
        "	str r1, [r2, #0x14]\n"
        "	adds r2, #0x1c\n"
        "	mov r1, r8\n"
        "	str r4, [r1, #0x3c]\n"
        "	adds r0, #0x94\n"
        "	str r4, [r0]\n"
        "	str r4, [r0, #4]\n"
        "	ldr r1, .L0804F65C @ =vtable_unk_080E7898\n"
        "	str r1, [r0, #8]\n"
        "	str r2, [r0, #0xc]\n"
        "	movs r2, #0xd0\n"
        "	add r2, r8\n"
        "	mov sl, r2\n"
        "	ldr r0, .L0804F660 @ =vtable_unk_080E78C0\n"
        "	str r0, [r2]\n"
        "	str r5, [r2, #4]\n"
        "	mov r1, r8\n"
        "	adds r1, #0xd8\n"
        "	movs r0, #2\n"
        "	movs r3, #0\n"
        "	movs r2, #1\n"
        "	rsbs r2, r2, #0\n"
        ".L0804F36C:\n"
        "	stm r1!, {r3}\n"
        "	subs r0, #1\n"
        "	cmp r0, r2\n"
        "	bne .L0804F36C\n"
        "	movs r1, #0\n"
        "	movs r0, #0\n"
        "	mov r2, sl\n"
        "	strh r0, [r2, #0x14]\n"
        "	strh r0, [r2, #0x16]\n"
        "	strb r1, [r2, #0x18]\n"
        "	strb r1, [r2, #0x19]\n"
        "	strb r1, [r2, #0x1a]\n"
        "	strb r1, [r2, #0x1b]\n"
        "	movs r4, #0\n"
        "	mov r0, r8\n"
        "	adds r0, #0x10\n"
        "	str r0, [sp, #0x18]\n"
        "	mov r1, r8\n"
        "	adds r1, #0xd0\n"
        "	str r1, [sp, #0x10]\n"
        "	mov r2, r8\n"
        "	adds r2, #0xec\n"
        "	str r2, [sp, #0x14]\n"
        ".L0804F39A:\n"
        "	movs r0, #0x70\n"
        "	bl __builtin_new\n"
        "	mov sb, r0\n"
        "	mov r5, sb\n"
        "	movs r6, #6\n"
        "	lsls r0, r4, #2\n"
        "	str r0, [sp, #0xc]\n"
        "	adds r4, #1\n"
        "	str r4, [sp, #0x1c]\n"
        ".L0804F3AE:\n"
        "	movs r0, #0x82\n"
        "	lsls r0, r0, #1\n"
        "	bl __builtin_new\n"
        "	adds r4, r5, #0\n"
        "	stm r4!, {r0}\n"
        "	adds r0, r4, #0\n"
        "	bl TileHeapOwner_Initialize\n"
        "	movs r1, #0\n"
        "	str r1, [r4, #4]\n"
        "	strb r1, [r5, #0xc]\n"
        "	adds r5, #0x10\n"
        "	subs r6, #1\n"
        "	movs r0, #1\n"
        "	rsbs r0, r0, #0\n"
        "	cmp r6, r0\n"
        "	bne .L0804F3AE\n"
        "	ldr r7, [sp, #0xc]\n"
        "	add r7, sl\n"
        "	adds r7, #8\n"
        "	ldr r6, [r7]\n"
        "	cmp sb, r6\n"
        "	beq .L0804F40E\n"
        "	cmp r6, #0\n"
        "	beq .L0804F40E\n"
        "	adds r5, r6, #0\n"
        "	adds r5, #0x70\n"
        "	cmp r6, r5\n"
        "	beq .L0804F408\n"
        ".L0804F3EA:\n"
        "	subs r5, #0x10\n"
        "	adds r4, r5, #4\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl TileHandle_Release\n"
        "	adds r0, r4, #0\n"
        "	movs r1, #2\n"
        "	bl TileHeapOwner_Destroy\n"
        "	ldr r0, [r5]\n"
        "	bl __builtin_delete\n"
        "	cmp r6, r5\n"
        "	bne .L0804F3EA\n"
        ".L0804F408:\n"
        "	adds r0, r6, #0\n"
        "	bl __builtin_delete\n"
        ".L0804F40E:\n"
        "	mov r2, sb\n"
        "	str r2, [r7]\n"
        "	movs r0, #0\n"
        "	mov sb, r0\n"
        "	ldr r6, [sp, #0xc]\n"
        "	add r6, sl\n"
        "	adds r6, #8\n"
        "	add r7, sp, #8\n"
        ".L0804F41E:\n"
        "	ldr r1, [r6]\n"
        "	mov r2, sb\n"
        "	lsls r0, r2, #4\n"
        "	adds r5, r1, r0\n"
        "	mov r0, sp\n"
        "	ldr r1, [sp, #0x44]\n"
        "	movs r2, #3\n"
        "	bl TilePool_Acquire\n"
        "	adds r4, r5, #4\n"
        "	cmp sp, r4\n"
        "	beq .L0804F448\n"
        "	ldr r1, [r4, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl TileHandle_Release\n"
        "	ldr r1, [sp, #4]\n"
        "	adds r0, r4, #0\n"
        "	bl TileHandle_Retain\n"
        "	str r0, [r4, #4]\n"
        ".L0804F448:\n"
        "	ldr r1, [sp, #4]\n"
        "	mov r0, sp\n"
        "	bl TileHandle_Release\n"
        "	mov r0, sp\n"
        "	movs r1, #2\n"
        "	bl TileHeapOwner_Destroy\n"
        "	ldr r1, [r4, #4]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	lsrs r0, r0, #0x1f\n"
        "	cmp r0, #0\n"
        "	beq .L0804F47A\n"
        "	ldr r1, [r5]\n"
        "	movs r0, #4\n"
        "	movs r2, #2\n"
        "	strh r0, [r7]\n"
        "	strh r2, [r7, #2]\n"
        "	ldr r0, [sp, #8]\n"
        "	adds r1, #4\n"
        "	movs r2, #0\n"
        "	bl FillMessageTiles\n"
        "	movs r0, #1\n"
        ".L0804F47A:\n"
        "	strb r0, [r5, #0xc]\n"
        "	movs r0, #1\n"
        "	add sb, r0\n"
        "	mov r1, sb\n"
        "	cmp r1, #6\n"
        "	ble .L0804F41E\n"
        "	ldr r4, [sp, #0x1c]\n"
        "	cmp r4, #2\n"
        "	ble .L0804F39A\n"
        "	movs r7, #0\n"
        "	mov r2, sl\n"
        "	strb r0, [r2, #0x1a]\n"
        "	ldr r0, [sp, #0x14]\n"
        "	bl ResetMessageScript\n"
        "	movs r0, #0x90\n"
        "	lsls r0, r0, #1\n"
        "	add r0, r8\n"
        "	str r7, [r0]\n"
        "	str r7, [r0, #4]\n"
        "	ldr r1, .L0804F664 @ =vtable_unk_080E7888\n"
        "	str r1, [r0, #8]\n"
        "	ldr r1, [sp, #0x10]\n"
        "	str r1, [r0, #0xc]\n"
        "	mov r2, r8\n"
        "	ldrh r0, [r2]\n"
        "	lsls r0, r0, #0x17\n"
        "	lsrs r1, r0, #0x1e\n"
        "	ldr r0, [r2]\n"
        "	lsls r0, r0, #0xd\n"
        "	lsrs r5, r0, #0x16\n"
        "	ldr r0, .L0804F668 @ =gUnk_080F9F74\n"
        "	ldr r0, [r0]\n"
        "	lsrs r6, r0, #5\n"
        "	movs r4, #0\n"
        "	ldr r0, [sp, #0x40]\n"
        "	cmp r0, #1\n"
        "	bne .L0804F4C8\n"
        "	movs r4, #1\n"
        ".L0804F4C8:\n"
        "	movs r2, #0x98\n"
        "	lsls r2, r2, #1\n"
        "	add r2, r8\n"
        "	ldr r0, .L0804F66C @ =gUnk_080F9F70\n"
        "	ldr r3, [r0]\n"
        "	lsls r1, r1, #0xe\n"
        "	lsls r0, r5, #5\n"
        "	adds r1, r1, r0\n"
        "	movs r0, #0xc0\n"
        "	lsls r0, r0, #0x13\n"
        "	adds r1, r1, r0\n"
        "	str r7, [r2]\n"
        "	str r7, [r2, #4]\n"
        "	ldr r0, .L0804F670 @ =vtable_unk_080E78E0\n"
        "	str r0, [r2, #8]\n"
        "	str r3, [r2, #0xc]\n"
        "	str r1, [r2, #0x10]\n"
        "	ldr r1, .L0804F674 @ =0x00003FFF\n"
        "	adds r0, r1, #0\n"
        "	adds r1, r6, #0\n"
        "	ands r1, r0\n"
        "	ldrh r3, [r2, #0x14]\n"
        "	ldr r0, .L0804F678 @ =0xFFFFC000\n"
        "	ands r0, r3\n"
        "	orrs r0, r1\n"
        "	strh r0, [r2, #0x14]\n"
        "	ldrb r1, [r2, #0x15]\n"
        "	movs r0, #0x41\n"
        "	rsbs r0, r0, #0\n"
        "	ands r0, r1\n"
        "	lsls r3, r4, #7\n"
        "	movs r1, #0x7f\n"
        "	ands r0, r1\n"
        "	orrs r0, r3\n"
        "	strb r0, [r2, #0x15]\n"
        "	mov r2, r8\n"
        "	ldrb r6, [r2]\n"
        "	lsls r6, r6, #0x19\n"
        "	lsrs r6, r6, #0x1b\n"
        "	ldr r4, [r2]\n"
        "	lsls r4, r4, #0xd\n"
        "	lsrs r4, r4, #0x16\n"
        "	ldrb r5, [r2, #2]\n"
        "	lsls r5, r5, #0x19\n"
        "	lsrs r5, r5, #0x1c\n"
        "	ldr r0, [sp, #0x18]\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	movs r3, #0xa4\n"
        "	lsls r3, r3, #1\n"
        "	add r3, r8\n"
        "	str r7, [r3]\n"
        "	str r7, [r3, #4]\n"
        "	ldr r1, .L0804F67C @ =vtable_unk_080E7878\n"
        "	str r1, [r3, #8]\n"
        "	ldrb r2, [r3, #0xc]\n"
        "	movs r1, #0x20\n"
        "	rsbs r1, r1, #0\n"
        "	ands r1, r2\n"
        "	orrs r1, r6\n"
        "	strb r1, [r3, #0xc]\n"
        "	lsls r4, r4, #5\n"
        "	ldrh r2, [r3, #0xc]\n"
        "	ldr r1, .L0804F680 @ =0xFFFF801F\n"
        "	ands r1, r2\n"
        "	orrs r1, r4\n"
        "	strh r1, [r3, #0xc]\n"
        "	lsls r5, r5, #0xf\n"
        "	ldr r1, [r3, #0xc]\n"
        "	ldr r2, .L0804F684 @ =0xFFF87FFF\n"
        "	ands r1, r2\n"
        "	orrs r1, r5\n"
        "	str r1, [r3, #0xc]\n"
        "	movs r1, #0xf\n"
        "	ands r0, r1\n"
        "	lsls r0, r0, #3\n"
        "	ldrb r2, [r3, #0xe]\n"
        "	movs r1, #0x79\n"
        "	rsbs r1, r1, #0\n"
        "	ands r1, r2\n"
        "	orrs r1, r0\n"
        "	strb r1, [r3, #0xe]\n"
        "	movs r0, #0xac\n"
        "	lsls r0, r0, #1\n"
        "	add r0, r8\n"
        "	str r7, [r0]\n"
        "	movs r0, #0xb0\n"
        "	lsls r0, r0, #1\n"
        "	add r0, r8\n"
        "	ldr r1, .L0804F688 @ =gUnk_08728208\n"
        "	bl func_0805E6CC\n"
        "	movs r4, #0xc8\n"
        "	lsls r4, r4, #1\n"
        "	add r4, r8\n"
        "	ldr r1, .L0804F68C @ =gUnk_0872937C\n"
        "	adds r0, r4, #0\n"
        "	bl func_0805E6CC\n"
        "	movs r0, #0xe0\n"
        "	lsls r0, r0, #1\n"
        "	add r0, r8\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	adds r1, r4, #0\n"
        "	movs r2, #0\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xea\n"
        "	lsls r0, r0, #1\n"
        "	add r0, r8\n"
        "	ldr r1, [sp, #0x44]\n"
        "	movs r2, #7\n"
        "	bl TilePool_Acquire\n"
        "	movs r2, #0xee\n"
        "	lsls r2, r2, #1\n"
        "	add r2, r8\n"
        "	ldrb r1, [r2]\n"
        "	movs r4, #2\n"
        "	rsbs r4, r4, #0\n"
        "	adds r0, r4, #0\n"
        "	ands r0, r1\n"
        "	movs r5, #3\n"
        "	rsbs r5, r5, #0\n"
        "	ands r0, r5\n"
        "	strb r0, [r2]\n"
        "	movs r0, #0xf2\n"
        "	lsls r0, r0, #1\n"
        "	add r0, r8\n"
        "	bl CreateMessagePortraitClips\n"
        "	movs r0, #0xf4\n"
        "	lsls r0, r0, #1\n"
        "	add r0, r8\n"
        "	ldr r1, [sp, #0x48]\n"
        "	bl ResourcePool_Acquire\n"
        "	movs r1, #0xf8\n"
        "	lsls r1, r1, #1\n"
        "	add r1, r8\n"
        "	ldrb r0, [r1]\n"
        "	ands r4, r0\n"
        "	ands r4, r5\n"
        "	strb r4, [r1]\n"
        "	movs r0, #2\n"
        "	movs r1, #1\n"
        "	rsbs r1, r1, #0\n"
        ".L0804F5F2:\n"
        "	subs r0, #1\n"
        "	cmp r0, r1\n"
        "	bne .L0804F5F2\n"
        "	movs r1, #0xa0\n"
        "	lsls r1, r1, #3\n"
        "	add r1, r8\n"
        "	movs r0, #0\n"
        "	strb r0, [r1]\n"
        "	ldr r4, .L0804F690 @ =0x00000504\n"
        "	add r4, r8\n"
        "	ldr r1, .L0804F694 @ =gUnk_08728320\n"
        "	adds r0, r4, #0\n"
        "	bl func_0805E6CC\n"
        "	ldr r0, .L0804F698 @ =0x00000534\n"
        "	add r0, r8\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	adds r1, r4, #0\n"
        "	movs r2, #0\n"
        "	bl func_0805E824\n"
        "	movs r0, #0xa9\n"
        "	lsls r0, r0, #3\n"
        "	add r0, r8\n"
        "	ldr r1, [sp, #0x48]\n"
        "	bl ResourcePool_Acquire\n"
        "	movs r2, #0xaa\n"
        "	lsls r2, r2, #3\n"
        "	add r2, r8\n"
        "	ldrb r0, [r2]\n"
        "	movs r1, #0x3f\n"
        "	orrs r0, r1\n"
        "	strb r0, [r2]\n"
        "	mov r0, r8\n"
        "	add sp, #0x20\n"
        "	pop {r3, r4, r5}\n"
        "	mov r8, r3\n"
        "	mov sb, r4\n"
        "	mov sl, r5\n"
        "	pop {r4, r5, r6, r7}\n"
        "	pop {r1}\n"
        "	bx r1\n"
        "	.align 2, 0\n"
        ".L0804F64C: .4byte 0xFFFFFE7F\n"
        ".L0804F650: .4byte 0xFFF801FF\n"
        ".L0804F654: .4byte gTaskListVtable\n"
        ".L0804F658: .4byte vtable_unk_080E5BD8\n"
        ".L0804F65C: .4byte vtable_unk_080E7898\n"
        ".L0804F660: .4byte vtable_unk_080E78C0\n"
        ".L0804F664: .4byte vtable_unk_080E7888\n"
        ".L0804F668: .4byte gUnk_080F9F74\n"
        ".L0804F66C: .4byte gUnk_080F9F70\n"
        ".L0804F670: .4byte vtable_unk_080E78E0\n"
        ".L0804F674: .4byte 0x00003FFF\n"
        ".L0804F678: .4byte 0xFFFFC000\n"
        ".L0804F67C: .4byte vtable_unk_080E7878\n"
        ".L0804F680: .4byte 0xFFFF801F\n"
        ".L0804F684: .4byte 0xFFF87FFF\n"
        ".L0804F688: .4byte gUnk_08728208\n"
        ".L0804F68C: .4byte gUnk_0872937C\n"
        ".L0804F690: .4byte 0x00000504\n"
        ".L0804F694: .4byte gUnk_08728320\n"
        ".L0804F698: .4byte 0x00000534\n"
    );
}

#endif // NONMATCHING

#if defined(NONMATCHING) && NONMATCHING != 0

enum MessageWindowPhase
{
    MessageWindowHidden = 0,
    MessageWindowOpening,
    MessageWindowClosing,
    MessageWindowIdle,
    MessageWindowPrinting,
    MessageWindowWaitingForAdvance,
    MessageWindowChoosing
};

enum MessageWindowScriptStatus
{
    MessageWindowScriptInactive = 0,
    MessageWindowScriptRunning,
    MessageWindowScriptWaiting
};

enum MessageWindowSoundMask
{
    MessageWindowOpeningSound = 1,
    MessageWindowGlyphSound = 4,
    MessageWindowPromptSound = 8,
    MessageWindowSelectionSound = 16,
    MessageWindowConfirmationSound = 32
};

struct MessageWindowResource
{
    u32 owner;
    u32 handle;
};

struct MessageWindowUpdateStorage
{
    u8 padding00[0x10];
    MessageWindowResource textPalette;
    MessageWindowResource promptTiles;
    MessageWindowTaskNode taskNode;
    MessageWindowTaskNode * firstTask;
    MessageWindowTaskNode sentinel;
    u32 transferCount;
    DmaCommand transfers[8];
    MessageWindowCallbackTask transferTask;
    MessageTextCursor cursor;
    u8 script[0x34];
    MessageWindowCallbackTask glyphUploadTask;
    MessageWindowGraphicsCopyTask frameUploadTask;
    MessageWindowGraphicsDrawTask frameDrawTask;
    u32 selection, choiceLayout;
    MessagePortraitResources cursorAnimationData;
    MessagePortraitResources advancePromptAnimationData;
    SpriteAnimator promptAnimator;
    MessageWindowResource portraitTiles;
    MessageWindowFlags portraitFlags;
    u8 padding1dd[3];
    u32 portraitId;
    MessagePortraitClips portraitClips;
    MessageWindowResource portraitPalette;
    MessageWindowFlags speakerNameFlags;
    u8 padding1f1[3];
    MessageWindowGlyphPixels speakerNameTiles[3];
    u8 indicatorVisible;
    u8 padding501[3];
    MessagePortraitResources indicatorAnimationData;
    SpriteAnimator indicatorAnimator;
    MessageWindowResource indicatorPalette;
    MessageWindowInputFlags inputFlags;
};

struct MessageWindowUpdateKeys
{
    u16 held, heldPadding;
    u16 pressed, pressedPadding;
    u16 repeated;
};

struct MessageWindowPrintInput
{
    void * vtable;
    u32 pressed;
    u8 instantText;
};

struct MessageWindowTaskSink;
struct MessageWindowTaskSinkMethods
{
    u32 header[4];
    void (*append)(MessageWindowTaskSink *, void *);
    void (*remove)(MessageWindowTaskSink *, void *);
    u32 reserved;
    void (*appendList)(MessageWindowTaskSink *, MessageWindowTaskList *);
};

struct MessageWindowTaskSink
{
    void * previous;
    void * next;
    MessageWindowTaskSinkMethods const * methods;
};

struct MessageWindowDisplayRegisters
{
    u16 control;
    u8 padding02[6];
    u16 backgroundControl[4];
    u16 scroll[4][2];
    u8 padding20[0x40 - 0x20];
    u16 windowHorizontal[2];
    u16 windowVertical[2];
    u16 windowInside;
    u16 windowOutside;
    u8 padding4c[4];
    u32 blendControlAndAlpha;
};

typedef char MessageWindowUpdateLayout[
    offsetof(MessageWindowUpdateStorage, transferCount) == 0x3c &&
    offsetof(MessageWindowUpdateStorage, transferTask) == 0xc0 &&
    offsetof(MessageWindowUpdateStorage, cursor) == offsetof(MessageWindowState, textCursor) &&
    offsetof(MessageWindowUpdateStorage, script) == 0xec &&
    offsetof(MessageWindowUpdateStorage, glyphUploadTask) == 0x120 &&
    offsetof(MessageWindowUpdateStorage, frameUploadTask) == 0x130 &&
    offsetof(MessageWindowUpdateStorage, frameDrawTask) == 0x148 &&
    offsetof(MessageWindowUpdateStorage, promptAnimator) == 0x1c0 &&
    offsetof(MessageWindowUpdateStorage, portraitClips) == 0x1e4 &&
    offsetof(MessageWindowUpdateStorage, speakerNameTiles) == 0x1f4 &&
    offsetof(MessageWindowUpdateStorage, indicatorAnimator) == 0x534 &&
    sizeof(MessageWindowUpdateStorage) == sizeof(MessageWindowState) &&
    offsetof(MessageWindowDisplayRegisters, windowInside) == 0x48 &&
    offsetof(MessageWindowDisplayRegisters, blendControlAndAlpha) == 0x50 ? 1 : -1];

EC u8 AudioPlayer_IsPlaying(void *);
EC void AudioPlayer_StartSong(void *, u32);
EC void AudioPlayer_StartSongIfStoppedOrChanged(void *, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u8 vtable_unk_080E78A8[];

inline void QueueMessageWindowCopy(MessageWindowUpdateStorage * storage, const void * source, u32 destination, u32 bytes)
{
    DmaCommand command;
    DmaCommand_InitializeCopy(&command, source, (void *) destination, bytes);
    if (storage->transferCount < ARRAY_COUNT(storage->transfers))
        storage->transfers[storage->transferCount++] = command;
}

inline void AppendMessageWindowSprite(SpriteOamBuffer * oam, SpriteAttributes const & attributes)
{
    if (oam->sprite_count < ARRAY_COUNT(oam->sprites))
    {
        SpriteAttributes * destination = &oam->sprites[oam->sprite_count++];
        destination->words[0] = attributes.words[0];
        ((u16 *) destination)[2] = attributes.words[1];
    }
}

inline SpriteFrameView GetMessageWindowAnimatorFrame(SpriteAnimator const * animator)
{
    MessagePortraitResources const * resources = (MessagePortraitResources const *) animator->source;
    MessagePortraitAnimationMethods const * methods = (MessagePortraitAnimationMethods const *) resources->vtable;
    SpriteFrameView frame;
    methods->getFrame(&frame, resources, animator->clip.keyframes[animator->keyframe].frame);
    return frame;
}

template <typename T> inline u32 MessageWindowSliceLength(SpriteFrameSlice<T> const & slice)
{
    return slice.data ? slice.length : 0;
}

inline void UpdateMessageWindowDialogue(MessageWindowState * window, MessageWindowUpdateStorage * storage,
    u16 pressed, u16 repeated, MessageWindowPrintInput * input, void * audio)
{
    switch (window->phase)
    {
    case MessageWindowHidden:
        // Hidden windows only drain queued work and disable their display layer.
        break;
    case MessageWindowOpening:
        // Expand for nine frames, then select the phase reported by the script.
        if (window->animationFrame > 8)
        {
            switch (*(i32 *) window->textParser)
            {
            case MessageWindowScriptInactive: window->phase = MessageWindowIdle; break;
            case MessageWindowScriptRunning: window->phase = MessageWindowPrinting; break;
            case MessageWindowScriptWaiting: window->phase = MessageWindowWaitingForAdvance; break;
            }
        }
        else
        {
            ++window->animationFrame;
            if (storage->frameDrawTask.node.previous && (window->inputFlags.buttons & MessageWindowOpeningSound)
                && audio && !AudioPlayer_IsPlaying(audio)) AudioPlayer_StartSong(audio, 0xc8);
        }
        break;
    case MessageWindowClosing:
        // Collapse to zero before hiding the window on the following update.
        if (window->animationFrame == 0) window->phase = MessageWindowHidden;
        else --window->animationFrame;
        break;
    case MessageWindowIdle:
        // Keep the completed text visible without advancing its script.
        break;
    case MessageWindowPrinting:
        // Feed timed glyphs and script controls to the existing text cursor.
    case MessageWindowWaitingForAdvance:
        // Resume a paused script through the same input gate when permitted.
    {
        // Byte controls are decoded by UpdateMessageScript; these are its status codes.
        u32 status = UpdateMessageScript(*(MessageScript *) window->textParser, &window->textCursor, (MessageChoicePrintContext *) input);
        switch (status)
        {
        case MessageWindowScriptInactive: window->phase = MessageWindowIdle; break;
        case MessageWindowScriptRunning: window->phase = MessageWindowPrinting; break;
        case MessageWindowScriptWaiting:
            if (window->phase != MessageWindowWaitingForAdvance)
                BindSpriteAnimator(&storage->promptAnimator, (SpriteAnimationSource const *) &storage->advancePromptAnimationData, 0);
            window->phase = MessageWindowWaitingForAdvance;
            break;
        }
        if (window->textCursor.printedNonSpace)
        {
            if ((window->inputFlags.buttons & MessageWindowGlyphSound) && audio)
                AudioPlayer_StartSongIfStoppedOrChanged(audio, 0xc9);
            window->textCursor.printedNonSpace = 0;
        }
        break;
    }
    case MessageWindowChoosing:
        // Wait for glyph uploads, then accept a choice or move its selection.
        if (!window->textCursor.changed)
        {
            if (pressed & 1)
            {
                window->phase = MessageWindowIdle;
                if ((window->inputFlags.buttons & MessageWindowConfirmationSound) && audio)
                    AudioPlayer_StartSong(audio, 0xc5);
            }
            else if (((repeated >> 7) ^ (repeated >> 6) ^ (repeated >> 5) ^ (repeated >> 4)) & 1)
            {
                u32 previousSelection = window->selection;
                window->selection = UpdateMessageChoiceSelection(window->choiceLayout, previousSelection, repeated);
                if (window->selection != previousSelection && (window->inputFlags.buttons & MessageWindowSelectionSound) && audio)
                    AudioPlayer_StartSong(audio, 0xcb);
            }
        }
        break;
    }
}

inline void DrawMessageWindowPrompt(MessageWindowState * window, MessageWindowUpdateStorage * storage,
    SpriteOamBuffer * oam, void * audio)
{
    u32 changes = AdvanceSpriteAnimator(&storage->promptAnimator);
    SpriteFrameView frame = GetMessageWindowAnimatorFrame(&storage->promptAnimator);
    if (changes & SpriteAnimator::FRAME_CHANGED)
    {
        u32 tile = TileHandle_GetTileIndex(&storage->promptTiles, storage->promptTiles.handle);
        QueueMessageWindowCopy(storage, frame.tile_bytes.data, 0x06010000 + (tile << 5), MessageWindowSliceLength(frame.tile_bytes));
    }
    SpriteAttributes attributes = *(SpriteAttributes const *) frame.objects.data;
    if (window->phase == MessageWindowChoosing)
    {
        u32 position = GetMessageChoicePosition(window->choiceLayout, window->selection);
        attributes.bits.y += 0x73 + (position & 3) * 17;
        attributes.bits.x += 8 + ((position >> 2) & 31) * 8;
    }
    else
    {
        attributes.bits.x += 0xec;
        attributes.bits.y += 0xa0;
        if (!(changes & SpriteAnimator::KEYFRAME_CHANGED) && (changes & SpriteAnimator::FRAME_CHANGED)
            && (window->inputFlags.buttons & MessageWindowPromptSound) && audio)
            AudioPlayer_StartSong(audio, 0xca);
    }
    attributes.bits.palette = ResourceHandle_GetIndex(&storage->textPalette, storage->textPalette.handle);
    attributes.bits.tile = TileHandle_GetTileIndex(&storage->promptTiles, storage->promptTiles.handle);
    attributes.bits.mosaic = 1;
    AppendMessageWindowSprite(oam, attributes);
}

inline void DrawMessageWindowCursorRows(MessageTextCursor * cursor, SpriteOamBuffer * oam)
{
    MessageWindowResource * paletteOwner = (MessageWindowResource *) cursor->fontPalette;
    i32 palette = ResourceHandle_GetIndex(paletteOwner, paletteOwner->handle);
    if (palette < 0) return;
    for (u32 row = 0; row < 3; ++row)
    {
        u32 physicalRow = cursor->firstRow + row;
        if (physicalRow > 2) physicalRow -= 3;
        MessageGlyphTile * tiles = cursor->rows[physicalRow];
        for (u32 column = 0; column < 7; ++column)
        {
            SpriteAttributes attributes;
            attributes.words[0] = 0;
            attributes.words[1] = 0;
            attributes.bits.mosaic = 1;
            attributes.bits.shape = 1;
            attributes.bits.size = 2;
            if (tiles[column].allocation[1])
                attributes.bits.tile = TileHandle_GetTileIndex(tiles[column].allocation, tiles[column].allocation[1]);
            else attributes.bits.affine_mode = 2;
            attributes.bits.y = 107 + row * 17;
            attributes.bits.x = 8 + column * 32;
            attributes.bits.palette = palette;
            AppendMessageWindowSprite(oam, attributes);
        }
    }
}

inline void DrawMessageWindowPortrait(MessageWindowState * window, MessageWindowUpdateStorage * storage, SpriteOamBuffer * oam)
{
    if (window->portraitFlags.visible && storage->portraitTiles.handle && storage->portraitPalette.handle)
    {
        if (window->indicatorVisible && storage->indicatorPalette.handle)
        {
            u32 changes = AdvanceSpriteAnimator(&storage->indicatorAnimator);
            SpriteFrameView frame = GetMessageWindowAnimatorFrame(&storage->indicatorAnimator);
            if (changes & SpriteAnimator::FRAME_CHANGED)
            {
                u32 bytes = MessageWindowSliceLength(frame.tile_bytes);
                if (bytes > 0x100) bytes = 0x100;
                u32 tile = TileHandle_GetTileIndex(&storage->portraitTiles, storage->portraitTiles.handle);
                QueueMessageWindowCopy(storage, frame.tile_bytes.data, 0x06010f00 + (tile << 5), bytes);
                bytes = MessageWindowSliceLength(frame.palette_bytes);
                if (bytes > 0x20) bytes = 0x20;
                u32 palette = ResourceHandle_GetIndex(&storage->indicatorPalette, storage->indicatorPalette.handle);
                QueueMessageWindowCopy(storage, frame.palette_bytes.data, 0x05000200 + (palette << 5), bytes);
            }
            SpriteFrameDrawOptions options = {};
            options.offset_x = 0x34;
            options.offset_y = 0x5c;
            options.tile_base = TileHandle_GetTileIndex(&storage->portraitTiles, storage->portraitTiles.handle) + 0x78;
            options.palette_base = ResourceHandle_GetIndex(&storage->indicatorPalette, storage->indicatorPalette.handle);
            options.mosaic = 1;
            DrawSpriteFrameObjects(oam, (SpriteAttributes const *) frame.objects.data, MessageWindowSliceLength(frame.objects), &options);
        }
        SpriteFrameView frame;
        CopyMessagePortraitClips(*(MessagePortraitClipSet *) &frame, storage->portraitClips);
        if (window->portraitFlags.dirty)
        {
            u32 bytes = MessageWindowSliceLength(frame.tile_bytes);
            if (bytes > 0xc00) bytes = 0xc00;
            u32 tile = TileHandle_GetTileIndex(&storage->portraitTiles, storage->portraitTiles.handle);
            QueueMessageWindowCopy(storage, frame.tile_bytes.data, 0x06010000 + (tile << 5), bytes);
            bytes = MessageWindowSliceLength(frame.palette_bytes);
            if (bytes > 0x20) bytes = 0x20;
            u32 palette = ResourceHandle_GetIndex(&storage->portraitPalette, storage->portraitPalette.handle);
            QueueMessageWindowCopy(storage, frame.palette_bytes.data, 0x05000200 + (palette << 5), bytes);
            window->portraitFlags.dirty = 0;
        }
        SpriteFrameDrawOptions options = {};
        options.offset_x = 0x28;
        options.offset_y = 0x68;
        options.tile_base = TileHandle_GetTileIndex(&storage->portraitTiles, storage->portraitTiles.handle);
        options.palette_base = ResourceHandle_GetIndex(&storage->portraitPalette, storage->portraitPalette.handle);
        options.mosaic = 1;
        DrawSpriteFrameObjects(oam, (SpriteAttributes const *) frame.objects.data, MessageWindowSliceLength(frame.objects), &options);
    }
}

EC SECTION(".text.message_window.0804F7A4") u32 UpdateMessageWindowState(MessageWindowState * window,
    u32 keyStateAddress, u32 oamAddress, u32 displayAddress, u32 frameTasksAddress, u32 vblankTasksAddress, u32 audioAddress)
{
    MessageWindowUpdateStorage * storage = (MessageWindowUpdateStorage *) window;
    MessageWindowUpdateKeys const * keys = (MessageWindowUpdateKeys const *) keyStateAddress;
    SpriteOamBuffer * oam = (SpriteOamBuffer *) oamAddress;
    MessageWindowDisplayRegisters * display = (MessageWindowDisplayRegisters *) displayAddress;
    MessageWindowTaskSink * frameTasks = (MessageWindowTaskSink *) frameTasksAddress;
    MessageWindowTaskSink * vblankTasks = (MessageWindowTaskSink *) vblankTasksAddress;
    void * audio = (void *) audioAddress;
    u16 pressed = keys->pressed;
    u16 repeated = keys->repeated;
    MessageWindowPrintInput input;
    input.vtable = vtable_unk_080E78A8;
    input.pressed = pressed;
    input.instantText = window->instantText;
    UpdateMessageWindowDialogue(window, storage, pressed, repeated, &input, audio);
    if (storage->firstTask != &storage->sentinel)
        frameTasks->methods->appendList(frameTasks, (MessageWindowTaskList *) &storage->taskNode);
    if (window->phase == MessageWindowHidden)
    {
        u32 layer = window->background & 3;
        display->control &= ~(0x6000 | (0x100 << layer));
        if (window->style == 1 && storage->frameUploadTask.node.previous)
            vblankTasks->methods->remove(vblankTasks, &storage->frameUploadTask);
        return window->phase;
    }
    if (window->phase == MessageWindowChoosing || (window->phase == MessageWindowWaitingForAdvance && window->instantText))
        DrawMessageWindowPrompt(window, storage, oam, audio);
    u32 layer = window->background & 3;
    display->control |= 0x6000 | (0x100 << layer);
    display->backgroundControl[layer] = (display->backgroundControl[layer] & 0x73)
        | (((window->background >> 2) & 31) << 8) | (((window->background >> 7) & 3) << 2);
    display->scroll[layer][0] = 0;
    display->scroll[layer][1] = 0xffb0;
    display->windowInside = 0x3f;
    display->windowOutside = 0x3f & ~(1 << layer);
    if (window->animationFrame > 8)
    {
        DrawMessageWindowCursorRows(&window->textCursor, oam);
        frameTasks->methods->append(frameTasks, &storage->glyphUploadTask);
        display->windowHorizontal[0] = 0x00f0;
        display->windowVertical[0] = 0x68a0;
        DrawMessageWindowPortrait(window, storage, oam);
        if (window->speakerNameFlags.visible && storage->portraitTiles.handle)
        {
            display->windowInside |= 0x3f00;
            display->windowOutside |= (0x3f & ~(1 << (window->background & 3))) << 8;
            display->windowHorizontal[1] = 0x80f0;
            display->windowVertical[1] = 0x5068;
            if (window->speakerNameFlags.dirty)
            {
                u32 tile = TileHandle_GetTileIndex(&storage->portraitTiles, storage->portraitTiles.handle);
                u32 destination = 0x06010c00 + (tile << 5);
                for (u32 column = 0; column < 3; ++column)
                    QueueMessageWindowCopy(storage, window->speakerNameTiles[column].pixels, destination + column * 0x100, 0x100);
                window->speakerNameFlags.dirty = 0;
            }
            SpriteAttributes attributes;
            attributes.words[0] = 0;
            attributes.words[1] = 0;
            attributes.bits.y = 0x54;
            attributes.bits.x = 0x88;
            attributes.bits.shape = 1;
            attributes.bits.size = 2;
            attributes.bits.tile = TileHandle_GetTileIndex(&storage->portraitTiles, storage->portraitTiles.handle) + 0x60;
            attributes.bits.palette = ResourceHandle_GetIndex(&storage->textPalette, storage->textPalette.handle);
            attributes.bits.mosaic = 1;
            for (u32 column = 0; column < 3; ++column)
            {
                AppendMessageWindowSprite(oam, attributes);
                attributes.bits.x += 32;
                attributes.bits.tile += 8;
            }
        }
        else
        {
            display->windowHorizontal[1] = 0xf0f0;
            display->windowVertical[1] = 0xa0a0;
        }
    }
    else
    {
        u32 height = window->animationFrame * 56 / 9;
        u32 top = 132 - height / 2;
        u32 width = window->animationFrame * 240 / 9;
        u32 left = 120 - width / 2;
        display->windowHorizontal[0] = (left << 8) | (left + width);
        display->windowVertical[0] = (top << 8) | (top + height);
        display->windowHorizontal[1] = 0xf0f0;
        display->windowVertical[1] = 0xa0a0;
    }
    if (window->style == 2)
    {
        display->windowInside |= 0x2020;
        display->blendControlAndAlpha = 0x08083f40 | (1 << (window->background & 3));
    }
    else if (window->style == 1 && !storage->frameUploadTask.node.previous)
        vblankTasks->methods->append(vblankTasks, &storage->frameUploadTask);
    frameTasks->methods->append(frameTasks, &storage->transferTask);
    return window->phase;
}

#else

EC NAKED SECTION(".text.message_window.0804F7A4") u32 UpdateMessageWindowState(MessageWindowState *, u32, u32, u32, u32, u32, u32)
{
    asm_unified(
        ".include \"asm/macro.inc\"\n"
        "	push {r4, r5, r6, r7, lr}\n"
        "	mov r7, sl\n"
        "	mov r6, sb\n"
        "	mov r5, r8\n"
        "	push {r5, r6, r7}\n"
        "	sub sp, #0xb8\n"
        "	adds r7, r0, #0\n"
        "	str r2, [sp, #0x78]\n"
        "	str r3, [sp, #0x7c]\n"
        "	ldr r0, [sp, #0xe0]\n"
        "	mov sl, r0\n"
        "	ldrh r3, [r1, #4]\n"
        "	ldrh r6, [r1, #8]\n"
        "	ldrb r2, [r7, #0xd]\n"
        "	mov r1, sp\n"
        "	ldr r0, .L0804F7DC @ =vtable_unk_080E78A8\n"
        "	str r0, [sp]\n"
        "	str r3, [sp, #4]\n"
        "	strb r2, [r1, #8]\n"
        "	ldr r0, [r7, #8]\n"
        "	cmp r0, #6\n"
        "	bls .L0804F7D2\n"
        "	b .L0804F99C\n"
        ".L0804F7D2:\n"
        "	lsls r0, r0, #2\n"
        "	ldr r1, .L0804F7E0 @ =.L0804F7E4\n"
        "	adds r0, r0, r1\n"
        "	ldr r0, [r0]\n"
        "	mov pc, r0\n"
        "	.align 2, 0\n"
        ".L0804F7DC: .4byte vtable_unk_080E78A8\n"
        ".L0804F7E0: .4byte .L0804F7E4\n"
        ".L0804F7E4: @ jump table\n"
        "	.4byte .L0804F99C @ case 0\n"
        "	.4byte .L0804F800 @ case 1\n"
        "	.4byte .L0804F880 @ case 2\n"
        "	.4byte .L0804F99C @ case 3\n"
        "	.4byte .L0804F892 @ case 4\n"
        "	.4byte .L0804F892 @ case 5\n"
        "	.4byte .L0804F90A @ case 6\n"
        ".L0804F800:\n"
        "	ldrb r0, [r7, #0xc]\n"
        "	cmp r0, #8\n"
        "	bls .L0804F834\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0xec\n"
        "	ldr r0, [r0]\n"
        "	adds r1, r0, #0\n"
        "	cmp r0, #1\n"
        "	beq .L0804F828\n"
        "	cmp r0, #1\n"
        "	bgt .L0804F81C\n"
        "	cmp r0, #0\n"
        "	beq .L0804F822\n"
        "	b .L0804F99C\n"
        ".L0804F81C:\n"
        "	cmp r1, #2\n"
        "	beq .L0804F82E\n"
        "	b .L0804F99C\n"
        ".L0804F822:\n"
        "	movs r0, #3\n"
        "	str r0, [r7, #8]\n"
        "	b .L0804F99C\n"
        ".L0804F828:\n"
        "	movs r0, #4\n"
        "	str r0, [r7, #8]\n"
        "	b .L0804F99C\n"
        ".L0804F82E:\n"
        "	movs r0, #5\n"
        "	str r0, [r7, #8]\n"
        "	b .L0804F99C\n"
        ".L0804F834:\n"
        "	adds r0, #1\n"
        "	strb r0, [r7, #0xc]\n"
        "	movs r1, #0xa4\n"
        "	lsls r1, r1, #1\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	blt .L0804F84A\n"
        "	b .L0804F99C\n"
        ".L0804F84A:\n"
        "	movs r2, #0xaa\n"
        "	lsls r2, r2, #3\n"
        "	adds r0, r7, r2\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1a\n"
        "	lsrs r0, r0, #0x1a\n"
        "	movs r1, #1\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	bne .L0804F860\n"
        "	b .L0804F99C\n"
        ".L0804F860:\n"
        "	mov r3, sl\n"
        "	cmp r3, #0\n"
        "	bne .L0804F868\n"
        "	b .L0804F99C\n"
        ".L0804F868:\n"
        "	mov r0, sl\n"
        "	bl AudioPlayer_IsPlaying\n"
        "	lsls r0, r0, #0x18\n"
        "	cmp r0, #0\n"
        "	beq .L0804F876\n"
        "	b .L0804F99C\n"
        ".L0804F876:\n"
        "	mov r0, sl\n"
        "	movs r1, #0xc8\n"
        "	bl AudioPlayer_StartSong\n"
        "	b .L0804F99C\n"
        ".L0804F880:\n"
        "	ldrb r0, [r7, #0xc]\n"
        "	adds r1, r0, #0\n"
        "	cmp r1, #0\n"
        "	bne .L0804F88C\n"
        "	str r1, [r7, #8]\n"
        "	b .L0804F99C\n"
        ".L0804F88C:\n"
        "	subs r0, #1\n"
        "	strb r0, [r7, #0xc]\n"
        "	b .L0804F99C\n"
        ".L0804F892:\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0xec\n"
        "	adds r1, r7, #0\n"
        "	adds r1, #0xd0\n"
        "	mov r2, sp\n"
        "	bl UpdateMessageScript\n"
        "	cmp r0, #1\n"
        "	beq .L0804F8B8\n"
        "	cmp r0, #1\n"
        "	bgt .L0804F8AE\n"
        "	cmp r0, #0\n"
        "	beq .L0804F8B4\n"
        "	b .L0804F8D8\n"
        ".L0804F8AE:\n"
        "	cmp r0, #2\n"
        "	beq .L0804F8BC\n"
        "	b .L0804F8D8\n"
        ".L0804F8B4:\n"
        "	movs r0, #3\n"
        "	b .L0804F8D6\n"
        ".L0804F8B8:\n"
        "	movs r0, #4\n"
        "	b .L0804F8D6\n"
        ".L0804F8BC:\n"
        "	ldr r0, [r7, #8]\n"
        "	cmp r0, #5\n"
        "	beq .L0804F8D8\n"
        "	movs r4, #0xe0\n"
        "	lsls r4, r4, #1\n"
        "	adds r0, r7, r4\n"
        "	movs r5, #0xc8\n"
        "	lsls r5, r5, #1\n"
        "	adds r1, r7, r5\n"
        "	movs r2, #0\n"
        "	bl func_0805E850\n"
        "	movs r0, #5\n"
        ".L0804F8D6:\n"
        "	str r0, [r7, #8]\n"
        ".L0804F8D8:\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0xeb\n"
        "	ldrb r1, [r0]\n"
        "	adds r4, r0, #0\n"
        "	cmp r1, #0\n"
        "	beq .L0804F99C\n"
        "	movs r6, #0xaa\n"
        "	lsls r6, r6, #3\n"
        "	adds r0, r7, r6\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1a\n"
        "	lsrs r0, r0, #0x1a\n"
        "	movs r1, #4\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L0804F904\n"
        "	mov r0, sl\n"
        "	cmp r0, #0\n"
        "	beq .L0804F904\n"
        "	movs r1, #0xc9\n"
        "	bl AudioPlayer_StartSongIfStoppedOrChanged\n"
        ".L0804F904:\n"
        "	movs r0, #0\n"
        "	strb r0, [r4]\n"
        "	b .L0804F99C\n"
        ".L0804F90A:\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0xd0\n"
        "	ldrb r0, [r0, #0x1a]\n"
        "	cmp r0, #0\n"
        "	bne .L0804F99C\n"
        "	movs r0, #1\n"
        "	ands r3, r0\n"
        "	cmp r3, #0\n"
        "	beq .L0804F944\n"
        "	movs r0, #3\n"
        "	str r0, [r7, #8]\n"
        "	movs r1, #0xaa\n"
        "	lsls r1, r1, #3\n"
        "	adds r0, r7, r1\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1a\n"
        "	lsrs r0, r0, #0x1a\n"
        "	movs r1, #0x20\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L0804F99C\n"
        "	mov r2, sl\n"
        "	cmp r2, #0\n"
        "	beq .L0804F99C\n"
        "	mov r0, sl\n"
        "	movs r1, #0xc5\n"
        "	bl AudioPlayer_StartSong\n"
        "	b .L0804F99C\n"
        ".L0804F944:\n"
        "	lsls r3, r6, #0x18\n"
        "	lsrs r3, r3, #0x1f\n"
        "	lsls r2, r6, #0x19\n"
        "	lsrs r2, r2, #0x1f\n"
        "	lsls r1, r6, #0x1a\n"
        "	lsrs r1, r1, #0x1f\n"
        "	lsls r0, r6, #0x1b\n"
        "	lsrs r0, r0, #0x1f\n"
        "	eors r3, r2\n"
        "	eors r1, r0\n"
        "	cmp r3, r1\n"
        "	beq .L0804F99C\n"
        "	movs r3, #0xac\n"
        "	lsls r3, r3, #1\n"
        "	adds r4, r7, r3\n"
        "	ldr r5, [r4]\n"
        "	movs r1, #0xae\n"
        "	lsls r1, r1, #1\n"
        "	adds r0, r7, r1\n"
        "	ldr r0, [r0]\n"
        "	adds r1, r5, #0\n"
        "	adds r2, r6, #0\n"
        "	bl UpdateMessageChoiceSelection\n"
        "	str r0, [r4]\n"
        "	cmp r0, r5\n"
        "	beq .L0804F99C\n"
        "	movs r2, #0xaa\n"
        "	lsls r2, r2, #3\n"
        "	adds r0, r7, r2\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1a\n"
        "	lsrs r0, r0, #0x1a\n"
        "	movs r1, #0x10\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L0804F99C\n"
        "	mov r3, sl\n"
        "	cmp r3, #0\n"
        "	beq .L0804F99C\n"
        "	mov r0, sl\n"
        "	movs r1, #0xcb\n"
        "	bl AudioPlayer_StartSong\n"
        ".L0804F99C:\n"
        "	adds r3, r7, #0\n"
        "	adds r3, #0x20\n"
        "	movs r2, #0\n"
        "	adds r1, r7, #0\n"
        "	adds r1, #0x30\n"
        "	ldr r0, [r3, #0xc]\n"
        "	cmp r0, r1\n"
        "	bne .L0804F9AE\n"
        "	movs r2, #1\n"
        ".L0804F9AE:\n"
        "	cmp r2, #0\n"
        "	bne .L0804F9C0\n"
        "	ldr r4, [sp, #0xd8]\n"
        "	ldr r0, [r4, #8]\n"
        "	ldr r2, [r0, #0x1c]\n"
        "	adds r0, r4, #0\n"
        "	adds r1, r3, #0\n"
        "	bl _call_via_r2\n"
        ".L0804F9C0:\n"
        "	ldr r0, [r7, #8]\n"
        "	cmp r0, #0\n"
        "	bne .L0804F9CA\n"
        "	bl sub_08050342\n"
        ".L0804F9CA:\n"
        "	cmp r0, #6\n"
        "	beq .L0804F9E2\n"
        "	mov r5, sp\n"
        "	adds r5, #0xc\n"
        "	str r5, [sp, #0x90]\n"
        "	cmp r0, #5\n"
        "	beq .L0804F9DA\n"
        "	b .L0804FB8A\n"
        ".L0804F9DA:\n"
        "	ldrb r0, [r7, #0xd]\n"
        "	cmp r0, #0\n"
        "	bne .L0804F9E2\n"
        "	b .L0804FB8A\n"
        ".L0804F9E2:\n"
        "	movs r6, #0xe0\n"
        "	lsls r6, r6, #1\n"
        "	adds r4, r7, r6\n"
        "	adds r0, r4, #0\n"
        "	bl func_0805E8F0\n"
        "	mov r8, r0\n"
        "	add r5, sp, #0xc\n"
        "	ldr r1, [r4]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r4, #0xc]\n"
        "	movs r4, #0xe2\n"
        "	lsls r4, r4, #1\n"
        "	adds r0, r7, r4\n"
        "	lsls r2, r2, #2\n"
        "	ldr r0, [r0]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	adds r0, r5, #0\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	mov r6, r8\n"
        "	lsls r0, r6, #0x1e\n"
        "	str r5, [sp, #0x90]\n"
        "	movs r1, #0x18\n"
        "	adds r1, r1, r7\n"
        "	mov sb, r1\n"
        "	cmp r0, #0\n"
        "	bge .L0804FA6A\n"
        "	ldr r5, [sp, #0x14]\n"
        "	ldr r1, [r1, #4]\n"
        "	mov r0, sb\n"
        "	bl TileHandle_GetTileIndex\n"
        "	adds r2, r0, #0\n"
        "	add r1, sp, #0x14\n"
        "	ldr r0, [sp, #0x14]\n"
        "	movs r3, #0\n"
        "	cmp r0, #0\n"
        "	beq .L0804FA36\n"
        "	ldrh r3, [r1, #4]\n"
        ".L0804FA36:\n"
        "	adds r4, r7, #0\n"
        "	adds r4, #0x3c\n"
        "	lsls r2, r2, #5\n"
        "	ldr r6, .L0804FAC8 @ =0x06010000\n"
        "	adds r2, r2, r6\n"
        "	add r0, sp, #0x2c\n"
        "	adds r1, r5, #0\n"
        "	bl DmaCommand_InitializeCopy\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	add r6, sp, #0x2c\n"
        "	cmp r0, #7\n"
        "	bhi .L0804FA6A\n"
        "	lsls r0, r0, #4\n"
        "	adds r0, #4\n"
        "	adds r0, r4, r0\n"
        "	cmp r0, #0\n"
        "	beq .L0804FA64\n"
        "	adds r1, r6, #0\n"
        "	ldm r1!, {r2, r3, r4}\n"
        "	stm r0!, {r2, r3, r4}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L0804FA64:\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	adds r0, #1\n"
        "	str r0, [r7, #0x3c]\n"
        ".L0804FA6A:\n"
        "	ldr r0, [sp, #0xc]\n"
        "	ldr r1, [r0, #4]\n"
        "	ldr r0, [r0]\n"
        "	str r0, [sp, #0x58]\n"
        "	str r1, [sp, #0x5c]\n"
        "	ldr r0, [r7, #8]\n"
        "	cmp r0, #6\n"
        "	bne .L0804FAD8\n"
        "	movs r5, #0xae\n"
        "	lsls r5, r5, #1\n"
        "	adds r0, r7, r5\n"
        "	ldr r0, [r0]\n"
        "	movs r6, #0xac\n"
        "	lsls r6, r6, #1\n"
        "	adds r1, r7, r6\n"
        "	ldr r1, [r1]\n"
        "	bl GetMessageChoicePosition\n"
        "	add r4, sp, #0x58\n"
        "	ldrb r3, [r4]\n"
        "	adds r3, #0x73\n"
        "	lsls r2, r0, #0x1e\n"
        "	lsrs r2, r2, #0x1e\n"
        "	lsls r1, r2, #4\n"
        "	adds r1, r1, r2\n"
        "	adds r3, r3, r1\n"
        "	lsls r3, r3, #0x18\n"
        "	lsrs r3, r3, #0x18\n"
        "	ldr r1, .L0804FACC @ =0xFFFFFF00\n"
        "	ldr r2, [sp, #0x58]\n"
        "	ands r2, r1\n"
        "	orrs r2, r3\n"
        "	lsls r1, r2, #7\n"
        "	lsrs r1, r1, #0x17\n"
        "	adds r1, #8\n"
        "	lsls r0, r0, #0x19\n"
        "	lsrs r0, r0, #0x1b\n"
        "	lsls r0, r0, #3\n"
        "	adds r1, r1, r0\n"
        "	ldr r0, .L0804FAD0 @ =0x000001FF\n"
        "	ands r1, r0\n"
        "	lsls r1, r1, #0x10\n"
        "	ldr r0, .L0804FAD4 @ =0xFE00FFFF\n"
        "	ands r0, r2\n"
        "	orrs r0, r1\n"
        "	str r0, [sp, #0x58]\n"
        "	b .L0804FB32\n"
        "	.align 2, 0\n"
        ".L0804FAC8: .4byte 0x06010000\n"
        ".L0804FACC: .4byte 0xFFFFFF00\n"
        ".L0804FAD0: .4byte 0x000001FF\n"
        ".L0804FAD4: .4byte 0xFE00FFFF\n"
        ".L0804FAD8:\n"
        "	ldr r3, [sp, #0x58]\n"
        "	lsls r0, r3, #7\n"
        "	lsrs r0, r0, #0x17\n"
        "	adds r0, #0xec\n"
        "	ldr r1, .L0804FCC4 @ =0x000001FF\n"
        "	ands r0, r1\n"
        "	lsls r0, r0, #0x10\n"
        "	ldr r2, .L0804FCC8 @ =0xFE00FFFF\n"
        "	ands r2, r3\n"
        "	orrs r2, r0\n"
        "	str r2, [sp, #0x58]\n"
        "	add r3, sp, #0x58\n"
        "	ldrb r0, [r3]\n"
        "	adds r0, #0xa0\n"
        "	lsls r0, r0, #0x18\n"
        "	lsrs r0, r0, #0x18\n"
        "	ldr r1, .L0804FCCC @ =0xFFFFFF00\n"
        "	ands r1, r2\n"
        "	orrs r1, r0\n"
        "	str r1, [sp, #0x58]\n"
        "	mov r1, r8\n"
        "	lsls r0, r1, #0x1f\n"
        "	adds r4, r3, #0\n"
        "	cmp r0, #0\n"
        "	bne .L0804FB32\n"
        "	lsls r0, r1, #0x1e\n"
        "	cmp r0, #0\n"
        "	bge .L0804FB32\n"
        "	movs r2, #0xaa\n"
        "	lsls r2, r2, #3\n"
        "	adds r0, r7, r2\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1a\n"
        "	lsrs r0, r0, #0x1a\n"
        "	movs r1, #8\n"
        "	ands r0, r1\n"
        "	cmp r0, #0\n"
        "	beq .L0804FB32\n"
        "	mov r3, sl\n"
        "	cmp r3, #0\n"
        "	beq .L0804FB32\n"
        "	mov r0, sl\n"
        "	movs r1, #0xca\n"
        "	bl AudioPlayer_StartSong\n"
        ".L0804FB32:\n"
        "	adds r0, r7, #0\n"
        "	adds r0, #0x10\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #0x10\n"
        "	lsrs r0, r0, #0x10\n"
        "	movs r1, #0xf\n"
        "	ands r0, r1\n"
        "	lsls r0, r0, #0xc\n"
        "	ldr r2, .L0804FCD0 @ =0xFFFF0FFF\n"
        "	ldr r1, [r4, #4]\n"
        "	ands r1, r2\n"
        "	orrs r1, r0\n"
        "	str r1, [r4, #4]\n"
        "	mov r5, sb\n"
        "	ldr r1, [r5, #4]\n"
        "	mov r0, sb\n"
        "	bl TileHandle_GetTileIndex\n"
        "	lsls r0, r0, #0x16\n"
        "	lsrs r0, r0, #0x16\n"
        "	ldr r2, .L0804FCD4 @ =0xFFFFFC00\n"
        "	ldr r1, [r4, #4]\n"
        "	ands r1, r2\n"
        "	orrs r1, r0\n"
        "	str r1, [r4, #4]\n"
        "	movs r0, #0x80\n"
        "	lsls r0, r0, #5\n"
        "	ldr r1, [sp, #0x58]\n"
        "	orrs r1, r0\n"
        "	str r1, [sp, #0x58]\n"
        "	ldr r6, [sp, #0x78]\n"
        "	ldrb r2, [r6]\n"
        "	cmp r2, #0x7f\n"
        "	bhi .L0804FB8A\n"
        "	lsls r0, r2, #3\n"
        "	adds r0, #4\n"
        "	adds r0, r6, r0\n"
        "	str r1, [r0]\n"
        "	ldrh r1, [r4, #4]\n"
        "	strh r1, [r0, #4]\n"
        "	adds r0, r2, #1\n"
        "	strb r0, [r6]\n"
        ".L0804FB8A:\n"
        "	movs r6, #0\n"
        "	ldrb r2, [r7]\n"
        "	lsls r5, r2, #0x1e\n"
        "	lsrs r5, r5, #0x1e\n"
        "	movs r0, #0x80\n"
        "	lsls r0, r0, #1\n"
        "	lsls r0, r5\n"
        "	movs r3, #0xc0\n"
        "	lsls r3, r3, #7\n"
        "	adds r1, r3, #0\n"
        "	orrs r0, r1\n"
        "	ldr r4, [sp, #0x7c]\n"
        "	ldrh r1, [r4]\n"
        "	orrs r0, r1\n"
        "	strh r0, [r4]\n"
        "	lsls r3, r5, #1\n"
        "	lsls r4, r5, #2\n"
        "	adds r3, #8\n"
        "	ldr r0, [sp, #0x7c]\n"
        "	adds r3, r0, r3\n"
        "	ldrh r1, [r3]\n"
        "	movs r0, #0x73\n"
        "	ands r1, r0\n"
        "	lsls r2, r2, #0x19\n"
        "	lsrs r2, r2, #0x1b\n"
        "	lsls r2, r2, #8\n"
        "	ldrh r0, [r7]\n"
        "	lsls r0, r0, #0x17\n"
        "	lsrs r0, r0, #0x1e\n"
        "	lsls r0, r0, #2\n"
        "	orrs r2, r0\n"
        "	orrs r1, r2\n"
        "	ldr r2, [sp, #0x90]\n"
        "	strh r1, [r2]\n"
        "	strh r1, [r3]\n"
        "	strh r6, [r2]\n"
        "	adds r0, r4, #0\n"
        "	adds r0, #0x10\n"
        "	ldr r3, [sp, #0x7c]\n"
        "	adds r0, r3, r0\n"
        "	strh r6, [r0]\n"
        "	ldr r6, .L0804FCD8 @ =0x0000FFB0\n"
        "	adds r0, r6, #0\n"
        "	strh r0, [r2]\n"
        "	adds r4, #0x12\n"
        "	adds r4, r3, r4\n"
        "	strh r0, [r4]\n"
        "	movs r1, #0x3f\n"
        "	strh r1, [r2]\n"
        "	adds r2, r3, #0\n"
        "	adds r2, #0x48\n"
        "	strh r1, [r2]\n"
        "	movs r0, #1\n"
        "	lsls r0, r5\n"
        "	bics r1, r0\n"
        "	ldr r0, [sp, #0x90]\n"
        "	strh r1, [r0]\n"
        "	adds r0, r3, #0\n"
        "	adds r0, #0x4a\n"
        "	strh r1, [r0]\n"
        "	ldrb r6, [r7, #0xc]\n"
        "	str r2, [sp, #0xa4]\n"
        "	str r0, [sp, #0xa8]\n"
        "	cmp r6, #8\n"
        "	bhi .L0804FC0E\n"
        "	b .L08050270\n"
        ".L0804FC0E:\n"
        "	adds r1, r7, #0\n"
        "	adds r1, #0xd0\n"
        "	str r1, [sp, #0x80]\n"
        "	ldr r0, [r1, #4]\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	ldr r2, [sp, #0x7c]\n"
        "	adds r2, #0x40\n"
        "	str r2, [sp, #0x94]\n"
        "	ldr r3, [sp, #0x7c]\n"
        "	adds r3, #0x44\n"
        "	str r3, [sp, #0x9c]\n"
        "	ldr r4, [sp, #0x7c]\n"
        "	adds r4, #0x42\n"
        "	str r4, [sp, #0x98]\n"
        "	ldr r5, [sp, #0x7c]\n"
        "	adds r5, #0x46\n"
        "	str r5, [sp, #0xa0]\n"
        "	adds r6, r7, #0\n"
        "	adds r6, #0xc0\n"
        "	str r6, [sp, #0xb0]\n"
        "	cmp r0, #0\n"
        "	bge .L0804FC40\n"
        "	b .L0804FD66\n"
        ".L0804FC40:\n"
        "	movs r1, #0\n"
        "	movs r2, #0x6b\n"
        "	mov sl, r2\n"
        "	mov r3, sp\n"
        "	adds r3, #0x68\n"
        "	str r3, [sp, #0xac]\n"
        "	lsls r0, r0, #4\n"
        "	str r0, [sp, #0x88]\n"
        ".L0804FC50:\n"
        "	ldr r4, [sp, #0x80]\n"
        "	ldrb r0, [r4, #0x18]\n"
        "	adds r0, r1, r0\n"
        "	cmp r0, #2\n"
        "	ble .L0804FC5C\n"
        "	subs r0, #3\n"
        ".L0804FC5C:\n"
        "	lsls r0, r0, #2\n"
        "	ldr r5, [sp, #0x80]\n"
        "	adds r0, r0, r5\n"
        "	ldr r0, [r0, #8]\n"
        "	movs r6, #8\n"
        "	mov sb, r6\n"
        "	adds r1, #1\n"
        "	str r1, [sp, #0x84]\n"
        "	mov r1, sl\n"
        "	adds r1, #0x11\n"
        "	str r1, [sp, #0x8c]\n"
        "	ldr r4, [sp, #0xac]\n"
        "	adds r6, r0, #4\n"
        "	adds r5, r0, #0\n"
        "	movs r2, #6\n"
        "	mov r8, r2\n"
        ".L0804FC7C:\n"
        "	movs r0, #0\n"
        "	movs r1, #0\n"
        "	str r0, [sp, #0x60]\n"
        "	str r1, [sp, #0x64]\n"
        "	movs r0, #0x80\n"
        "	lsls r0, r0, #5\n"
        "	ldr r2, [sp, #0x60]\n"
        "	orrs r2, r0\n"
        "	ldr r0, .L0804FCDC @ =0xFFFF3FFF\n"
        "	ands r2, r0\n"
        "	movs r0, #0x80\n"
        "	lsls r0, r0, #7\n"
        "	orrs r2, r0\n"
        "	ldr r0, .L0804FCE0 @ =0x3FFFFFFF\n"
        "	ands r2, r0\n"
        "	movs r0, #0x80\n"
        "	lsls r0, r0, #0x18\n"
        "	orrs r2, r0\n"
        "	str r2, [sp, #0x60]\n"
        "	ldr r1, [r5, #8]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	bge .L0804FCE4\n"
        "	adds r0, r6, #0\n"
        "	bl TileHandle_GetTileIndex\n"
        "	lsls r0, r0, #0x16\n"
        "	lsrs r0, r0, #0x16\n"
        "	ldr r3, .L0804FCD4 @ =0xFFFFFC00\n"
        "	add r2, sp, #0x60\n"
        "	ldr r1, [r2, #4]\n"
        "	ands r1, r3\n"
        "	orrs r1, r0\n"
        "	str r1, [r2, #4]\n"
        "	b .L0804FCF0\n"
        "	.align 2, 0\n"
        ".L0804FCC4: .4byte 0x000001FF\n"
        ".L0804FCC8: .4byte 0xFE00FFFF\n"
        ".L0804FCCC: .4byte 0xFFFFFF00\n"
        ".L0804FCD0: .4byte 0xFFFF0FFF\n"
        ".L0804FCD4: .4byte 0xFFFFFC00\n"
        ".L0804FCD8: .4byte 0x0000FFB0\n"
        ".L0804FCDC: .4byte 0xFFFF3FFF\n"
        ".L0804FCE0: .4byte 0x3FFFFFFF\n"
        ".L0804FCE4:\n"
        "	ldr r0, .L08050060 @ =0xFFFFFCFF\n"
        "	ands r0, r2\n"
        "	movs r1, #0x80\n"
        "	lsls r1, r1, #2\n"
        "	orrs r0, r1\n"
        "	str r0, [sp, #0x60]\n"
        ".L0804FCF0:\n"
        "	ldr r0, [sp, #0x60]\n"
        "	ldr r1, [sp, #0x64]\n"
        "	str r0, [sp, #0x68]\n"
        "	str r1, [sp, #0x6c]\n"
        "	mov r3, sl\n"
        "	lsls r1, r3, #0x18\n"
        "	lsrs r1, r1, #0x18\n"
        "	ldr r2, .L08050064 @ =0xFFFFFF00\n"
        "	ldr r0, [sp, #0x68]\n"
        "	ands r0, r2\n"
        "	orrs r0, r1\n"
        "	str r0, [sp, #0x68]\n"
        "	ldr r1, .L08050068 @ =0x000001FF\n"
        "	adds r0, r1, #0\n"
        "	mov r2, sb\n"
        "	ands r2, r0\n"
        "	ldrh r0, [r4, #2]\n"
        "	ldr r3, .L0805006C @ =0xFFFFFE00\n"
        "	adds r1, r3, #0\n"
        "	ands r0, r1\n"
        "	orrs r0, r2\n"
        "	strh r0, [r4, #2]\n"
        "	ldrb r1, [r4, #5]\n"
        "	movs r0, #0xf\n"
        "	ands r0, r1\n"
        "	ldr r1, [sp, #0x88]\n"
        "	orrs r0, r1\n"
        "	strb r0, [r4, #5]\n"
        "	ldr r3, [sp, #0x78]\n"
        "	ldrb r2, [r3]\n"
        "	cmp r2, #0x7f\n"
        "	bhi .L0804FD46\n"
        "	lsls r0, r2, #3\n"
        "	adds r0, #4\n"
        "	adds r0, r3, r0\n"
        "	ldr r1, [sp, #0x68]\n"
        "	str r1, [r0]\n"
        "	ldr r3, [sp, #0xac]\n"
        "	ldrh r1, [r3, #4]\n"
        "	strh r1, [r0, #4]\n"
        "	adds r0, r2, #1\n"
        "	ldr r1, [sp, #0x78]\n"
        "	strb r0, [r1]\n"
        ".L0804FD46:\n"
        "	adds r6, #0x10\n"
        "	adds r5, #0x10\n"
        "	movs r2, #1\n"
        "	rsbs r2, r2, #0\n"
        "	add r8, r2\n"
        "	movs r3, #0x20\n"
        "	add sb, r3\n"
        "	mov r0, r8\n"
        "	cmp r0, #0\n"
        "	bge .L0804FC7C\n"
        "	ldr r1, [sp, #0x84]\n"
        "	ldr r2, [sp, #0x8c]\n"
        "	mov sl, r2\n"
        "	cmp r1, #2\n"
        "	bgt .L0804FD66\n"
        "	b .L0804FC50\n"
        ".L0804FD66:\n"
        "	ldr r3, [sp, #0xd8]\n"
        "	ldr r0, [r3, #8]\n"
        "	movs r4, #0x90\n"
        "	lsls r4, r4, #1\n"
        "	adds r1, r7, r4\n"
        "	ldr r2, [r0, #0x10]\n"
        "	adds r0, r3, #0\n"
        "	bl _call_via_r2\n"
        "	movs r0, #0xf0\n"
        "	ldr r5, [sp, #0x90]\n"
        "	strh r0, [r5]\n"
        "	ldr r6, [sp, #0x94]\n"
        "	strh r0, [r6]\n"
        "	ldr r1, .L08050070 @ =0x000068A0\n"
        "	adds r0, r1, #0\n"
        "	strh r0, [r5]\n"
        "	ldr r2, [sp, #0x9c]\n"
        "	strh r0, [r2]\n"
        "	movs r3, #0xee\n"
        "	lsls r3, r3, #1\n"
        "	adds r0, r7, r3\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1f\n"
        "	cmp r0, #0\n"
        "	bne .L0804FD9C\n"
        "	b .L08050040\n"
        ".L0804FD9C:\n"
        "	adds r4, #0xb4\n"
        "	adds r4, r4, r7\n"
        "	mov sb, r4\n"
        "	ldr r1, [r4, #4]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	blt .L0804FDAE\n"
        "	b .L08050040\n"
        ".L0804FDAE:\n"
        "	movs r5, #0xf4\n"
        "	lsls r5, r5, #1\n"
        "	adds r0, r7, r5\n"
        "	ldr r1, [r0, #4]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	blt .L0804FDC0\n"
        "	b .L08050040\n"
        ".L0804FDC0:\n"
        "	movs r6, #0xa0\n"
        "	lsls r6, r6, #3\n"
        "	adds r0, r7, r6\n"
        "	ldrb r0, [r0]\n"
        "	add r6, sp, #0x2c\n"
        "	cmp r0, #0\n"
        "	bne .L0804FDD0\n"
        "	b .L0804FF12\n"
        ".L0804FDD0:\n"
        "	movs r1, #0xa9\n"
        "	lsls r1, r1, #3\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0, #4]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	blt .L0804FDE2\n"
        "	b .L0804FF12\n"
        ".L0804FDE2:\n"
        "	ldr r2, .L08050074 @ =0x00000534\n"
        "	adds r4, r7, r2\n"
        "	adds r0, r4, #0\n"
        "	bl func_0805E8F0\n"
        "	adds r5, r0, #0\n"
        "	ldr r1, [r4]\n"
        "	ldr r3, [r1]\n"
        "	ldrh r2, [r4, #0xc]\n"
        "	movs r4, #0xa7\n"
        "	lsls r4, r4, #3\n"
        "	adds r0, r7, r4\n"
        "	lsls r2, r2, #2\n"
        "	ldr r0, [r0]\n"
        "	adds r0, r0, r2\n"
        "	ldrh r2, [r0]\n"
        "	ldr r0, [sp, #0x90]\n"
        "	ldr r3, [r3, #0x10]\n"
        "	bl _call_via_r3\n"
        "	lsls r5, r5, #0x1e\n"
        "	cmp r5, #0\n"
        "	bge .L0804FEBC\n"
        "	add r0, sp, #0x14\n"
        "	ldr r5, [sp, #0x14]\n"
        "	mov r8, r5\n"
        "	movs r3, #0\n"
        "	cmp r5, #0\n"
        "	beq .L0804FE1E\n"
        "	ldrh r3, [r0, #4]\n"
        ".L0804FE1E:\n"
        "	adds r5, r3, #0\n"
        "	movs r0, #0x80\n"
        "	lsls r0, r0, #1\n"
        "	cmp r5, r0\n"
        "	bls .L0804FE2A\n"
        "	adds r5, r0, #0\n"
        ".L0804FE2A:\n"
        "	mov r0, sb\n"
        "	ldr r1, [r0, #4]\n"
        "	bl TileHandle_GetTileIndex\n"
        "	adds r2, r0, #0\n"
        "	adds r4, r7, #0\n"
        "	adds r4, #0x3c\n"
        "	lsls r2, r2, #5\n"
        "	ldr r1, .L08050078 @ =0x06010F00\n"
        "	adds r2, r2, r1\n"
        "	adds r0, r6, #0\n"
        "	mov r1, r8\n"
        "	adds r3, r5, #0\n"
        "	bl DmaCommand_InitializeCopy\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	cmp r0, #7\n"
        "	bhi .L0804FE68\n"
        "	lsls r0, r0, #4\n"
        "	adds r0, #4\n"
        "	adds r0, r4, r0\n"
        "	cmp r0, #0\n"
        "	beq .L0804FE62\n"
        "	adds r1, r6, #0\n"
        "	ldm r1!, {r2, r3, r5}\n"
        "	stm r0!, {r2, r3, r5}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L0804FE62:\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	adds r0, #1\n"
        "	str r0, [r7, #0x3c]\n"
        ".L0804FE68:\n"
        "	add r0, sp, #0x1c\n"
        "	ldr r1, [sp, #0x1c]\n"
        "	mov r8, r1\n"
        "	movs r3, #0\n"
        "	cmp r1, #0\n"
        "	beq .L0804FE76\n"
        "	ldrh r3, [r0, #4]\n"
        ".L0804FE76:\n"
        "	adds r5, r3, #0\n"
        "	cmp r5, #0x20\n"
        "	bls .L0804FE7E\n"
        "	movs r5, #0x20\n"
        ".L0804FE7E:\n"
        "	movs r2, #0xa9\n"
        "	lsls r2, r2, #3\n"
        "	adds r0, r7, r2\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	adds r2, r0, #0\n"
        "	lsls r2, r2, #5\n"
        "	ldr r3, .L0805007C @ =0x05000200\n"
        "	adds r2, r2, r3\n"
        "	add r0, sp, #0x2c\n"
        "	mov r1, r8\n"
        "	adds r3, r5, #0\n"
        "	bl DmaCommand_InitializeCopy\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	cmp r0, #7\n"
        "	bhi .L0804FEBC\n"
        "	lsls r0, r0, #4\n"
        "	adds r0, #4\n"
        "	adds r0, r4, r0\n"
        "	cmp r0, #0\n"
        "	beq .L0804FEB6\n"
        "	adds r1, r6, #0\n"
        "	ldm r1!, {r2, r4, r5}\n"
        "	stm r0!, {r2, r4, r5}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L0804FEB6:\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	adds r0, #1\n"
        "	str r0, [r7, #0x3c]\n"
        ".L0804FEBC:\n"
        "	add r4, sp, #0x3c\n"
        "	movs r1, #0\n"
        "	movs r0, #0\n"
        "	strh r0, [r4, #4]\n"
        "	strh r0, [r4, #6]\n"
        "	strh r0, [r4, #8]\n"
        "	str r0, [r4, #0xc]\n"
        "	strb r1, [r4, #0x10]\n"
        "	strb r1, [r4, #0x11]\n"
        "	str r0, [r4, #0x14]\n"
        "	strb r1, [r4, #0x18]\n"
        "	movs r0, #0x34\n"
        "	strh r0, [r4]\n"
        "	movs r0, #0x5c\n"
        "	strh r0, [r4, #2]\n"
        "	movs r3, #0xea\n"
        "	lsls r3, r3, #1\n"
        "	adds r0, r7, r3\n"
        "	ldr r1, [r0, #4]\n"
        "	bl TileHandle_GetTileIndex\n"
        "	adds r0, #0x78\n"
        "	strh r0, [r4, #6]\n"
        "	movs r5, #0xa9\n"
        "	lsls r5, r5, #3\n"
        "	adds r0, r7, r5\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	strh r0, [r4, #4]\n"
        "	movs r0, #1\n"
        "	strb r0, [r4, #0x18]\n"
        "	ldr r0, [sp, #0xc]\n"
        "	adds r1, r0, #0\n"
        "	movs r2, #0\n"
        "	cmp r1, #0\n"
        "	beq .L0804FF0A\n"
        "	ldr r0, [sp, #0x90]\n"
        "	ldrh r2, [r0, #4]\n"
        ".L0804FF0A:\n"
        "	ldr r0, [sp, #0x78]\n"
        "	adds r3, r4, #0\n"
        "	bl func_0805E99C\n"
        ".L0804FF12:\n"
        "	movs r2, #0xf2\n"
        "	lsls r2, r2, #1\n"
        "	adds r1, r7, r2\n"
        "	ldr r0, [sp, #0x90]\n"
        "	bl CopyMessagePortraitClips\n"
        "	movs r3, #0xee\n"
        "	lsls r3, r3, #1\n"
        "	adds r0, r7, r3\n"
        "	ldrb r0, [r0]\n"
        "	lsls r0, r0, #0x1e\n"
        "	cmp r0, #0\n"
        "	bge .L0804FFEC\n"
        "	add r0, sp, #0x14\n"
        "	ldr r4, [sp, #0x14]\n"
        "	mov r8, r4\n"
        "	movs r3, #0\n"
        "	cmp r4, #0\n"
        "	beq .L0804FF3A\n"
        "	ldrh r3, [r0, #4]\n"
        ".L0804FF3A:\n"
        "	adds r5, r3, #0\n"
        "	movs r0, #0xc0\n"
        "	lsls r0, r0, #4\n"
        "	cmp r5, r0\n"
        "	bls .L0804FF46\n"
        "	adds r5, r0, #0\n"
        ".L0804FF46:\n"
        "	movs r1, #0xea\n"
        "	lsls r1, r1, #1\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0, #4]\n"
        "	bl TileHandle_GetTileIndex\n"
        "	adds r2, r0, #0\n"
        "	adds r4, r7, #0\n"
        "	adds r4, #0x3c\n"
        "	lsls r2, r2, #5\n"
        "	ldr r3, .L08050080 @ =0x06010000\n"
        "	adds r2, r2, r3\n"
        "	add r0, sp, #0x2c\n"
        "	mov r1, r8\n"
        "	adds r3, r5, #0\n"
        "	bl DmaCommand_InitializeCopy\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	cmp r0, #7\n"
        "	bhi .L0804FF88\n"
        "	lsls r0, r0, #4\n"
        "	adds r0, #4\n"
        "	adds r0, r4, r0\n"
        "	cmp r0, #0\n"
        "	beq .L0804FF82\n"
        "	adds r1, r6, #0\n"
        "	ldm r1!, {r2, r3, r5}\n"
        "	stm r0!, {r2, r3, r5}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L0804FF82:\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	adds r0, #1\n"
        "	str r0, [r7, #0x3c]\n"
        ".L0804FF88:\n"
        "	add r0, sp, #0x1c\n"
        "	ldr r5, [sp, #0x1c]\n"
        "	mov r8, r5\n"
        "	movs r3, #0\n"
        "	cmp r5, #0\n"
        "	beq .L0804FF96\n"
        "	ldrh r3, [r0, #4]\n"
        ".L0804FF96:\n"
        "	adds r5, r3, #0\n"
        "	cmp r5, #0x20\n"
        "	bls .L0804FF9E\n"
        "	movs r5, #0x20\n"
        ".L0804FF9E:\n"
        "	movs r1, #0xf4\n"
        "	lsls r1, r1, #1\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	adds r2, r0, #0\n"
        "	lsls r2, r2, #5\n"
        "	ldr r3, .L0805007C @ =0x05000200\n"
        "	adds r2, r2, r3\n"
        "	add r0, sp, #0x2c\n"
        "	mov r1, r8\n"
        "	adds r3, r5, #0\n"
        "	bl DmaCommand_InitializeCopy\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	cmp r0, #7\n"
        "	bhi .L0804FFDC\n"
        "	lsls r0, r0, #4\n"
        "	adds r0, #4\n"
        "	adds r0, r4, r0\n"
        "	cmp r0, #0\n"
        "	beq .L0804FFD6\n"
        "	adds r1, r6, #0\n"
        "	ldm r1!, {r2, r4, r5}\n"
        "	stm r0!, {r2, r4, r5}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L0804FFD6:\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	adds r0, #1\n"
        "	str r0, [r7, #0x3c]\n"
        ".L0804FFDC:\n"
        "	movs r3, #0xee\n"
        "	lsls r3, r3, #1\n"
        "	adds r2, r7, r3\n"
        "	ldrb r1, [r2]\n"
        "	movs r0, #3\n"
        "	rsbs r0, r0, #0\n"
        "	ands r0, r1\n"
        "	strb r0, [r2]\n"
        ".L0804FFEC:\n"
        "	adds r4, r6, #0\n"
        "	movs r1, #0\n"
        "	movs r0, #0\n"
        "	strh r0, [r4, #4]\n"
        "	strh r0, [r4, #6]\n"
        "	strh r0, [r4, #8]\n"
        "	str r0, [r4, #0xc]\n"
        "	strb r1, [r4, #0x10]\n"
        "	strb r1, [r4, #0x11]\n"
        "	str r0, [r4, #0x14]\n"
        "	strb r1, [r4, #0x18]\n"
        "	movs r0, #0x28\n"
        "	strh r0, [r4]\n"
        "	movs r0, #0x68\n"
        "	strh r0, [r4, #2]\n"
        "	movs r5, #0xea\n"
        "	lsls r5, r5, #1\n"
        "	adds r0, r7, r5\n"
        "	ldr r1, [r0, #4]\n"
        "	bl TileHandle_GetTileIndex\n"
        "	strh r0, [r4, #6]\n"
        "	movs r1, #0xf4\n"
        "	lsls r1, r1, #1\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0, #4]\n"
        "	bl ResourceHandle_GetIndex\n"
        "	strh r0, [r4, #4]\n"
        "	movs r0, #1\n"
        "	strb r0, [r4, #0x18]\n"
        "	ldr r0, [sp, #0xc]\n"
        "	adds r1, r0, #0\n"
        "	movs r2, #0\n"
        "	cmp r1, #0\n"
        "	beq .L08050038\n"
        "	ldr r3, [sp, #0x90]\n"
        "	ldrh r2, [r3, #4]\n"
        ".L08050038:\n"
        "	ldr r0, [sp, #0x78]\n"
        "	adds r3, r6, #0\n"
        "	bl func_0805E99C\n"
        ".L08050040:\n"
        "	movs r4, #0xf8\n"
        "	lsls r4, r4, #1\n"
        "	adds r0, r7, r4\n"
        "	ldrb r3, [r0]\n"
        "	lsls r0, r3, #0x1f\n"
        "	cmp r0, #0\n"
        "	bne .L08050050\n"
        "	b .L08050250\n"
        ".L08050050:\n"
        "	movs r5, #0xea\n"
        "	lsls r5, r5, #1\n"
        "	adds r4, r7, r5\n"
        "	ldr r2, [r4, #4]\n"
        "	rsbs r0, r2, #0\n"
        "	orrs r0, r2\n"
        "	cmp r0, #0\n"
        "	b .L08050084\n"
        "	.align 2, 0\n"
        ".L08050060: .4byte 0xFFFFFCFF\n"
        ".L08050064: .4byte 0xFFFFFF00\n"
        ".L08050068: .4byte 0x000001FF\n"
        ".L0805006C: .4byte 0xFFFFFE00\n"
        ".L08050070: .4byte 0x000068A0\n"
        ".L08050074: .4byte 0x00000534\n"
        ".L08050078: .4byte 0x06010F00\n"
        ".L0805007C: .4byte 0x05000200\n"
        ".L08050080: .4byte 0x06010000\n"
        ".L08050084:\n"
        "	blt .L08050088\n"
        "	b .L08050250\n"
        ".L08050088:\n"
        "	ldr r6, [sp, #0xa4]\n"
        "	ldrh r0, [r6]\n"
        "	movs r5, #0xfc\n"
        "	lsls r5, r5, #6\n"
        "	adds r1, r5, #0\n"
        "	orrs r0, r1\n"
        "	strh r0, [r6]\n"
        "	ldrb r0, [r7]\n"
        "	lsls r0, r0, #0x1e\n"
        "	lsrs r0, r0, #0x1e\n"
        "	movs r1, #1\n"
        "	lsls r1, r0\n"
        "	movs r0, #0x3f\n"
        "	bics r0, r1\n"
        "	lsls r0, r0, #8\n"
        "	ldr r6, [sp, #0xa8]\n"
        "	ldrh r1, [r6]\n"
        "	orrs r0, r1\n"
        "	strh r0, [r6]\n"
        "	ldr r1, .L08050220 @ =0x000080F0\n"
        "	adds r0, r1, #0\n"
        "	ldr r5, [sp, #0x90]\n"
        "	strh r0, [r5]\n"
        "	ldr r6, [sp, #0x98]\n"
        "	strh r0, [r6]\n"
        "	ldr r1, .L08050224 @ =0x00005068\n"
        "	adds r0, r1, #0\n"
        "	strh r0, [r5]\n"
        "	ldr r5, [sp, #0xa0]\n"
        "	strh r0, [r5]\n"
        "	lsls r0, r3, #0x1e\n"
        "	movs r6, #0x10\n"
        "	adds r6, r6, r7\n"
        "	mov sl, r6\n"
        "	add r1, sp, #0x70\n"
        "	mov r8, r1\n"
        "	cmp r0, #0\n"
        "	bge .L0805014A\n"
        "	adds r0, r4, #0\n"
        "	adds r1, r2, #0\n"
        "	bl TileHandle_GetTileIndex\n"
        "	movs r2, #0\n"
        "	mov sb, r2\n"
        "	adds r4, r7, #0\n"
        "	adds r4, #0x3c\n"
        "	lsls r0, r0, #5\n"
        "	ldr r3, .L08050228 @ =0x06010C00\n"
        "	adds r3, r0, r3\n"
        "	str r3, [sp, #0xb4]\n"
        "	movs r6, #0xfc\n"
        "	lsls r6, r6, #1\n"
        "	adds r5, r7, r6\n"
        ".L080500F2:\n"
        "	add r0, sp, #0xc\n"
        "	adds r1, r5, #0\n"
        "	ldr r2, [sp, #0xb4]\n"
        "	movs r3, #0x80\n"
        "	lsls r3, r3, #1\n"
        "	bl DmaCommand_InitializeCopy\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	cmp r0, #7\n"
        "	bhi .L08050120\n"
        "	lsls r0, r0, #4\n"
        "	adds r0, #4\n"
        "	adds r0, r4, r0\n"
        "	cmp r0, #0\n"
        "	beq .L0805011A\n"
        "	ldr r1, [sp, #0x90]\n"
        "	ldm r1!, {r2, r3, r6}\n"
        "	stm r0!, {r2, r3, r6}\n"
        "	ldr r1, [r1]\n"
        "	str r1, [r0]\n"
        ".L0805011A:\n"
        "	ldr r0, [r7, #0x3c]\n"
        "	adds r0, #1\n"
        "	str r0, [r7, #0x3c]\n"
        ".L08050120:\n"
        "	ldr r0, [sp, #0xb4]\n"
        "	movs r1, #0x80\n"
        "	lsls r1, r1, #1\n"
        "	adds r0, r0, r1\n"
        "	str r0, [sp, #0xb4]\n"
        "	movs r2, #0x82\n"
        "	lsls r2, r2, #1\n"
        "	adds r5, r5, r2\n"
        "	movs r3, #1\n"
        "	add sb, r3\n"
        "	mov r6, sb\n"
        "	cmp r6, #2\n"
        "	bls .L080500F2\n"
        "	movs r0, #0xf8\n"
        "	lsls r0, r0, #1\n"
        "	adds r2, r7, r0\n"
        "	ldrb r1, [r2]\n"
        "	movs r0, #3\n"
        "	rsbs r0, r0, #0\n"
        "	ands r0, r1\n"
        "	strb r0, [r2]\n"
        ".L0805014A:\n"
        "	movs r0, #0\n"
        "	movs r1, #0\n"
        "	str r0, [sp, #0x70]\n"
        "	str r1, [sp, #0x74]\n"
        "	ldr r1, .L0805022C @ =0xFFFFFF00\n"
        "	ldr r0, [sp, #0x70]\n"
        "	ands r0, r1\n"
        "	movs r1, #0x54\n"
        "	orrs r0, r1\n"
        "	ldr r1, .L08050230 @ =0xFE00FFFF\n"
        "	ands r0, r1\n"
        "	movs r1, #0x88\n"
        "	lsls r1, r1, #0x10\n"
        "	orrs r0, r1\n"
        "	ldr r1, .L08050234 @ =0xFFFF3FFF\n"
        "	ands r0, r1\n"
        "	movs r1, #0x80\n"
        "	lsls r1, r1, #7\n"
        "	orrs r0, r1\n"
        "	ldr r1, .L08050238 @ =0x3FFFFFFF\n"
        "	ands r0, r1\n"
        "	movs r1, #0x80\n"
        "	lsls r1, r1, #0x18\n"
        "	orrs r0, r1\n"
        "	str r0, [sp, #0x70]\n"
        "	movs r1, #0xea\n"
        "	lsls r1, r1, #1\n"
        "	adds r0, r7, r1\n"
        "	ldr r1, [r0, #4]\n"
        "	bl TileHandle_GetTileIndex\n"
        "	adds r0, #0x60\n"
        "	lsls r0, r0, #0x16\n"
        "	lsrs r0, r0, #0x16\n"
        "	ldr r4, .L0805023C @ =0xFFFFFC00\n"
        "	mov r2, r8\n"
        "	ldr r1, [r2, #4]\n"
        "	ands r1, r4\n"
        "	orrs r1, r0\n"
        "	str r1, [r2, #4]\n"
        "	mov r3, sl\n"
        "	ldr r1, [r3, #4]\n"
        "	mov r0, sl\n"
        "	bl ResourceHandle_GetIndex\n"
        "	lsls r0, r0, #0x10\n"
        "	lsrs r0, r0, #0x10\n"
        "	movs r1, #0xf\n"
        "	ands r0, r1\n"
        "	lsls r0, r0, #0xc\n"
        "	ldr r2, .L08050240 @ =0xFFFF0FFF\n"
        "	mov r5, r8\n"
        "	ldr r1, [r5, #4]\n"
        "	ands r1, r2\n"
        "	orrs r1, r0\n"
        "	str r1, [r5, #4]\n"
        "	movs r1, #0x80\n"
        "	lsls r1, r1, #5\n"
        "	ldr r0, [sp, #0x70]\n"
        "	orrs r0, r1\n"
        "	str r0, [sp, #0x70]\n"
        "	movs r5, #0\n"
        "	mov r3, r8\n"
        "	ldr r6, .L08050244 @ =0xFFFFFE00\n"
        "	mov sb, r6\n"
        ".L080501CC:\n"
        "	ldr r0, [sp, #0x78]\n"
        "	ldrb r2, [r0]\n"
        "	cmp r2, #0x7f\n"
        "	bhi .L080501EA\n"
        "	lsls r1, r2, #3\n"
        "	adds r1, #4\n"
        "	adds r1, r0, r1\n"
        "	ldr r0, [sp, #0x70]\n"
        "	str r0, [r1]\n"
        "	mov r6, r8\n"
        "	ldrh r0, [r6, #4]\n"
        "	strh r0, [r1, #4]\n"
        "	adds r0, r2, #1\n"
        "	ldr r1, [sp, #0x78]\n"
        "	strb r0, [r1]\n"
        ".L080501EA:\n"
        "	ldrh r2, [r3, #2]\n"
        "	lsls r1, r2, #0x17\n"
        "	lsrs r1, r1, #0x17\n"
        "	adds r1, #0x20\n"
        "	ldr r6, .L08050248 @ =0x000001FF\n"
        "	adds r0, r6, #0\n"
        "	ands r1, r0\n"
        "	mov r0, sb\n"
        "	ands r0, r2\n"
        "	orrs r0, r1\n"
        "	strh r0, [r3, #2]\n"
        "	ldrh r2, [r3, #4]\n"
        "	lsls r1, r2, #0x16\n"
        "	lsrs r1, r1, #0x16\n"
        "	adds r1, #8\n"
        "	ldr r6, .L0805024C @ =0x000003FF\n"
        "	adds r0, r6, #0\n"
        "	ands r1, r0\n"
        "	adds r0, r4, #0\n"
        "	ands r0, r2\n"
        "	orrs r0, r1\n"
        "	strh r0, [r3, #4]\n"
        "	adds r5, #1\n"
        "	cmp r5, #2\n"
        "	bls .L080501CC\n"
        "	b .L080502DA\n"
        "	.align 2, 0\n"
        ".L08050220: .4byte 0x000080F0\n"
        ".L08050224: .4byte 0x00005068\n"
        ".L08050228: .4byte 0x06010C00\n"
        ".L0805022C: .4byte 0xFFFFFF00\n"
        ".L08050230: .4byte 0xFE00FFFF\n"
        ".L08050234: .4byte 0xFFFF3FFF\n"
        ".L08050238: .4byte 0x3FFFFFFF\n"
        ".L0805023C: .4byte 0xFFFFFC00\n"
        ".L08050240: .4byte 0xFFFF0FFF\n"
        ".L08050244: .4byte 0xFFFFFE00\n"
        ".L08050248: .4byte 0x000001FF\n"
        ".L0805024C: .4byte 0x000003FF\n"
        ".L08050250:\n"
        "	ldr r1, .L08050268 @ =0x0000F0F0\n"
        "	adds r0, r1, #0\n"
        "	ldr r2, [sp, #0x90]\n"
        "	strh r0, [r2]\n"
        "	ldr r3, [sp, #0x98]\n"
        "	strh r0, [r3]\n"
        "	ldr r4, .L0805026C @ =0x0000A0A0\n"
        "	adds r0, r4, #0\n"
        "	strh r0, [r2]\n"
        "	ldr r5, [sp, #0xa0]\n"
        "	strh r0, [r5]\n"
        "	b .L080502DA\n"
        "	.align 2, 0\n"
        ".L08050268: .4byte 0x0000F0F0\n"
        ".L0805026C: .4byte 0x0000A0A0\n"
        ".L08050270:\n"
        "	lsls r0, r6, #3\n"
        "	subs r0, r0, r6\n"
        "	lsls r0, r0, #3\n"
        "	movs r1, #9\n"
        "	bl __udivsi3\n"
        "	adds r5, r0, #0\n"
        "	lsrs r0, r5, #0x1f\n"
        "	adds r0, r5, r0\n"
        "	asrs r0, r0, #1\n"
        "	movs r4, #0x84\n"
        "	subs r4, r4, r0\n"
        "	lsls r0, r6, #4\n"
        "	subs r0, r0, r6\n"
        "	lsls r0, r0, #4\n"
        "	movs r1, #9\n"
        "	bl __udivsi3\n"
        "	lsrs r2, r0, #0x1f\n"
        "	adds r2, r0, r2\n"
        "	asrs r2, r2, #1\n"
        "	movs r1, #0x78\n"
        "	subs r1, r1, r2\n"
        "	lsls r2, r1, #8\n"
        "	adds r1, r1, r0\n"
        "	orrs r2, r1\n"
        "	ldr r6, [sp, #0x90]\n"
        "	strh r2, [r6]\n"
        "	ldr r0, [sp, #0x7c]\n"
        "	adds r0, #0x40\n"
        "	strh r2, [r0]\n"
        "	lsls r0, r4, #8\n"
        "	adds r4, r4, r5\n"
        "	orrs r0, r4\n"
        "	strh r0, [r6]\n"
        "	ldr r1, [sp, #0x7c]\n"
        "	adds r1, #0x44\n"
        "	strh r0, [r1]\n"
        "	ldr r1, .L08050300 @ =0x0000F0F0\n"
        "	adds r0, r1, #0\n"
        "	strh r0, [r6]\n"
        "	ldr r1, [sp, #0x7c]\n"
        "	adds r1, #0x42\n"
        "	strh r0, [r1]\n"
        "	ldr r2, .L08050304 @ =0x0000A0A0\n"
        "	adds r0, r2, #0\n"
        "	strh r0, [r6]\n"
        "	ldr r1, [sp, #0x7c]\n"
        "	adds r1, #0x46\n"
        "	strh r0, [r1]\n"
        "	adds r3, r7, #0\n"
        "	adds r3, #0xc0\n"
        "	str r3, [sp, #0xb0]\n"
        ".L080502DA:\n"
        "	ldr r0, [r7, #4]\n"
        "	cmp r0, #2\n"
        "	bne .L08050310\n"
        "	ldr r4, [sp, #0xa4]\n"
        "	ldrh r0, [r4]\n"
        "	ldr r5, .L08050308 @ =0x00002020\n"
        "	adds r1, r5, #0\n"
        "	orrs r0, r1\n"
        "	strh r0, [r4]\n"
        "	ldrb r0, [r7]\n"
        "	lsls r0, r0, #0x1e\n"
        "	lsrs r0, r0, #0x1e\n"
        "	movs r1, #1\n"
        "	lsls r1, r0\n"
        "	ldr r0, .L0805030C @ =0x08083F40\n"
        "	orrs r1, r0\n"
        "	ldr r6, [sp, #0x7c]\n"
        "	str r1, [r6, #0x50]\n"
        "	b .L08050332\n"
        "	.align 2, 0\n"
        ".L08050300: .4byte 0x0000F0F0\n"
        ".L08050304: .4byte 0x0000A0A0\n"
        ".L08050308: .4byte 0x00002020\n"
        ".L0805030C: .4byte 0x08083F40\n"
        ".L08050310:\n"
        "	cmp r0, #1\n"
        "	bne .L08050332\n"
        "	movs r0, #0x98\n"
        "	lsls r0, r0, #1\n"
        "	adds r3, r7, r0\n"
        "	ldr r1, [r3]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	blt .L08050332\n"
        "	ldr r1, [sp, #0xdc]\n"
        "	ldr r0, [r1, #8]\n"
        "	ldr r2, [r0, #0x10]\n"
        "	adds r0, r1, #0\n"
        "	adds r1, r3, #0\n"
        "	bl _call_via_r2\n"
        ".L08050332:\n"
        "	ldr r2, [sp, #0xd8]\n"
        "	ldr r0, [r2, #8]\n"
        "	ldr r2, [r0, #0x10]\n"
        "	ldr r0, [sp, #0xd8]\n"
        "	ldr r1, [sp, #0xb0]\n"
        "	bl _call_via_r2\n"
        "	b .L08050382\n"
        "\n"
        "	non_word_aligned_thumb_func_start sub_08050342\n"
        "sub_08050342: @ 0x08050342\n"
        "	ldrb r0, [r7]\n"
        "	lsls r0, r0, #0x1e\n"
        "	lsrs r0, r0, #0x1e\n"
        "	movs r1, #0x80\n"
        "	lsls r1, r1, #1\n"
        "	lsls r1, r0\n"
        "	movs r3, #0xc0\n"
        "	lsls r3, r3, #7\n"
        "	adds r0, r3, #0\n"
        "	orrs r1, r0\n"
        "	ldr r4, [sp, #0x7c]\n"
        "	ldrh r0, [r4]\n"
        "	bics r0, r1\n"
        "	strh r0, [r4]\n"
        "	ldr r0, [r7, #4]\n"
        "	cmp r0, #1\n"
        "	bne .L08050382\n"
        "	movs r5, #0x98\n"
        "	lsls r5, r5, #1\n"
        "	adds r3, r7, r5\n"
        "	ldr r1, [r3]\n"
        "	rsbs r0, r1, #0\n"
        "	orrs r0, r1\n"
        "	cmp r0, #0\n"
        "	bge .L08050382\n"
        "	ldr r6, [sp, #0xdc]\n"
        "	ldr r0, [r6, #8]\n"
        "	ldr r2, [r0, #0x14]\n"
        "	adds r0, r6, #0\n"
        "	adds r1, r3, #0\n"
        "	bl _call_via_r2\n"
        ".L08050382:\n"
        "	ldr r0, [r7, #8]\n"
        "	ldr r1, .L08050398 @ =vtable_unk_080E78F0\n"
        "	str r1, [sp]\n"
        "	add sp, #0xb8\n"
        "	pop {r3, r4, r5}\n"
        "	mov r8, r3\n"
        "	mov sb, r4\n"
        "	mov sl, r5\n"
        "	pop {r4, r5, r6, r7}\n"
        "	pop {r1}\n"
        "	bx r1\n"
        "	.align 2, 0\n"
        ".L08050398: .4byte vtable_unk_080E78F0\n"
    );
}

#endif // NONMATCHING
