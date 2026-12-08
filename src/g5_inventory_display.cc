#include "dma_queue.hh"
#include "g5_context.hh"
#include <stdlib.h>
EC u16 * HardwareContext_GetDisplayRegisters(void *);
EC DmaTransferQueue * HardwareContext_GetDmaQueue(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC void Dma3_Fill(u32, void *, u32);
EC void Dma3_Copy(void const *, void *, u32);
EC void OpenMessageWindow(void *);
EC void * func_080D3BC0(u32);
EC void * __builtin_new(u32);
EC void __builtin_delete(void *);
EC u8 * func_08075B00(void *, u32, void *, void *, void *);
EC void func_08075DEC(void *, u32);
EC void Irq_AcknowledgeAndEnable(u32);
EC u32 Irq_SetHandlerFlags(u32, u32);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u32 ResourceHandle_GetIndex(void *, u32);
EC void func_080C8550(void *);
EC u8 const * const gUnk_080F9F70;
EC u32 const gUnk_080F9F74;
EC u16 const * const gUnk_080F9F78;
EC u8 const gUnk_08752F8C[], gUnk_0875300C[];
EC u16 const gUnk_081177F6[];
EC char const gUnk_0811780C[];
EC u32 InventoryDisplay_DrawGlyphWordSize(u32, void *, u32, u32, u32, u32,
                                          u32) asm("DrawMessageGlyphWithColors");
EC void InventoryDisplay_ClearTilesWordSize(u32, void *, u32) asm("FillMessageTiles");
EC void InventoryDisplay_DrawTextWordSize(u32, void *, u32, u32, char const *, u32,
                                          u32) asm("DrawMessageTileStringWithColors");
struct InventoryDisplayTileSize
{
    u16 width, height;
};
EC void DrawMessageFrame(void *, u32, u32, u32, u32, u32, u32);
EC void FillMessageTilemapRect(void *, u32, u32, u32, u32, u32);
struct InventoryDisplaySegment
{
    void const * data;
    u16 size;
};
struct InventoryDisplayFrame
{
    InventoryDisplaySegment objects, tiles, palettes, extras;
};
typedef void (*InventoryDisplayFrameReader)(InventoryDisplayFrame *, void const *, u32);
struct InventoryDisplayFrameTable
{
    u32 prefix[4];
    void (*read_frame)(InventoryDisplayFrame *, void const *, u32);
};
struct InventoryDisplayGrowth
{
    u32 old_size, count;
};
struct InventoryDisplayWork
{
    u32 register_scratch, padding;
    u8 glyph_pixels[64];
    DmaCommand command;
    InventoryDisplayFrame frames[3];
    InventoryDisplayTileSize glyph_size, caption_size, text_size;
    InventoryDisplayGrowth growth[6];
    DmaCommand * command_pointer;
    InventoryDisplayFrame * first_frame;
    InventoryDisplaySegment * first_palette;
    InventoryDisplayFrame * second_frame;
    InventoryDisplaySegment * second_palette;
    InventoryDisplayFrame * third_frame;
    InventoryDisplaySegment * third_palette;
    InventoryDisplayTileSize *caption_size_pointer, *text_size_pointer;
    u8 *second_keys, *third_keys, *first_keys;
    u8 * glyph_pointer;
    u8 ** optional_state_pointer;
    DmaTransferQueue * queue;
    DmaCommand *allocation, *old_end;
};
// Offsets include the 12-byte outgoing-argument area.
enum InventoryDisplayStackOffset
{
    kDisplayStackBase = 0,
    kDisplayRegisterScratch = 12,
    kDisplayGlyphPixels = 20,
    kDisplayCommand = 84,
    kDisplayFirstFrame = 100,
    kDisplayFirstPalette = 116,
    kDisplaySecondFrame = 132,
    kDisplaySecondPalette = 148,
    kDisplayThirdFrame = 164,
    kDisplayThirdPalette = 180,
    kDisplayGlyphSize = 196,
    kDisplayCaptionSize = 200,
    kDisplayTextSize = 204,
    kDisplayFirstQueueSize = 208,
    kDisplayFirstQueueCount = 212,
    kDisplaySecondQueueSize = 216,
    kDisplaySecondQueueCount = 220,
    kDisplayThirdQueueSize = 224,
    kDisplayThirdQueueCount = 228,
    kDisplayFourthQueueSize = 232,
    kDisplayFourthQueueCount = 236,
    kDisplayFifthQueueSize = 240,
    kDisplayFifthQueueCount = 244,
    kDisplaySixthQueueSize = 248,
    kDisplaySixthQueueCount = 252,
    kDisplayCommandPointer = 256,
    kDisplayFirstFramePointer = 260,
    kDisplayFirstPalettePointer = 264,
    kDisplaySecondFramePointer = 268,
    kDisplaySecondPalettePointer = 272,
    kDisplayThirdFramePointer = 276,
    kDisplayThirdPalettePointer = 280,
    kDisplayCaptionSizePointer = 284,
    kDisplayTextSizePointer = 288,
    kDisplaySecondKeyframes = 292,
    kDisplayThirdKeyframes = 296,
    kDisplayFirstKeyframes = 300,
    kDisplayGlyphPixelPointer = 304,
    kDisplayOptionalStateOwner = 308,
    kDisplayQueue = 312,
    kDisplayAllocation = 316,
    kDisplayOldEnd = 320,
};
typedef char InventoryDisplayLayoutCheck
    [sizeof(InventoryDisplayTileSize) == 4 && sizeof(InventoryDisplaySegment) == 8 &&
             sizeof(InventoryDisplayFrame) == 32 && sizeof(InventoryDisplayWork) == 312 &&
             offsetof(InventoryDisplayWork, glyph_pixels) + 12 == kDisplayGlyphPixels &&
             offsetof(InventoryDisplayWork, command) + 12 == kDisplayCommand &&
             offsetof(InventoryDisplayWork, frames) + 12 == kDisplayFirstFrame &&
             offsetof(InventoryDisplayWork, growth) + 12 == kDisplayFirstQueueSize &&
             offsetof(InventoryDisplayWork, command_pointer) + 12 == kDisplayCommandPointer &&
             offsetof(InventoryDisplayWork, queue) + 12 == kDisplayQueue &&
             offsetof(InventoryDisplayWork, old_end) + 12 == kDisplayOldEnd
         ? 1
         : -1];
#define INVENTORY_DISPLAY_STACK_ADDRESS(type, offset)                                                        \
    ({                                                                                                       \
        register u8 * stack_address asm("sp");                                                               \
        asm("" : "=r"(stack_address));                                                                       \
        (type *)(stack_address + (offset));                                                                  \
    })

EC SECTION(".text.g5_080C85A0") void InventoryMenu_InitializeDisplay(u8 * input) // 0x080C85A0
{
    register u8 * menu asm("r7") = input;
    asm("" : "+l"(menu));
    u32 storage[sizeof(InventoryDisplayWork) / sizeof(u32)];
    asm("" : "=m"(storage[0]));

    register u32 first_count_one asm("r9");
    register DmaTransferQueue * first_frame_queue asm("r4");
    register DmaTransferQueue * last_frame_queue asm("r6");
    {
        register u16 * display asm("r0") = HardwareContext_GetDisplayRegisters(input);
        asm("" : "+l"(display));
        register u8 * stack asm("sp");
        asm("" : "=r"(stack));
        register u16 * scratch asm("r2") = (u16 *)(stack + 12);
        asm("" : "+l"(scratch));
        register u32 bits asm("r3") = 7232;
        asm("" : "+l"(bits));
        register u32 copy asm("r1") = bits;
        asm("" : "+l"(copy));
        *scratch = copy;
        display[4] = copy;
    }
    {
        register u16 * display asm("r0") = HardwareContext_GetDisplayRegisters(menu);
        asm("" : "+l"(display));
        register u8 * stack asm("sp");
        asm("" : "=r"(stack));
        register u16 * scratch asm("r2") = (u16 *)(stack + 12);
        asm("" : "+l"(scratch));
        register u32 bits asm("r4") = 7490;
        asm("" : "+l"(bits));
        register u32 copy asm("r1") = bits;
        asm("" : "+l"(copy));
        *scratch = copy;
        display[5] = copy;
    }
    {
        register u16 * display asm("r0") = HardwareContext_GetDisplayRegisters(menu);
        asm("" : "+l"(display));
        register u8 * stack asm("sp");
        asm("" : "=r"(stack));
        register u16 * scratch asm("r2") = (u16 *)(stack + 12);
        asm("" : "+l"(scratch));
        register u32 bits asm("r5") = 15937;
        asm("" : "+l"(bits));
        register u32 copy asm("r1") = bits;
        asm("" : "+l"(copy));
        *scratch = copy;
        display[6] = copy;
    }
    {
        register u16 * display asm("r0") = HardwareContext_GetDisplayRegisters(menu);
        asm("" : "+l"(display));
        register u8 * stack asm("sp");
        asm("" : "=r"(stack));
        register u16 * scratch asm("r2") = (u16 *)(stack + 12);
        asm("" : "+l"(scratch));
        register u32 bits asm("r6") = 8000;
        asm("" : "+l"(bits));
        register u32 copy asm("r1") = bits;
        asm("" : "+l"(copy));
        *scratch = copy;
        display[7] = copy;
    }
    register u8 * shared_scratch asm("r2");
    {
        register u32 fill asm("r4") = ~0u;
        asm("" : "+l"(fill));
        register void * first_bg asm("r9") = ({
            register void * result asm("r0") = (void *)0x0600e800;
            asm("" : "+l"(result));
            result;
        });
        asm("" : "+r"(first_bg));
        register u32 clear_bytes asm("r5") = 0x800;
        asm("" : "+l"(clear_bytes));
        Dma3_Fill(fill, first_bg, clear_bytes);
        register void * second_bg asm("r6") = (void *)0x0600f000;
        asm("" : "+l"(second_bg));
        Dma3_Fill(fill, second_bg, clear_bytes);
        Dma3_Fill(fill, (void *)0x0600f800, clear_bytes);
        register void * clear_base asm("r1") = (void *)0x06000000;
        asm("" : "+l"(clear_base));
        register void * tile_vram asm("r8") = clear_base;
        asm("" : "+r"(tile_vram));
        Dma3_Fill(0, clear_base, 0x8000);
        u32 frame_zero;
        {
            register u16 * display asm("r0") = HardwareContext_GetDisplayRegisters(menu);
            asm("" : "+l"(display));
            register u16 * scratch asm("r1") = INVENTORY_DISPLAY_STACK_ADDRESS(u16, kDisplayRegisterScratch);
            asm("" : "+l"(scratch));
            register u32 bits asm("r3") = 0x1e40;
            asm("" : "+l"(bits));
            register u32 copy asm("r2") = bits;
            asm("" : "+l"(copy));
            *scratch = copy;
            frame_zero = ({
                register u32 result asm("r4") = 0;
                asm("" : "+l"(result));
                result;
            });
            display[0] = copy;
        }
        Dma3_Copy(gUnk_080F9F70, tile_vram, gUnk_080F9F74);
        Dma3_Fill(0x00030003, second_bg, clear_bytes);
        DrawMessageFrame(second_bg, 0, 0, 30, 3, frame_zero, frame_zero);
        Dma3_Copy(gUnk_080F9F78, (void *)0x05000000, 0x20);
        Dma3_Fill(0x03ff03ff, first_bg, clear_bytes);
        {
            register u16 * display asm("r0") = HardwareContext_GetDisplayRegisters(menu);
            asm("" : "+l"(display));
            shared_scratch = INVENTORY_DISPLAY_STACK_ADDRESS(u8, kDisplayRegisterScratch);
            asm("" : "+l"(shared_scratch));
            register u32 bits asm("r4") = 0x1eb;
            asm("" : "+l"(bits));
            register u32 copy asm("r1") = bits;
            asm("" : "+l"(copy));
            *(u16 *)shared_scratch = copy;
            display[15] = copy;
        }
    }
    {
        register i32 initial_counter asm("r5") = 0;
        asm("" : "+l"(initial_counter));
        register i32 counter asm("r10") = initial_counter;
        asm("" : "+r"(counter));
        register InventoryDisplayTileSize * glyph_size asm("r8") = ({
            register InventoryDisplayTileSize * result asm("r6") =
                INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayTileSize, kDisplayGlyphSize);
            asm("" : "+l"(result));
            result;
        });
        asm("" : "+r"(glyph_size));
        register u8 * glyph_address asm("r0") = INVENTORY_DISPLAY_STACK_ADDRESS(u8, kDisplayStackBase);
        asm("" : "+l"(glyph_address));
        glyph_address = (u8 *)((u8 *)glyph_address + 20);
        asm("" : "+l"(glyph_address));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayGlyphPixelPointer)) = glyph_address;
        register InventoryDisplayTileSize * caption_address asm("r1") =
            INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayTileSize, kDisplayStackBase);
        asm("" : "+l"(caption_address));
        caption_address = (InventoryDisplayTileSize *)((u8 *)caption_address + 200);
        asm("" : "+l"(caption_address));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayTileSize *, kDisplayCaptionSizePointer)) =
            caption_address;
        shared_scratch += 192;
        asm("" : "+l"(shared_scratch));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayTileSize *, kDisplayTextSizePointer)) =
            (InventoryDisplayTileSize *)shared_scratch;
        register DmaCommand * command_address asm("r3") =
            INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand, kDisplayStackBase);
        asm("" : "+l"(command_address));
        command_address = (DmaCommand *)((u8 *)command_address + 84);
        asm("" : "+l"(command_address));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayCommandPointer)) = command_address;
        register InventoryDisplayFrame * first_address asm("r4") =
            INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayFrame, kDisplayStackBase);
        asm("" : "+l"(first_address));
        first_address = (InventoryDisplayFrame *)((u8 *)first_address + 100);
        asm("" : "+l"(first_address));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayFrame *, kDisplayFirstFramePointer)) =
            first_address;
        register InventoryDisplaySegment * first_palette_address asm("r5") =
            INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplaySegment, kDisplayStackBase);
        asm("" : "+l"(first_palette_address));
        first_palette_address = (InventoryDisplaySegment *)((u8 *)first_palette_address + 116);
        asm("" : "+l"(first_palette_address));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplaySegment *, kDisplayFirstPalettePointer)) =
            first_palette_address;
        register InventoryDisplayFrame * second_address asm("r6") =
            INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayFrame, kDisplayStackBase);
        asm("" : "+l"(second_address));
        second_address = (InventoryDisplayFrame *)((u8 *)second_address + 132);
        asm("" : "+l"(second_address));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayFrame *, kDisplaySecondFramePointer)) =
            second_address;
        glyph_address += 128;
        asm("" : "+l"(glyph_address));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplaySegment *, kDisplaySecondPalettePointer)) =
            (InventoryDisplaySegment *)glyph_address;
        caption_address = (InventoryDisplayTileSize *)((u8 *)caption_address - 36);
        asm("" : "+l"(caption_address));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayFrame *, kDisplayThirdFramePointer)) =
            (InventoryDisplayFrame *)caption_address;
        shared_scratch -= 24;
        asm("" : "+l"(shared_scratch));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplaySegment *, kDisplayThirdPalettePointer)) =
            (InventoryDisplaySegment *)shared_scratch;
        register u32 one asm("r9") = ({
            register u32 result asm("r3") = 1;
            asm("" : "+l"(result));
            result;
        });
        asm("" : "+r"(one));
        register u8 * glyph_output asm("r5") = (u8 *)0x06001400;
        asm("" : "+l"(glyph_output));
        register InventoryDisplayTileSize * glyph_size_low asm("r6") = glyph_size;
        asm("" : "+l"(glyph_size_low));
        register u16 const * glyph_cursor asm("r4") = gUnk_081177F6;
        asm("" : "+l"(glyph_cursor));
    GlyphLoop28:
    {
        register u32 glyph asm("r1") = *glyph_cursor;
        asm("" : "+l"(glyph));
        register u32 width asm("r0") = one;
        asm("" : "+l"(width));
        glyph_size_low->width = width;
        register u32 height asm("r3") = 2;
        asm("" : "+l"(height));
        register InventoryDisplayTileSize * height_pointer asm("r2") = glyph_size;
        asm("" : "+l"(height_pointer));
        height_pointer->height = height;
        register u32 packed_size asm("r0") = *(u32 *)glyph_size_low;
        asm("" : "+l"(packed_size));
        InventoryDisplay_DrawGlyphWordSize(
            packed_size, INVENTORY_DISPLAY_STACK_ADDRESS(void, kDisplayGlyphPixels), 0, 0, glyph, ({
                register u32 result asm("r1") = 0;
                asm("" : "+l"(result));
                result;
            }),
            ({
                register u32 result asm("r2") = one;
                asm("" : "+l"(result));
                result;
            }));
        Dma3_Copy((*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayGlyphPixelPointer)), glyph_output, 0x40);
        glyph_output += 64;
        asm("" : "+l"(glyph_output));
        ++glyph_cursor;
        asm("" : "+l"(glyph_cursor));
        register i32 step asm("r3") = 1;
        asm("" : "+l"(step));
        counter += step;
        asm("" : "+r"(counter));
        register i32 test asm("r0") = counter;
        asm volatile("" : "+l"(test));
        if (test <= 9)
            goto GlyphLoop28;
    }
    }
    {
        register u32 offset asm("r1") = 0x348;
        asm("" : "+l"(offset));
        register u8 * window asm("r0") = menu + offset;
        asm("" : "+l"(window));
        OpenMessageWindow(window);
    }
    {
        register u16 two asm("r4") = 2;
        asm("" : "+l"(two));
        register u32 zero asm("r6") = 0;
        asm("" : "+l"(zero));
        register u8 * caption asm("r5");
        {
            register u16 * size asm("r0") = INVENTORY_DISPLAY_STACK_ADDRESS(u16, kDisplayCaptionSize);
            asm("" : "+l"(size));
            *size = two;
            register InventoryDisplayTileSize * height asm("r2") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayTileSize *, kDisplayCaptionSizePointer));
            asm("" : "+l"(height));
            height->height = two;
            register u32 packed_size asm("r0") = *(u32 *)size;
            asm("" : "+l"(packed_size));
            register u32 offset asm("r3") = 0x454;
            asm("" : "+l"(offset));
            caption = menu + offset;
            asm("" : "+l"(caption));
            InventoryDisplay_ClearTilesWordSize(packed_size, caption, 0);
        }
        register char const * text asm("r1") = gUnk_0811780C;
        asm("" : "+l"(text));
        first_count_one = ({
            register u32 result asm("r0") = 1;
            asm("" : "+l"(result));
            result;
        });
        asm("" : "+r"(first_count_one));
        {
            register u16 * size asm("r0") = INVENTORY_DISPLAY_STACK_ADDRESS(u16, kDisplayTextSize);
            asm("" : "+l"(size));
            *size = two;
            register InventoryDisplayTileSize * height asm("r2") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayTileSize *, kDisplayTextSizePointer));
            asm("" : "+l"(height));
            height->height = two;
            register u32 packed_size asm("r0") = *(u32 *)size;
            asm("" : "+l"(packed_size));
            InventoryDisplay_DrawTextWordSize(packed_size, caption, 0, 0, text, zero, ({
                                                  register u32 result asm("r3") = first_count_one;
                                                  asm("" : "+l"(result));
                                                  result;
                                              }));
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue)) =
                HardwareContext_GetDmaQueue(menu);
            {
                register DmaCommand * command asm("r0") =
                    INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand, kDisplayCommand);
                asm("" : "+l"(command));
                register void const * source asm("r1") = caption;
                asm("" : "+l"(source));
                register void * destination asm("r2") = (void *)0x06000400;
                asm("" : "+l"(destination));
                DmaCommand_InitializeCopy(command, source, destination, 0x80);
            }
        }
    }
    {
        register DmaCommand const * low_value asm("r4") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayCommandPointer));
        asm("" : "+l"(low_value));
        register DmaCommand const * value asm("r10") = low_value;
        asm("" : "+r"(value));
        register DmaTransferQueue * queue asm("r5") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
        asm("" : "+l"(queue));
        DmaCommand * end = ({
            register DmaCommand * binding asm("r1") = queue->end;
            asm("" : "+l"(binding));
            binding;
        });
        register DmaCommand * capacity asm("r0") = queue->capacity_end;
        asm("" : "+l"(capacity));
        if (end != capacity)
        {
            if (end)
            {
                register DmaCommand * destination asm("r0") = end;
                asm("" : "+l"(destination));
                register DmaCommand const * source asm("r1") = low_value;
                asm("" : "+l"(source));
                register u32 reserve4 asm("r4");
                asm("" : "=l"(reserve4));
                register u32 reserve5 asm("r5");
                asm("" : "=l"(reserve5));
                register u32 reserve7 asm("r7");
                asm("" : "=l"(reserve7));
                *destination = *source;
                asm("" : : "l"(menu));
                asm("" : : "l"(reserve4), "l"(reserve5), "l"(reserve7));
            }
            {
                register DmaTransferQueue * q asm("r4");
                asm("ldr %0, [sp, #312]" : "=l"(q));
                asm("" : "+l"(q));
                register DmaCommand * next asm("r0") = q->end;
                asm("" : "+l"(next));
                ++next;
                asm("" : "+l"(next));
                q->end = next;
            }
            {
                register u8 * address asm("r5") = menu;
                asm("" : "+l"(address));
                address += 28;
                asm("" : "+l"(address));
                (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayOptionalStateOwner)) = address;
            }
            {
                register u32 offset asm("r6") = 1616;
                asm("" : "+l"(offset));
                register u8 * address asm("r6") = menu + offset;
                asm("" : "+l"(address));
                (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayFirstKeyframes)) = address;
            }
            {
                register u32 offset asm("r0") = 1388;
                asm("" : "+l"(offset));
                register u8 * address asm("r0") = menu + offset;
                asm("" : "+l"(address));
                (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplaySecondKeyframes)) = address;
            }
            {
                register u32 offset asm("r1") = 1500;
                asm("" : "+l"(offset));
                register u8 * address asm("r1") = menu + offset;
                asm("" : "+l"(address));
                (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayThirdKeyframes)) = address;
            }
        }
        else
        {
            register DmaCommand * old_end asm("r8") = end;
            asm("" : "+r"(old_end));
            register u32 * count_address asm("r1") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayFirstQueueCount);
            asm("" : "+l"(count_address));
            register u32 one asm("r2") = first_count_one;
            asm("" : "+l"(one));
            *count_address = one;
            asm("" : "+l"(count_address));
            register DmaTransferQueue * q asm("r3") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(q));
            register DmaCommand * begin asm("r0") = q->begin;
            asm("" : "+l"(begin));
            register DmaCommand * previous_end asm("r4") = old_end;
            asm("" : "+l"(previous_end));
            register i32 difference asm("r0") = (u8 *)previous_end - (u8 *)begin;
            asm("" : "+l"(difference));
            register u32 size asm("r4") = difference >> 4;
            asm("" : "+l"(size));
            register u32 * size_address asm("r0") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayFirstQueueSize);
            asm("" : "+l"(size_address));
            *size_address = size;
            register u32 count asm("r2") = *count_address;
            asm("" : "+l"(count));
            if (size < count)
                size_address = count_address;
            asm("" : "+l"(size_address));
            register u32 extra asm("r0") = *size_address;
            asm("" : "+l"(extra));
            u32 new_size = ({
                register u32 result asm("r0") = size + extra;
                asm("" : "+l"(result));
                result;
            });
            register u32 bytes asm("r9");
            DmaCommand * allocation;
            if (new_size)
            {
                register u32 allocation_bytes asm("r4") = new_size * 16;
                asm("" : "+l"(allocation_bytes));
                allocation = (DmaCommand *)malloc(allocation_bytes);
                asm("" : "+l"(allocation));
                bytes = allocation_bytes;
                asm("" : "+r"(bytes));
                if (!allocation)
                    allocation = (DmaCommand *)func_080D3BC0(bytes);
            }
            else
            {
                allocation = 0;
                bytes = 0;
                asm("" : "+r"(bytes));
            }
            register DmaCommand * output asm("r5") = allocation;
            asm("" : "+l"(output));
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation)) = output;
            register DmaTransferQueue * copy_queue asm("r5") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(copy_queue));
            register DmaCommand * input asm("r2") = copy_queue->begin;
            asm("" : "+l"(input));
            register DmaCommand * copy_output asm("r3") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(copy_output));
            {
                register u8 * address asm("r6") = menu;
                asm("" : "+l"(address));
                address += 28;
                asm("" : "+l"(address));
                (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayOptionalStateOwner)) = address;
            }
            {
                register u32 offset asm("r0") = 1616;
                asm("" : "+l"(offset));
                register u8 * address asm("r0") = menu + offset;
                asm("" : "+l"(address));
                (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayFirstKeyframes)) = address;
            }
            {
                register u32 offset asm("r1") = 1388;
                asm("" : "+l"(offset));
                register u8 * address asm("r1") = menu + offset;
                asm("" : "+l"(address));
                (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplaySecondKeyframes)) = address;
            }
            {
                register u32 offset asm("r4") = 1500;
                asm("" : "+l"(offset));
                register u8 * address asm("r4") = menu + offset;
                asm("" : "+l"(address));
                (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayThirdKeyframes)) = address;
            }
            if (input != old_end)
                do
                {
                    if (copy_output)
                    {
                        register DmaCommand * destination asm("r0") = copy_output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = input;
                        asm("" : "+l"(source));
                        register u32 reserve2 asm("r2");
                        asm("" : "=l"(reserve2));
                        register u32 reserve3 asm("r3");
                        asm("" : "=l"(reserve3));
                        register u32 reserve7 asm("r7");
                        asm("" : "=l"(reserve7));
                        *destination = *source;
                        asm("" : : "l"(menu));
                        asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve7));
                    }
                    ++input;
                    ++copy_output;
                    asm("" : "+l"(input), "+l"(copy_output));
                } while (input != old_end);
            output = copy_output;
            asm("" : "+l"(output));
            u32 insert_count = ({
                register u32 binding asm("r1") =
                    (*INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayFirstQueueCount));
                asm("" : "+l"(binding));
                binding;
            });
            if (insert_count == 1)
            {
                if (output)
                {
                    register DmaCommand * destination asm("r0") = output;
                    asm("" : "+l"(destination));
                    register DmaCommand const * source asm("r1") = value;
                    asm("" : "+l"(source));
                    register u32 reserve4 asm("r4");
                    asm("" : "=l"(reserve4));
                    register u32 reserve5 asm("r5");
                    asm("" : "=l"(reserve5));
                    register u32 reserve7 asm("r7");
                    asm("" : "=l"(reserve7));
                    *destination = *source;
                    asm("" : : "l"(menu));
                    asm("" : : "l"(reserve4), "l"(reserve5), "l"(reserve7));
                }
                ++output;
                asm("" : "+l"(output));
            }
            else
            {
                u32 remaining = ({
                    register u32 initial asm("r8") = insert_count;
                    asm volatile("" : "+r"(initial));
                    initial;
                });
                register DmaCommand * tail asm("r2") = output;
                asm("" : "+l"(tail));
                if (insert_count)
                    do
                    {
                        asm volatile("cmp %0, #0\n\tbeq .LInventoryInitializeTailSkip0"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "cc", "memory");
                        {
                            register DmaCommand * destination asm("r0") = tail;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = value;
                            asm("" : "+l"(source));
                            register u32 reserve2 asm("r2");
                            asm("" : "=l"(reserve2));
                            register u32 reserve3 asm("r3");
                            asm("" : "=l"(reserve3));
                            register u32 reserve7 asm("r7");
                            asm("" : "=l"(reserve7));
                            *destination = *source;
                            asm("" : : "l"(menu));
                            asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve7));
                        }
                        asm volatile(".LInventoryInitializeTailSkip0:"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "memory");
                        register i32 minus_one asm("r0") = -1;
                        asm volatile("" : "+l"(minus_one));
                        remaining += minus_one;
                        asm volatile("" : "+h"(remaining));
                        ++tail;
                        asm("" : "+l"(tail));
                    } while (({
                        register u32 input asm("r1") = remaining;
                        asm("" : "+l"(input));
                        u32 test;
                        asm volatile("" : "=l"(test) : "0"(input));
                        test;
                    }));
                output = tail;
                asm("" : "+l"(output));
            }
            register DmaTransferQueue * destroy_queue asm("r3") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(destroy_queue));
            register DmaCommand * destroy_end asm("r2") = destroy_queue->end;
            asm("" : "+l"(destroy_end));
            DmaCommand * destroy_begin = ({
                register DmaCommand * binding asm("r0") = destroy_queue->begin;
                asm("" : "+l"(binding));
                binding;
            });
            register DmaCommand * it asm("r1") = destroy_begin;
            asm("" : "+l"(it));
            if (destroy_begin != destroy_end)
                do
                {
                    ++it;
                    asm("" : "+l"(it));
                } while (it != destroy_end);
            if (destroy_begin)
                free(destroy_begin);
            register u8 * new_end asm("r0") =
                (u8 *)(*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_end));
            new_end += bytes;
            asm("" : "+l"(new_end));
            register DmaCommand * new_begin asm("r4") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_begin));
            register DmaTransferQueue * final_queue asm("r6") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(final_queue));
            final_queue->begin = new_begin;
            final_queue->end = output;
            final_queue->capacity_end = (DmaCommand *)new_end;
        }
    }

    FillMessageTilemapRect((void *)0x0600ffb4, 0x20, 2, 2, 0, 0x20);
    func_080C8550(menu);
    {
        register DmaTransferQueue * queued asm("r4") = HardwareContext_GetDmaQueue(menu);
        asm("" : "+l"(queued));
        register u32 offset asm("r1") = 852;
        asm("" : "+l"(offset));
        register u8 * handle asm("r0") = menu + offset;
        asm("" : "+l"(handle));
        register u32 handle_value asm("r1") = *(u32 *)(handle + 4);
        asm("" : "+l"(handle_value));
        register u32 index asm("r2") = TileHandle_GetTileIndex(handle, handle_value);
        asm("" : "+l"(index));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue)) = queued;
        register void const * source asm("r1") = gUnk_08752F8C;
        asm("" : "+l"(source));
        index <<= 5;
        asm("" : "+l"(index));
        register u32 base asm("r3") = 0x06010000;
        asm("" : "+l"(base));
        index += base;
        asm("" : "+l"(index));
        register DmaCommand * command asm("r0") =
            INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand, kDisplayCommand);
        asm("" : "+l"(command));
        DmaCommand_InitializeCopy(command, source, (void *)index, 0x80);
    }
    {
        register DmaCommand const * low_value asm("r4") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayCommandPointer));
        asm("" : "+l"(low_value));
        register DmaCommand const * value asm("r10") = low_value;
        asm("" : "+r"(value));
        register DmaTransferQueue * queue asm("r5") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
        asm("" : "+l"(queue));
        DmaCommand * end = ({
            register DmaCommand * binding asm("r1") = queue->end;
            asm("" : "+l"(binding));
            binding;
        });
        register DmaCommand * capacity asm("r0") = queue->capacity_end;
        asm("" : "+l"(capacity));
        if (end != capacity)
        {
            if (end)
            {
                register DmaCommand * destination asm("r0") = end;
                asm("" : "+l"(destination));
                register DmaCommand const * source asm("r1") = low_value;
                asm("" : "+l"(source));
                register u32 reserve4 asm("r4");
                asm("" : "=l"(reserve4));
                register u32 reserve5 asm("r5");
                asm("" : "=l"(reserve5));
                register u32 reserve7 asm("r7");
                asm("" : "=l"(reserve7));
                *destination = *source;
                asm("" : : "l"(menu));
                asm("" : : "l"(reserve4), "l"(reserve5), "l"(reserve7));
            }
            {
                register DmaTransferQueue * q asm("r4");
                asm("ldr %0, [sp, #312]" : "=l"(q));
                asm("" : "+l"(q));
                register DmaCommand * next asm("r0") = q->end;
                asm("" : "+l"(next));
                ++next;
                asm("" : "+l"(next));
                q->end = next;
            }
        }
        else
        {
            register DmaCommand * old_end asm("r8") = end;
            asm("" : "+r"(old_end));
            register u32 one asm("r0") = 1;
            asm("" : "+l"(one));
            register u32 * count_address asm("r1") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplaySecondQueueCount);
            asm("" : "+l"(count_address));
            *count_address = one;
            asm("" : "+l"(count_address));
            register DmaTransferQueue * q asm("r5");
            asm("ldr %0, [sp, #312]" : "=l"(q));
            asm("" : "+l"(q));
            register DmaCommand * begin asm("r0") = q->begin;
            asm("" : "+l"(begin));
            register DmaCommand * previous_end asm("r6") = old_end;
            asm("" : "+l"(previous_end));
            register i32 difference asm("r0") = (u8 *)previous_end - (u8 *)begin;
            asm("" : "+l"(difference));
            register u32 size asm("r4") = difference >> 4;
            asm("" : "+l"(size));
            register u32 * size_address asm("r0") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplaySecondQueueSize);
            asm("" : "+l"(size_address));
            *size_address = size;
            register u32 count asm("r2") = *count_address;
            asm("" : "+l"(count));
            if (size < count)
                size_address = count_address;
            asm("" : "+l"(size_address));
            register u32 extra asm("r0") = *size_address;
            asm("" : "+l"(extra));
            u32 new_size = ({
                register u32 result asm("r0") = size + extra;
                asm("" : "+l"(result));
                result;
            });
            register u32 bytes asm("r9");
            DmaCommand * allocation;
            if (new_size)
            {
                register u32 allocation_bytes asm("r4") = new_size * 16;
                asm("" : "+l"(allocation_bytes));
                allocation = (DmaCommand *)malloc(allocation_bytes);
                asm("" : "+l"(allocation));
                bytes = allocation_bytes;
                asm("" : "+r"(bytes));
                if (!allocation)
                    allocation = (DmaCommand *)func_080D3BC0(bytes);
            }
            else
            {
                allocation = 0;
                bytes = 0;
                asm("" : "+r"(bytes));
            }
            register DmaCommand * output asm("r5") = allocation;
            asm("" : "+l"(output));
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation)) = output;
            register DmaTransferQueue * copy_queue asm("r0") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(copy_queue));
            register DmaCommand * input asm("r2") = copy_queue->begin;
            asm("" : "+l"(input));
            register DmaCommand * copy_output asm("r3") = output;
            asm("" : "+l"(copy_output));
            if (input != old_end)
                do
                {
                    if (copy_output)
                    {
                        register DmaCommand * destination asm("r0") = copy_output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = input;
                        asm("" : "+l"(source));
                        register u32 reserve2 asm("r2");
                        asm("" : "=l"(reserve2));
                        register u32 reserve3 asm("r3");
                        asm("" : "=l"(reserve3));
                        register u32 reserve7 asm("r7");
                        asm("" : "=l"(reserve7));
                        *destination = *source;
                        asm("" : : "l"(menu));
                        asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve7));
                    }
                    ++input;
                    ++copy_output;
                    asm("" : "+l"(input), "+l"(copy_output));
                } while (input != old_end);
            output = copy_output;
            asm("" : "+l"(output));
            u32 insert_count = ({
                register u32 binding asm("r1") =
                    (*INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplaySecondQueueCount));
                asm("" : "+l"(binding));
                binding;
            });
            if (insert_count == 1)
            {
                if (output)
                {
                    register DmaCommand * destination asm("r0") = output;
                    asm("" : "+l"(destination));
                    register DmaCommand const * source asm("r1") = value;
                    asm("" : "+l"(source));
                    register u32 reserve5 asm("r5");
                    asm("" : "=l"(reserve5));
                    register u32 reserve6 asm("r6");
                    asm("" : "=l"(reserve6));
                    register u32 reserve7 asm("r7");
                    asm("" : "=l"(reserve7));
                    *destination = *source;
                    asm("" : : "l"(menu));
                    asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                }
                ++output;
                asm("" : "+l"(output));
            }
            else
            {
                u32 remaining = ({
                    register u32 initial asm("r8") = insert_count;
                    asm volatile("" : "+r"(initial));
                    initial;
                });
                register DmaCommand * tail asm("r2") = output;
                asm("" : "+l"(tail));
                if (insert_count)
                    do
                    {
                        asm volatile("cmp %0, #0\n\tbeq .LInventoryInitializeTailSkip1"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "cc", "memory");
                        {
                            register DmaCommand * destination asm("r0") = tail;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = value;
                            asm("" : "+l"(source));
                            register u32 reserve2 asm("r2");
                            asm("" : "=l"(reserve2));
                            register u32 reserve4 asm("r4");
                            asm("" : "=l"(reserve4));
                            register u32 reserve7 asm("r7");
                            asm("" : "=l"(reserve7));
                            *destination = *source;
                            asm("" : : "l"(menu));
                            asm("" : : "l"(reserve2), "l"(reserve4), "l"(reserve7));
                        }
                        asm volatile(".LInventoryInitializeTailSkip1:"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "memory");
                        register i32 minus_one asm("r4") = -1;
                        asm volatile("" : "+l"(minus_one));
                        remaining += minus_one;
                        asm volatile("" : "+h"(remaining));
                        ++tail;
                        asm("" : "+l"(tail));
                    } while (({
                        register u32 input asm("r5") = remaining;
                        asm("" : "+l"(input));
                        u32 test;
                        asm volatile("" : "=l"(test) : "0"(input));
                        test;
                    }));
                output = tail;
                asm("" : "+l"(output));
            }
            register DmaTransferQueue * destroy_queue asm("r6") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(destroy_queue));
            register DmaCommand * destroy_end asm("r2") = destroy_queue->end;
            asm("" : "+l"(destroy_end));
            DmaCommand * destroy_begin = ({
                register DmaCommand * binding asm("r0") = destroy_queue->begin;
                asm("" : "+l"(binding));
                binding;
            });
            register DmaCommand * it asm("r1") = destroy_begin;
            asm("" : "+l"(it));
            if (destroy_begin != destroy_end)
                do
                {
                    ++it;
                    asm("" : "+l"(it));
                } while (it != destroy_end);
            if (destroy_begin)
                free(destroy_begin);
            register u8 * new_end asm("r0") =
                (u8 *)(*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_end));
            new_end += bytes;
            asm("" : "+l"(new_end));
            register DmaCommand * new_begin asm("r1") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_begin));
            register DmaTransferQueue * final_queue asm("r2") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(final_queue));
            final_queue->begin = new_begin;
            final_queue->end = output;
            final_queue->capacity_end = (DmaCommand *)new_end;
        }
    }

    {
        register DmaTransferQueue * queued asm("r4") = HardwareContext_GetDmaQueue(menu);
        asm("" : "+l"(queued));
        register u32 offset asm("r3") = 860;
        asm("" : "+l"(offset));
        register u8 * handle asm("r0") = menu + offset;
        asm("" : "+l"(handle));
        register u32 handle_value asm("r1") = *(u32 *)(handle + 4);
        asm("" : "+l"(handle_value));
        register u32 index asm("r2") = ResourceHandle_GetIndex(handle, handle_value);
        asm("" : "+l"(index));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue)) = queued;
        register void const * source asm("r1") = gUnk_0875300C;
        asm("" : "+l"(source));
        index <<= 5;
        asm("" : "+l"(index));
        register u32 base asm("r4") = 0x05000200;
        asm("" : "+l"(base));
        index += base;
        asm("" : "+l"(index));
        register DmaCommand * command asm("r0") =
            INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand, kDisplayCommand);
        asm("" : "+l"(command));
        DmaCommand_InitializeCopy(command, source, (void *)index, 0x20);
    }
    {
        register DmaCommand const * low_value asm("r5") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayCommandPointer));
        asm("" : "+l"(low_value));
        register DmaCommand const * value asm("r10") = low_value;
        asm("" : "+r"(value));
        register DmaTransferQueue * queue asm("r6") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
        asm("" : "+l"(queue));
        DmaCommand * end = ({
            register DmaCommand * binding asm("r1") = queue->end;
            asm("" : "+l"(binding));
            binding;
        });
        register DmaCommand * capacity asm("r0") = queue->capacity_end;
        asm("" : "+l"(capacity));
        if (end != capacity)
        {
            if (end)
            {
                register DmaCommand * destination asm("r0") = end;
                asm("" : "+l"(destination));
                register DmaCommand const * source asm("r1") = low_value;
                asm("" : "+l"(source));
                register u32 reserve5 asm("r5");
                asm("" : "=l"(reserve5));
                register u32 reserve6 asm("r6");
                asm("" : "=l"(reserve6));
                register u32 reserve7 asm("r7");
                asm("" : "=l"(reserve7));
                *destination = *source;
                asm("" : : "l"(menu));
                asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
            }
            {
                register DmaTransferQueue * q asm("r5");
                asm("ldr %0, [sp, #312]" : "=l"(q));
                asm("" : "+l"(q));
                register DmaCommand * next asm("r0") = q->end;
                asm("" : "+l"(next));
                ++next;
                asm("" : "+l"(next));
                q->end = next;
            }
        }
        else
        {
            register DmaCommand * old_end asm("r8") = end;
            asm("" : "+r"(old_end));
            register u32 one asm("r0") = 1;
            asm("" : "+l"(one));
            register u32 * count_address asm("r1") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayThirdQueueCount);
            asm("" : "+l"(count_address));
            *count_address = one;
            asm("" : "+l"(count_address));
            register DmaTransferQueue * q asm("r6");
            asm("ldr %0, [sp, #312]" : "=l"(q));
            asm("" : "+l"(q));
            register DmaCommand * begin asm("r0") = q->begin;
            asm("" : "+l"(begin));
            register DmaCommand * previous_end asm("r2") = old_end;
            asm("" : "+l"(previous_end));
            register i32 difference asm("r0") = (u8 *)previous_end - (u8 *)begin;
            asm("" : "+l"(difference));
            register u32 size asm("r4") = difference >> 4;
            asm("" : "+l"(size));
            register u32 * size_address asm("r0") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayThirdQueueSize);
            asm("" : "+l"(size_address));
            *size_address = size;
            register u32 count asm("r2") = *count_address;
            asm("" : "+l"(count));
            if (size < count)
                size_address = count_address;
            asm("" : "+l"(size_address));
            register u32 extra asm("r0") = *size_address;
            asm("" : "+l"(extra));
            u32 new_size = ({
                register u32 result asm("r0") = size + extra;
                asm("" : "+l"(result));
                result;
            });
            register u32 bytes asm("r9");
            DmaCommand * allocation;
            if (new_size)
            {
                register u32 allocation_bytes asm("r4") = new_size * 16;
                asm("" : "+l"(allocation_bytes));
                allocation = (DmaCommand *)malloc(allocation_bytes);
                asm("" : "+l"(allocation));
                bytes = allocation_bytes;
                asm("" : "+r"(bytes));
                if (!allocation)
                    allocation = (DmaCommand *)func_080D3BC0(bytes);
            }
            else
            {
                allocation = 0;
                bytes = 0;
                asm("" : "+r"(bytes));
            }
            register DmaCommand * output asm("r5") = allocation;
            asm("" : "+l"(output));
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation)) = output;
            register DmaTransferQueue * copy_queue asm("r3") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(copy_queue));
            register DmaCommand * input asm("r2") = copy_queue->begin;
            asm("" : "+l"(input));
            register DmaCommand * copy_output asm("r3") = output;
            asm("" : "+l"(copy_output));
            if (input != old_end)
                do
                {
                    if (copy_output)
                    {
                        register DmaCommand * destination asm("r0") = copy_output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = input;
                        asm("" : "+l"(source));
                        register u32 reserve2 asm("r2");
                        asm("" : "=l"(reserve2));
                        register u32 reserve3 asm("r3");
                        asm("" : "=l"(reserve3));
                        register u32 reserve7 asm("r7");
                        asm("" : "=l"(reserve7));
                        *destination = *source;
                        asm("" : : "l"(menu));
                        asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve7));
                    }
                    ++input;
                    ++copy_output;
                    asm("" : "+l"(input), "+l"(copy_output));
                } while (input != old_end);
            output = copy_output;
            asm("" : "+l"(output));
            u32 insert_count = ({
                register u32 binding asm("r1") =
                    (*INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayThirdQueueCount));
                asm("" : "+l"(binding));
                binding;
            });
            if (insert_count == 1)
            {
                if (output)
                {
                    register DmaCommand * destination asm("r0") = output;
                    asm("" : "+l"(destination));
                    register DmaCommand const * source asm("r1") = value;
                    asm("" : "+l"(source));
                    register u32 reserve5 asm("r5");
                    asm("" : "=l"(reserve5));
                    register u32 reserve6 asm("r6");
                    asm("" : "=l"(reserve6));
                    register u32 reserve7 asm("r7");
                    asm("" : "=l"(reserve7));
                    *destination = *source;
                    asm("" : : "l"(menu));
                    asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                }
                ++output;
                asm("" : "+l"(output));
            }
            else
            {
                u32 remaining = ({
                    register u32 initial asm("r8") = insert_count;
                    asm volatile("" : "+r"(initial));
                    initial;
                });
                register DmaCommand * tail asm("r2") = output;
                asm("" : "+l"(tail));
                if (insert_count)
                    do
                    {
                        asm volatile("cmp %0, #0\n\tbeq .LInventoryInitializeTailSkip2"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "cc", "memory");
                        {
                            register DmaCommand * destination asm("r0") = tail;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = value;
                            asm("" : "+l"(source));
                            register u32 reserve2 asm("r2");
                            asm("" : "=l"(reserve2));
                            register u32 reserve4 asm("r4");
                            asm("" : "=l"(reserve4));
                            register u32 reserve7 asm("r7");
                            asm("" : "=l"(reserve7));
                            *destination = *source;
                            asm("" : : "l"(menu));
                            asm("" : : "l"(reserve2), "l"(reserve4), "l"(reserve7));
                        }
                        asm volatile(".LInventoryInitializeTailSkip2:"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "memory");
                        register i32 minus_one asm("r4") = -1;
                        asm volatile("" : "+l"(minus_one));
                        remaining += minus_one;
                        asm volatile("" : "+h"(remaining));
                        ++tail;
                        asm("" : "+l"(tail));
                    } while (({
                        register u32 input asm("r5") = remaining;
                        asm("" : "+l"(input));
                        u32 test;
                        asm volatile("" : "=l"(test) : "0"(input));
                        test;
                    }));
                output = tail;
                asm("" : "+l"(output));
            }
            register DmaTransferQueue * destroy_queue asm("r6") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(destroy_queue));
            register DmaCommand * destroy_end asm("r2") = destroy_queue->end;
            asm("" : "+l"(destroy_end));
            DmaCommand * destroy_begin = ({
                register DmaCommand * binding asm("r0") = destroy_queue->begin;
                asm("" : "+l"(binding));
                binding;
            });
            register DmaCommand * it asm("r1") = destroy_begin;
            asm("" : "+l"(it));
            if (destroy_begin != destroy_end)
                do
                {
                    ++it;
                    asm("" : "+l"(it));
                } while (it != destroy_end);
            if (destroy_begin)
                free(destroy_begin);
            register u8 * new_end asm("r0") =
                (u8 *)(*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_end));
            new_end += bytes;
            asm("" : "+l"(new_end));
            register DmaCommand * new_begin asm("r1") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_begin));
            register DmaTransferQueue * final_queue asm("r2") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(final_queue));
            final_queue->begin = new_begin;
            final_queue->end = output;
            final_queue->capacity_end = (DmaCommand *)new_end;
        }
    }

    {
        register void * state asm("r5") = __builtin_new(0x4c);
        asm("" : "+l"(state));
        register void * tasks asm("r4") = HardwareContext_GetVBlankTasks(menu);
        asm("" : "+l"(tasks));
        register void * display asm("r3") = HardwareContext_GetDisplayRegisters(menu);
        asm("" : "+l"(display));
        register void * background asm("r0") = (void *)0x0600e800;
        asm("" : "+l"(background));
        u8 * replacement = func_08075B00(state, 100, tasks, display, background);
        register u8 ** owner asm("r6") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(u8 **, kDisplayOptionalStateOwner));
        asm("" : "+l"(owner));
        register u8 * new_state asm("r5") = replacement;
        asm("" : "+l"(new_state));
        register u8 * old_state asm("r4") = *(u8 **)(menu + 0x1c);
        asm("" : "+l"(old_state));
        if (new_state != old_state && old_state)
        {
            register u8 * task asm("r0") = old_state;
            asm("" : "+l"(task));
            task += 40;
            asm("" : "+l"(task));
            func_08075DEC(task, 2);
            register u8 * vector asm("r0") = old_state;
            asm("" : "+l"(vector));
            vector += 24;
            asm("" : "+l"(vector));
            u8 * end = ({
                register u8 * binding asm("r2") = *(u8 **)(vector + 4);
                asm("" : "+l"(binding));
                binding;
            });
            register u8 * it asm("r1") = *(u8 **)(old_state + 24);
            asm("" : "+l"(it));
            if (it != end)
                do
                {
                    it += 64;
                    asm("" : "+l"(it));
                } while (it != end);
            void * allocation = ({
                register void * loaded asm("r0") = *(void **)vector;
                asm("" : "+l"(loaded));
                loaded;
            });
            if (allocation)
                free(allocation);
            __builtin_delete(old_state);
        }
        *owner = new_state;
    }
    {
        register u16 * display asm("r0") = HardwareContext_GetDisplayRegisters(menu);
        asm("" : "+l"(display));
        register u32 value asm("r1") = display[2];
        asm("" : "+l"(value));
        register u32 mask asm("r2") = 32;
        asm("" : "+l"(mask));
        value |= mask;
        asm("" : "+l"(value));
        display[2] = value;
    }
    {
        register u16 * display asm("r0") = HardwareContext_GetDisplayRegisters(menu);
        asm("" : "+l"(display));
        register u32 value asm("r1") = display[2];
        asm("" : "+l"(value));
        register u32 mask asm("r3") = 5888;
        asm("" : "+l"(mask));
        register u32 copy asm("r2") = mask;
        asm("" : "+l"(copy));
        value |= copy;
        asm("" : "+l"(value));
        display[2] = value;
    }
    Irq_AcknowledgeAndEnable(4);
    {
        register u32 irq asm("r0") = Irq_SetHandlerFlags(0, 4);
        asm("" : "+l"(irq));
        register u32 offset asm("r4") = 0x434;
        asm("" : "+l"(offset));
        register u16 * destination asm("r1") = (u16 *)(menu + offset);
        asm("" : "+l"(destination));
        *destination = irq;
    }
    {
        register u32 offset asm("r5") = 0x564;
        asm("" : "+l"(offset));
        register u16 * destination asm("r0") = (u16 *)(menu + offset);
        asm("" : "+l"(destination));
        register u16 coordinate asm("r2") = 232;
        asm("" : "+l"(coordinate));
        *destination = coordinate;
        {
            register u32 offset asm("r6") = 0x566;
            asm("" : "+l"(offset));
            register u16 * destination asm("r1") = (u16 *)(menu + offset);
            asm("" : "+l"(destination));
            register u32 value asm("r0") = 24;
            asm("" : "+l"(value));
            *destination = value;
        }
        {
            register u32 offset asm("r1") = 0x59c;
            asm("" : "+l"(offset));
            register u16 * destination asm("r0") = (u16 *)(menu + offset);
            asm("" : "+l"(destination));
            *destination = coordinate;
        }
    }
    {
        register u32 offset asm("r2") = 0x59e;
        asm("" : "+l"(offset));
        register u16 * destination asm("r1") = (u16 *)(menu + offset);
        asm("" : "+l"(destination));
        register u32 coordinate asm("r0") = 96;
        asm("" : "+l"(coordinate));
        *destination = coordinate;
    }
    {
        register u32 animator_offset asm("r3") = 1612;
        asm("" : "+l"(animator_offset));
        register u8 * animator asm("r0") = menu + animator_offset;
        asm("" : "+l"(animator));
        register void const * resource asm("r1") = *(void const **)animator;
        asm("" : "+l"(resource));
        register InventoryDisplayFrameTable const * table asm("r3") =
            *(InventoryDisplayFrameTable const **)resource;
        asm("" : "+l"(table));
        register u32 frame_offset asm("r2") = *(u16 *)(animator + 12);
        asm("" : "+l"(frame_offset));
        frame_offset <<= 2;
        asm("" : "+l"(frame_offset));
        register u8 ** keys_pointer asm("r4") =
            (u8 **)(*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayFirstKeyframes));
        asm("" : "+l"(keys_pointer));
        register u8 * key asm("r0") = *keys_pointer;
        asm("" : "+l"(key));
        key += frame_offset;
        asm("" : "+l"(key));
        register u32 frame_number asm("r2") = *(u16 *)key;
        asm("" : "+l"(frame_number));
        register InventoryDisplayFrame * output asm("r0") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayFrame *, kDisplayFirstFramePointer));
        asm("" : "+l"(output));
        register InventoryDisplayFrameReader method asm("r3") =
            (InventoryDisplayFrameReader)table->read_frame;
        asm("" : "+l"(method));
        method(output, resource, frame_number);
    }
    {
        register DmaTransferQueue * queued asm("r4") = HardwareContext_GetDmaQueue(menu);
        asm("" : "+l"(queued));
        register void const * data asm("r5") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(void const *, kDisplayFirstPalette));
        asm("" : "+l"(data));
        register u32 handle_offset asm("r6") = 876;
        asm("" : "+l"(handle_offset));
        register u8 * handle asm("r0") = menu + handle_offset;
        asm("" : "+l"(handle));
        register u32 handle_value asm("r1") = *(u32 *)(handle + 4);
        asm("" : "+l"(handle_value));
        register u32 index asm("r2") = ResourceHandle_GetIndex(handle, handle_value);
        asm("" : "+l"(index));
        register void const * data_test asm("r0") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(void const *, kDisplayFirstPalette));
        asm("" : "+l"(data_test));
        register u32 bytes asm("r3") = 0;
        asm("" : "+l"(bytes));
        asm volatile("cmp %1, #0\n\tbeq 1f\n\tldr %1, [sp, #264]\n\tldrh %0, [%1, #4]\n1:"
                     : "+l"(bytes), "+l"(data_test)
                     :
                     : "cc", "memory");
        first_frame_queue = queued;
        asm("" : "+l"(first_frame_queue));
        (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue)) = queued;
        index <<= 5;
        asm("" : "+l"(index));
        register u32 base asm("r1") = 0x05000200;
        asm("" : "+l"(base));
        index += base;
        asm("" : "+l"(index));
        register DmaCommand * command asm("r0") =
            INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand, kDisplayCommand);
        asm("" : "+l"(command));
        DmaCommand_InitializeCopy(command, data, (void *)index, bytes);
    }
    {
        register DmaCommand const * low_value asm("r2") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayCommandPointer));
        asm("" : "+l"(low_value));
        register DmaCommand const * value asm("r10") = low_value;
        asm("" : "+r"(value));
        register DmaTransferQueue * queue asm("r4") = first_frame_queue;
        asm("" : "+l"(queue));
        DmaCommand * end = ({
            register DmaCommand * binding asm("r1") = queue->end;
            asm("" : "+l"(binding));
            binding;
        });
        register DmaCommand * capacity asm("r0") = queue->capacity_end;
        asm("" : "+l"(capacity));
        if (end != capacity)
        {
            if (end)
            {
                register DmaCommand * destination asm("r0") = end;
                asm("" : "+l"(destination));
                register DmaCommand const * source asm("r1") = low_value;
                asm("" : "+l"(source));
                register u32 reserve2 asm("r2");
                asm("" : "=l"(reserve2));
                register u32 reserve6 asm("r6");
                asm("" : "=l"(reserve6));
                register u32 reserve7 asm("r7");
                asm("" : "=l"(reserve7));
                *destination = *source;
                asm("" : : "l"(menu));
                asm("" : : "l"(reserve2), "l"(reserve6), "l"(reserve7));
            }
            {
                register DmaTransferQueue * q asm("r6");
                asm("ldr %0, [sp, #312]" : "=l"(q));
                asm("" : "+l"(q));
                register DmaCommand * next asm("r0") = q->end;
                asm("" : "+l"(next));
                ++next;
                asm("" : "+l"(next));
                q->end = next;
            }
        }
        else
        {
            register DmaCommand * old_end asm("r8") = end;
            asm("" : "+r"(old_end));
            register u32 one asm("r0") = 1;
            asm("" : "+l"(one));
            register u32 * count_address asm("r1") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayFourthQueueCount);
            asm("" : "+l"(count_address));
            *count_address = one;
            asm("" : "+l"(count_address));
            register DmaTransferQueue * q asm("r2") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(q));
            register DmaCommand * begin asm("r0") = q->begin;
            asm("" : "+l"(begin));
            register DmaCommand * previous_end asm("r3") = old_end;
            asm("" : "+l"(previous_end));
            register i32 difference asm("r0") = (u8 *)previous_end - (u8 *)begin;
            asm("" : "+l"(difference));
            register u32 size asm("r4") = difference >> 4;
            asm("" : "+l"(size));
            register u32 * size_address asm("r0") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayFourthQueueSize);
            asm("" : "+l"(size_address));
            *size_address = size;
            register u32 count asm("r2") = *count_address;
            asm("" : "+l"(count));
            if (size < count)
                size_address = count_address;
            asm("" : "+l"(size_address));
            register u32 extra asm("r0") = *size_address;
            asm("" : "+l"(extra));
            u32 new_size = ({
                register u32 result asm("r0") = size + extra;
                asm("" : "+l"(result));
                result;
            });
            register u32 bytes asm("r9");
            DmaCommand * allocation;
            if (new_size)
            {
                register u32 allocation_bytes asm("r4") = new_size * 16;
                asm("" : "+l"(allocation_bytes));
                allocation = (DmaCommand *)malloc(allocation_bytes);
                asm("" : "+l"(allocation));
                bytes = allocation_bytes;
                asm("" : "+r"(bytes));
                if (!allocation)
                    allocation = (DmaCommand *)func_080D3BC0(bytes);
            }
            else
            {
                allocation = 0;
                bytes = 0;
                asm("" : "+r"(bytes));
            }
            register DmaCommand * output asm("r5") = allocation;
            asm("" : "+l"(output));
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation)) = output;
            register DmaTransferQueue * copy_queue asm("r4") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(copy_queue));
            register DmaCommand * input asm("r2") = copy_queue->begin;
            asm("" : "+l"(input));
            register DmaCommand * copy_output asm("r3") = output;
            asm("" : "+l"(copy_output));
            if (input != old_end)
                do
                {
                    if (copy_output)
                    {
                        register DmaCommand * destination asm("r0") = copy_output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = input;
                        asm("" : "+l"(source));
                        register u32 reserve2 asm("r2");
                        asm("" : "=l"(reserve2));
                        register u32 reserve3 asm("r3");
                        asm("" : "=l"(reserve3));
                        register u32 reserve7 asm("r7");
                        asm("" : "=l"(reserve7));
                        *destination = *source;
                        asm("" : : "l"(menu));
                        asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve7));
                    }
                    ++input;
                    ++copy_output;
                    asm("" : "+l"(input), "+l"(copy_output));
                } while (input != old_end);
            output = copy_output;
            asm("" : "+l"(output));
            u32 insert_count = ({
                register u32 binding asm("r1") =
                    (*INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayFourthQueueCount));
                asm("" : "+l"(binding));
                binding;
            });
            if (insert_count == 1)
            {
                if (output)
                {
                    register DmaCommand * destination asm("r0") = output;
                    asm("" : "+l"(destination));
                    register DmaCommand const * source asm("r1") = value;
                    asm("" : "+l"(source));
                    register u32 reserve4 asm("r4");
                    asm("" : "=l"(reserve4));
                    register u32 reserve5 asm("r5");
                    asm("" : "=l"(reserve5));
                    register u32 reserve7 asm("r7");
                    asm("" : "=l"(reserve7));
                    *destination = *source;
                    asm("" : : "l"(menu));
                    asm("" : : "l"(reserve4), "l"(reserve5), "l"(reserve7));
                }
                ++output;
                asm("" : "+l"(output));
            }
            else
            {
                u32 remaining = ({
                    register u32 initial asm("r8") = insert_count;
                    asm volatile("" : "+r"(initial));
                    initial;
                });
                register DmaCommand * tail asm("r2") = output;
                asm("" : "+l"(tail));
                if (insert_count)
                    do
                    {
                        asm volatile("cmp %0, #0\n\tbeq .LInventoryInitializeTailSkip3"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "cc", "memory");
                        {
                            register DmaCommand * destination asm("r0") = tail;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = value;
                            asm("" : "+l"(source));
                            register u32 reserve2 asm("r2");
                            asm("" : "=l"(reserve2));
                            register u32 reserve3 asm("r3");
                            asm("" : "=l"(reserve3));
                            register u32 reserve7 asm("r7");
                            asm("" : "=l"(reserve7));
                            *destination = *source;
                            asm("" : : "l"(menu));
                            asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve7));
                        }
                        asm volatile(".LInventoryInitializeTailSkip3:"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "memory");
                        register i32 minus_one asm("r0") = -1;
                        asm volatile("" : "+l"(minus_one));
                        remaining += minus_one;
                        asm volatile("" : "+h"(remaining));
                        ++tail;
                        asm("" : "+l"(tail));
                    } while (({
                        register u32 input asm("r1") = remaining;
                        asm("" : "+l"(input));
                        u32 test;
                        asm volatile("" : "=l"(test) : "0"(input));
                        test;
                    }));
                output = tail;
                asm("" : "+l"(output));
            }
            register DmaTransferQueue * destroy_queue asm("r3") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(destroy_queue));
            register DmaCommand * destroy_end asm("r2") = destroy_queue->end;
            asm("" : "+l"(destroy_end));
            DmaCommand * destroy_begin = ({
                register DmaCommand * binding asm("r0") = destroy_queue->begin;
                asm("" : "+l"(binding));
                binding;
            });
            register DmaCommand * it asm("r1") = destroy_begin;
            asm("" : "+l"(it));
            if (destroy_begin != destroy_end)
                do
                {
                    ++it;
                    asm("" : "+l"(it));
                } while (it != destroy_end);
            if (destroy_begin)
                free(destroy_begin);
            register u8 * new_end asm("r0") =
                (u8 *)(*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_end));
            new_end += bytes;
            asm("" : "+l"(new_end));
            register DmaCommand * new_begin asm("r4") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_begin));
            register DmaTransferQueue * final_queue asm("r6") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(final_queue));
            final_queue->begin = new_begin;
            final_queue->end = output;
            final_queue->capacity_end = (DmaCommand *)new_end;
        }
    }

    {
        register u32 animator_offset asm("r1") = 1384;
        asm("" : "+l"(animator_offset));
        register u8 * animator asm("r0") = menu + animator_offset;
        asm("" : "+l"(animator));
        register void const * resource asm("r1") = *(void const **)animator;
        asm("" : "+l"(resource));
        register InventoryDisplayFrameTable const * table asm("r3") =
            *(InventoryDisplayFrameTable const **)resource;
        asm("" : "+l"(table));
        register u32 frame_offset asm("r2") = *(u16 *)(animator + 12);
        asm("" : "+l"(frame_offset));
        frame_offset <<= 2;
        asm("" : "+l"(frame_offset));
        register u8 ** keys_pointer asm("r4") =
            (u8 **)(*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplaySecondKeyframes));
        asm("" : "+l"(keys_pointer));
        register u8 * key asm("r0") = *keys_pointer;
        asm("" : "+l"(key));
        key += frame_offset;
        asm("" : "+l"(key));
        register u32 frame_number asm("r2") = *(u16 *)key;
        asm("" : "+l"(frame_number));
        register InventoryDisplayFrame * output asm("r0") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayFrame *, kDisplaySecondFramePointer));
        asm("" : "+l"(output));
        register InventoryDisplayFrameReader method asm("r3") =
            (InventoryDisplayFrameReader)table->read_frame;
        asm("" : "+l"(method));
        method(output, resource, frame_number);
    }
    {
        register DmaTransferQueue * queued asm("r4") = HardwareContext_GetDmaQueue(menu);
        asm("" : "+l"(queued));
        register InventoryDisplaySegment * palette asm("r6") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplaySegment *, kDisplaySecondPalettePointer));
        asm("" : "+l"(palette));
        register void const * data asm("r5") = palette->data;
        asm("" : "+l"(data));
        register u32 handle_offset asm("r1") = 900;
        asm("" : "+l"(handle_offset));
        register u8 * handle asm("r0") = menu + handle_offset;
        asm("" : "+l"(handle));
        register u32 handle_value asm("r1") = *(u32 *)(handle + 4);
        asm("" : "+l"(handle_value));
        register u32 index asm("r2") = ResourceHandle_GetIndex(handle, handle_value);
        asm("" : "+l"(index));
        register void const * data_test asm("r0") = palette->data;
        asm("" : "+l"(data_test));
        register u32 bytes asm("r3") = 0;
        asm("" : "+l"(bytes));
        asm volatile("cmp %1, #0\n\tbeq 1f\n\tldrh %0, [%2, #4]\n1:"
                     : "+l"(bytes), "+l"(data_test)
                     : "l"(palette)
                     : "cc", "memory");
        (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue)) = queued;
        index <<= 5;
        asm("" : "+l"(index));
        register u32 base asm("r4") = 0x05000200;
        asm("" : "+l"(base));
        index += base;
        asm("" : "+l"(index));
        register DmaCommand * command asm("r0") =
            INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand, kDisplayCommand);
        asm("" : "+l"(command));
        DmaCommand_InitializeCopy(command, data, (void *)index, bytes);
    }
    {
        register DmaCommand const * low_value asm("r5") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayCommandPointer));
        asm("" : "+l"(low_value));
        register DmaCommand const * value asm("r10") = low_value;
        asm("" : "+r"(value));
        register DmaTransferQueue * queue asm("r6") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
        asm("" : "+l"(queue));
        DmaCommand * end = ({
            register DmaCommand * binding asm("r1") = queue->end;
            asm("" : "+l"(binding));
            binding;
        });
        register DmaCommand * capacity asm("r0") = queue->capacity_end;
        asm("" : "+l"(capacity));
        if (end != capacity)
        {
            if (end)
            {
                register DmaCommand * destination asm("r0") = end;
                asm("" : "+l"(destination));
                register DmaCommand const * source asm("r1") = low_value;
                asm("" : "+l"(source));
                register u32 reserve5 asm("r5");
                asm("" : "=l"(reserve5));
                register u32 reserve6 asm("r6");
                asm("" : "=l"(reserve6));
                register u32 reserve7 asm("r7");
                asm("" : "=l"(reserve7));
                *destination = *source;
                asm("" : : "l"(menu));
                asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
            }
            {
                register DmaTransferQueue * q asm("r5");
                asm("ldr %0, [sp, #312]" : "=l"(q));
                asm("" : "+l"(q));
                register DmaCommand * next asm("r0") = q->end;
                asm("" : "+l"(next));
                ++next;
                asm("" : "+l"(next));
                q->end = next;
            }
        }
        else
        {
            register DmaCommand * old_end asm("r8") = end;
            asm("" : "+r"(old_end));
            register u32 one asm("r0") = 1;
            asm("" : "+l"(one));
            register u32 * count_address asm("r1") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayFifthQueueCount);
            asm("" : "+l"(count_address));
            *count_address = one;
            asm("" : "+l"(count_address));
            register DmaTransferQueue * q asm("r6");
            asm("ldr %0, [sp, #312]" : "=l"(q));
            asm("" : "+l"(q));
            register DmaCommand * begin asm("r0") = q->begin;
            asm("" : "+l"(begin));
            register DmaCommand * previous_end asm("r2") = old_end;
            asm("" : "+l"(previous_end));
            register i32 difference asm("r0") = (u8 *)previous_end - (u8 *)begin;
            asm("" : "+l"(difference));
            register u32 size asm("r4") = difference >> 4;
            asm("" : "+l"(size));
            register u32 * size_address asm("r0") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayFifthQueueSize);
            asm("" : "+l"(size_address));
            *size_address = size;
            register u32 count asm("r2") = *count_address;
            asm("" : "+l"(count));
            if (size < count)
                size_address = count_address;
            asm("" : "+l"(size_address));
            register u32 extra asm("r0") = *size_address;
            asm("" : "+l"(extra));
            u32 new_size = ({
                register u32 result asm("r0") = size + extra;
                asm("" : "+l"(result));
                result;
            });
            register u32 bytes asm("r9");
            DmaCommand * allocation;
            if (new_size)
            {
                register u32 allocation_bytes asm("r4") = new_size * 16;
                asm("" : "+l"(allocation_bytes));
                allocation = (DmaCommand *)malloc(allocation_bytes);
                asm("" : "+l"(allocation));
                bytes = allocation_bytes;
                asm("" : "+r"(bytes));
                if (!allocation)
                    allocation = (DmaCommand *)func_080D3BC0(bytes);
            }
            else
            {
                allocation = 0;
                bytes = 0;
                asm("" : "+r"(bytes));
            }
            register DmaCommand * output asm("r5") = allocation;
            asm("" : "+l"(output));
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation)) = output;
            register DmaTransferQueue * copy_queue asm("r3") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(copy_queue));
            register DmaCommand * input asm("r2") = copy_queue->begin;
            asm("" : "+l"(input));
            register DmaCommand * copy_output asm("r3") = output;
            asm("" : "+l"(copy_output));
            if (input != old_end)
                do
                {
                    if (copy_output)
                    {
                        register DmaCommand * destination asm("r0") = copy_output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = input;
                        asm("" : "+l"(source));
                        register u32 reserve2 asm("r2");
                        asm("" : "=l"(reserve2));
                        register u32 reserve3 asm("r3");
                        asm("" : "=l"(reserve3));
                        register u32 reserve7 asm("r7");
                        asm("" : "=l"(reserve7));
                        *destination = *source;
                        asm("" : : "l"(menu));
                        asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve7));
                    }
                    ++input;
                    ++copy_output;
                    asm("" : "+l"(input), "+l"(copy_output));
                } while (input != old_end);
            output = copy_output;
            asm("" : "+l"(output));
            u32 insert_count = ({
                register u32 binding asm("r1") =
                    (*INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplayFifthQueueCount));
                asm("" : "+l"(binding));
                binding;
            });
            if (insert_count == 1)
            {
                if (output)
                {
                    register DmaCommand * destination asm("r0") = output;
                    asm("" : "+l"(destination));
                    register DmaCommand const * source asm("r1") = value;
                    asm("" : "+l"(source));
                    register u32 reserve5 asm("r5");
                    asm("" : "=l"(reserve5));
                    register u32 reserve6 asm("r6");
                    asm("" : "=l"(reserve6));
                    register u32 reserve7 asm("r7");
                    asm("" : "=l"(reserve7));
                    *destination = *source;
                    asm("" : : "l"(menu));
                    asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                }
                ++output;
                asm("" : "+l"(output));
            }
            else
            {
                u32 remaining = ({
                    register u32 initial asm("r8") = insert_count;
                    asm volatile("" : "+r"(initial));
                    initial;
                });
                register DmaCommand * tail asm("r2") = output;
                asm("" : "+l"(tail));
                if (insert_count)
                    do
                    {
                        asm volatile("cmp %0, #0\n\tbeq .LInventoryInitializeTailSkip4"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "cc", "memory");
                        {
                            register DmaCommand * destination asm("r0") = tail;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = value;
                            asm("" : "+l"(source));
                            register u32 reserve2 asm("r2");
                            asm("" : "=l"(reserve2));
                            register u32 reserve4 asm("r4");
                            asm("" : "=l"(reserve4));
                            register u32 reserve7 asm("r7");
                            asm("" : "=l"(reserve7));
                            *destination = *source;
                            asm("" : : "l"(menu));
                            asm("" : : "l"(reserve2), "l"(reserve4), "l"(reserve7));
                        }
                        asm volatile(".LInventoryInitializeTailSkip4:"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "memory");
                        register i32 minus_one asm("r4") = -1;
                        asm volatile("" : "+l"(minus_one));
                        remaining += minus_one;
                        asm volatile("" : "+h"(remaining));
                        ++tail;
                        asm("" : "+l"(tail));
                    } while (({
                        register u32 input asm("r5") = remaining;
                        asm("" : "+l"(input));
                        u32 test;
                        asm volatile("" : "=l"(test) : "0"(input));
                        test;
                    }));
                output = tail;
                asm("" : "+l"(output));
            }
            register DmaTransferQueue * destroy_queue asm("r6") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(destroy_queue));
            register DmaCommand * destroy_end asm("r2") = destroy_queue->end;
            asm("" : "+l"(destroy_end));
            DmaCommand * destroy_begin = ({
                register DmaCommand * binding asm("r0") = destroy_queue->begin;
                asm("" : "+l"(binding));
                binding;
            });
            register DmaCommand * it asm("r1") = destroy_begin;
            asm("" : "+l"(it));
            if (destroy_begin != destroy_end)
                do
                {
                    ++it;
                    asm("" : "+l"(it));
                } while (it != destroy_end);
            if (destroy_begin)
                free(destroy_begin);
            register u8 * new_end asm("r0") =
                (u8 *)(*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_end));
            new_end += bytes;
            asm("" : "+l"(new_end));
            register DmaCommand * new_begin asm("r1") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_begin));
            register DmaTransferQueue * final_queue asm("r2") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaTransferQueue *, kDisplayQueue));
            asm("" : "+l"(final_queue));
            final_queue->begin = new_begin;
            final_queue->end = output;
            final_queue->capacity_end = (DmaCommand *)new_end;
        }
    }

    {
        register u32 animator_offset asm("r3") = 1496;
        asm("" : "+l"(animator_offset));
        register u8 * animator asm("r0") = menu + animator_offset;
        asm("" : "+l"(animator));
        register void const * resource asm("r1") = *(void const **)animator;
        asm("" : "+l"(resource));
        register InventoryDisplayFrameTable const * table asm("r3") =
            *(InventoryDisplayFrameTable const **)resource;
        asm("" : "+l"(table));
        register u32 frame_offset asm("r2") = *(u16 *)(animator + 12);
        asm("" : "+l"(frame_offset));
        frame_offset <<= 2;
        asm("" : "+l"(frame_offset));
        register u8 ** keys_pointer asm("r4") =
            (u8 **)(*INVENTORY_DISPLAY_STACK_ADDRESS(u8 *, kDisplayThirdKeyframes));
        asm("" : "+l"(keys_pointer));
        register u8 * key asm("r0") = *keys_pointer;
        asm("" : "+l"(key));
        key += frame_offset;
        asm("" : "+l"(key));
        register u32 frame_number asm("r2") = *(u16 *)key;
        asm("" : "+l"(frame_number));
        register InventoryDisplayFrame * output asm("r0") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplayFrame *, kDisplayThirdFramePointer));
        asm("" : "+l"(output));
        register InventoryDisplayFrameReader method asm("r3") =
            (InventoryDisplayFrameReader)table->read_frame;
        asm("" : "+l"(method));
        method(output, resource, frame_number);
    }
    {
        register DmaTransferQueue * queued asm("r4") = HardwareContext_GetDmaQueue(menu);
        asm("" : "+l"(queued));
        register InventoryDisplaySegment * palette asm("r6") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(InventoryDisplaySegment *, kDisplayThirdPalettePointer));
        asm("" : "+l"(palette));
        register void const * data asm("r5") = palette->data;
        asm("" : "+l"(data));
        register u32 handle_offset asm("r1") = 924;
        asm("" : "+l"(handle_offset));
        register u8 * handle asm("r0") = menu + handle_offset;
        asm("" : "+l"(handle));
        register u32 handle_value asm("r1") = *(u32 *)(handle + 4);
        asm("" : "+l"(handle_value));
        register u32 index asm("r2") = ResourceHandle_GetIndex(handle, handle_value);
        asm("" : "+l"(index));
        register void const * data_test asm("r0") = palette->data;
        asm("" : "+l"(data_test));
        register u32 bytes asm("r3") = 0;
        asm("" : "+l"(bytes));
        asm volatile("cmp %1, #0\n\tbeq 1f\n\tldrh %0, [%2, #4]\n1:"
                     : "+l"(bytes), "+l"(data_test)
                     : "l"(palette)
                     : "cc", "memory");
        last_frame_queue = queued;
        asm("" : "+l"(last_frame_queue));
        index <<= 5;
        asm("" : "+l"(index));
        register u32 base asm("r4") = 0x05000200;
        asm("" : "+l"(base));
        index += base;
        asm("" : "+l"(index));
        register DmaCommand * command asm("r0") =
            INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand, kDisplayCommand);
        asm("" : "+l"(command));
        DmaCommand_InitializeCopy(command, data, (void *)index, bytes);
    }
    {
        register DmaCommand const * low_value asm("r5") =
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayCommandPointer));
        asm("" : "+l"(low_value));
        register DmaCommand const * value asm("r8") = low_value;
        asm("" : "+r"(value));
        register DmaTransferQueue * queue asm("r6") = last_frame_queue;
        asm("" : "+l"(queue));
        DmaCommand * end = ({
            register DmaCommand * binding asm("r1") = queue->end;
            asm("" : "+l"(binding));
            binding;
        });
        register DmaCommand * capacity asm("r0") = queue->capacity_end;
        asm("" : "+l"(capacity));
        if (end != capacity)
        {
            if (end)
            {
                register DmaCommand * destination asm("r0") = end;
                asm("" : "+l"(destination));
                register DmaCommand const * source asm("r1") = value;
                asm("" : "+l"(source));
                register u32 reserve4 asm("r4");
                asm("" : "=l"(reserve4));
                register u32 reserve5 asm("r5");
                asm("" : "=l"(reserve5));
                register u32 reserve6 asm("r6");
                asm("" : "=l"(reserve6));
                *destination = *source;
                asm("" : : "l"(reserve4), "l"(reserve5), "l"(reserve6));
            }
            {
                register DmaTransferQueue * q asm("r6") = queue;
                asm("" : "+l"(q));
                register DmaCommand * next asm("r0") = q->end;
                asm("" : "+l"(next));
                ++next;
                asm("" : "+l"(next));
                q->end = next;
            }
        }
        else
        {
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayOldEnd)) = end;
            register u32 one asm("r0") = 1;
            asm("" : "+l"(one));
            register u32 * count_address asm("r1") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplaySixthQueueCount);
            asm("" : "+l"(count_address));
            *count_address = one;
            asm("" : "+l"(count_address));
            register DmaTransferQueue * q asm("r6") = queue;
            asm("" : "+l"(q));
            register DmaCommand * begin asm("r0") = q->begin;
            asm("" : "+l"(begin));
            register DmaCommand * previous_end asm("r4") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayOldEnd));
            asm("" : "+l"(previous_end));
            register i32 difference asm("r0") = (u8 *)previous_end - (u8 *)begin;
            asm("" : "+l"(difference));
            register u32 size asm("r4") = difference >> 4;
            asm("" : "+l"(size));
            register u32 * size_address asm("r0") =
                INVENTORY_DISPLAY_STACK_ADDRESS(u32, kDisplaySixthQueueSize);
            asm("" : "+l"(size_address));
            *size_address = size;
            register u32 count asm("r2") = *count_address;
            asm("" : "+l"(count));
            register u32 * saved_count asm("r10") = count_address;
            asm("" : "+r"(saved_count));
            if (size < count)
                size_address = saved_count;
            asm("" : "+l"(size_address));
            register u32 extra asm("r0") = *size_address;
            asm("" : "+l"(extra));
            u32 new_size = ({
                register u32 result asm("r0") = size + extra;
                asm("" : "+l"(result));
                result;
            });
            register u32 bytes asm("r9");
            DmaCommand * allocation;
            if (new_size)
            {
                register u32 allocation_bytes asm("r4") = new_size * 16;
                asm("" : "+l"(allocation_bytes));
                allocation = (DmaCommand *)malloc(allocation_bytes);
                asm("" : "+l"(allocation));
                bytes = allocation_bytes;
                asm("" : "+r"(bytes));
                if (!allocation)
                    allocation = (DmaCommand *)func_080D3BC0(bytes);
            }
            else
            {
                allocation = 0;
                bytes = 0;
                asm("" : "+r"(bytes));
            }
            register DmaCommand * output asm("r5") = allocation;
            asm("" : "+l"(output));
            (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation)) = output;
            register DmaTransferQueue * copy_queue asm("r6") = queue;
            asm("" : "+l"(copy_queue));
            register DmaCommand * input asm("r2") = copy_queue->begin;
            asm("" : "+l"(input));
            register DmaCommand * copy_output asm("r3") = output;
            asm("" : "+l"(copy_output));
            if (input != ({
                    register DmaCommand * limit asm("r5");
                    asm("ldr %0, [sp, #320]" : "=l"(limit));
                    limit;
                }))
                do
                {
                    if (copy_output)
                    {
                        register DmaCommand * destination asm("r0") = copy_output;
                        asm("" : "+l"(destination));
                        register DmaCommand const * source asm("r1") = input;
                        asm("" : "+l"(source));
                        register u32 reserve2 asm("r2");
                        asm("" : "=l"(reserve2));
                        register u32 reserve3 asm("r3");
                        asm("" : "=l"(reserve3));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        *destination = *source;
                        asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                    }
                    ++input;
                    ++copy_output;
                    asm("" : "+l"(input), "+l"(copy_output));
                } while (input != ({
                             register DmaCommand * limit asm("r7");
                             asm("ldr %0, [sp, #320]" : "=l"(limit));
                             limit;
                         }));
            output = copy_output;
            asm("" : "+l"(output));
            u32 insert_count = ({
                register u32 binding asm("r1") = *saved_count;
                asm("" : "+l"(binding));
                binding;
            });
            if (insert_count == 1)
            {
                if (output)
                {
                    register DmaCommand * destination asm("r0") = output;
                    asm("" : "+l"(destination));
                    register DmaCommand const * source asm("r1") = value;
                    asm("" : "+l"(source));
                    register u32 reserve5 asm("r5");
                    asm("" : "=l"(reserve5));
                    register u32 reserve6 asm("r6");
                    asm("" : "=l"(reserve6));
                    register u32 reserve7 asm("r7");
                    asm("" : "=l"(reserve7));
                    *destination = *source;
                    asm("" : : "l"(menu));
                    asm("" : : "l"(reserve5), "l"(reserve6), "l"(reserve7));
                }
                ++output;
                asm("" : "+l"(output));
            }
            else
            {
                register u32 remaining asm("r3") = insert_count;
                asm volatile("" : "+l"(remaining));
                register DmaCommand * tail asm("r2") = output;
                asm("" : "+l"(tail));
                if (remaining)
                    do
                    {
                        asm volatile("cmp %0, #0\n\tbeq .LInventoryInitializeTailSkip5"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "cc", "memory");
                        {
                            register DmaCommand * destination asm("r0") = tail;
                            asm("" : "+l"(destination));
                            register DmaCommand const * source asm("r1") = value;
                            asm("" : "+l"(source));
                            register u32 reserve2 asm("r2");
                            asm("" : "=l"(reserve2));
                            register u32 reserve3 asm("r3");
                            asm("" : "=l"(reserve3));
                            register u32 reserve6 asm("r6");
                            asm("" : "=l"(reserve6));
                            *destination = *source;
                            asm("" : : "l"(reserve2), "l"(reserve3), "l"(reserve6));
                        }
                        asm volatile(".LInventoryInitializeTailSkip5:"
                                     : "+l"(tail), "+r"(value)
                                     :
                                     : "memory");
                        --remaining;
                        asm volatile("" : "+l"(remaining));
                        ++tail;
                        asm("" : "+l"(tail));
                    } while (remaining);
                output = tail;
                asm("" : "+l"(output));
            }
            register DmaTransferQueue * destroy_queue asm("r6") = queue;
            asm("" : "+l"(destroy_queue));
            register DmaCommand * destroy_end asm("r2") = destroy_queue->end;
            asm("" : "+l"(destroy_end));
            DmaCommand * destroy_begin = ({
                register DmaCommand * binding asm("r0") = destroy_queue->begin;
                asm("" : "+l"(binding));
                binding;
            });
            register DmaCommand * it asm("r1") = destroy_begin;
            asm("" : "+l"(it));
            if (destroy_begin != destroy_end)
                do
                {
                    ++it;
                    asm("" : "+l"(it));
                } while (it != destroy_end);
            if (destroy_begin)
                free(destroy_begin);
            register u8 * new_end asm("r0") =
                (u8 *)(*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_end));
            new_end += bytes;
            asm("" : "+l"(new_end));
            register DmaCommand * new_begin asm("r7") =
                (*INVENTORY_DISPLAY_STACK_ADDRESS(DmaCommand *, kDisplayAllocation));
            asm("" : "+l"(new_begin));
            register DmaTransferQueue * final_queue asm("r6") = queue;
            asm("" : "+l"(final_queue));
            final_queue->begin = new_begin;
            final_queue->end = output;
            final_queue->capacity_end = (DmaCommand *)new_end;
        }
    }
}

#undef INVENTORY_DISPLAY_STACK_ADDRESS
