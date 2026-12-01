#include "g5_context.hh"
#include "dma_queue.hh"
#include <stdlib.h>
EC u16 *HardwareContext_GetDisplayRegisters(void *);
EC DmaTransferQueue *HardwareContext_GetDmaQueue(void *);
EC void Dma3_Fill(u32,void *,u32);
EC void Dma3_Copy(void const *,void *,u32);
EC void OpenMessageWindow(void *);
EC void *func_080D3BC0(u32);
EC u8 const * const gUnk_080F9F70;
EC u32 const gUnk_080F9F74;
EC u16 const * const gUnk_080F9F78;
EC u8 const gUnk_08750C8C[];
struct MessageGraphicsSegment
{
    void const *data;
    u16 size;
};
struct MessageGraphicsFrame
{
    MessageGraphicsSegment objects,tiles,palettes,extras;
};
struct MessageGraphicsFrameTable
{
    u32 prefix[4];
    void (*read_frame_into)(MessageGraphicsFrame *,void const *,u32);
};
struct MessageDisplayWork
{
    u32 scratch;
    DmaCommand command;
    MessageGraphicsFrame frame;
    u32 old_size,count;
    MessageGraphicsSegment *tiles,*palettes;
    u8 *animator,*window;
    MessageGraphicsFrame *view;
    DmaCommand *old_end,*saved_allocation;
};
typedef char MessageDisplayLayoutCheck[sizeof(MessageDisplayWork)==88 && offsetof(MessageDisplayWork,command)==4 && offsetof(MessageDisplayWork,frame)==20 && offsetof(MessageDisplayWork,old_size)==52 && offsetof(MessageDisplayWork,tiles)==60 && offsetof(MessageDisplayWork,view)==76 && offsetof(MessageDisplayWork,saved_allocation)==84 ? 1 : -1];
static inline u32 const *SelectDmaGrowthSize(u32 size, u32 count, u32 const * size_address, u32 const * count_address)
{
    return size < count ? count_address : size_address;
}
EC SECTION(".text.g5_080CD620") void InventoryMenu_InitializeMessageDisplay(u8 *input) // 0x080CD620
{
    u32 scratch;
    DmaCommand command;
    MessageGraphicsFrame frame;
    asm("" : "=m"(scratch),"=m"(command.is_fill),"=m"(frame.objects.data));
    u32 old_size,count;
    asm ("" : "=m"(old_size), "=m"(count));
    MessageGraphicsSegment *tiles,*palettes;
    u8 *animator,*window;
    MessageGraphicsFrame *view;
    asm ("" : "=m"(tiles),"=m"(palettes),"=m"(animator),"=m"(window),"=m"(view));
    register u8 *menu asm("r8")=input;
    asm ("" : "+r"(menu));
    {
        register u16 *display asm("r0")=HardwareContext_GetDisplayRegisters(input);
        asm ("" : "+l"(display));
        register u8 *scratch_stack asm("sp");
        asm("" : "=r"(scratch_stack));
        register u16 *temporary asm("r2")=(u16 *)scratch_stack;
        asm ("" : "+l"(temporary));
        register u32 bits asm("r3")=0x1d40;
        asm ("" : "+l"(bits));
        register u32 copy asm("r1")=bits;
        asm ("" : "+l"(copy));
        *temporary=copy;
        display[4]=copy;
    }
    {
        register u16 *display asm("r0")=HardwareContext_GetDisplayRegisters(menu);
        asm ("" : "+l"(display));
        register u8 *scratch_stack asm("sp");
        asm("" : "=r"(scratch_stack));
        register u16 *temporary asm("r2")=(u16 *)scratch_stack;
        asm ("" : "+l"(temporary));
        register u32 bits asm("r4")=0x1e41;
        asm ("" : "+l"(bits));
        register u32 copy asm("r1")=bits;
        asm ("" : "+l"(copy));
        *temporary=copy;
        display[5]=copy;
    }
    {
        register u16 *display asm("r0")=HardwareContext_GetDisplayRegisters(menu);
        asm ("" : "+l"(display));
        register u8 *scratch_stack asm("sp");
        asm("" : "=r"(scratch_stack));
        register u16 *temporary asm("r2")=(u16 *)scratch_stack;
        asm ("" : "+l"(temporary));
        register u32 bits asm("r5")=0x3f42;
        asm ("" : "+l"(bits));
        register u32 copy asm("r1")=bits;
        asm ("" : "+l"(copy));
        *temporary=copy;
        display[6]=copy;
    }
    register u32 fill asm("r4")=0xffffffff;
    asm ("" : "+l"(fill));
    register void *first_vram asm("r1")=(void *)0x0600f000;
    asm("" : "+l"(first_vram));
    register u32 clear_bytes asm("r5")=0x800;
    asm ("" : "+l"(clear_bytes));
    Dma3_Fill(fill,first_vram,clear_bytes);
    register void *background asm("r6")=(void *)0x0600f800;
    asm ("" : "+l"(background));
    Dma3_Fill(fill,background,clear_bytes);
    register void *vram asm("r4")=(void *)0x06000000;
    asm ("" : "+l"(vram));
    Dma3_Fill(0,vram,0x8000);
    {
        register u16 *display asm("r0")=HardwareContext_GetDisplayRegisters(menu);
        asm ("" : "+l"(display));
        register u8 *scratch_stack asm("sp");
        asm("" : "=r"(scratch_stack));
        register u16 *temporary asm("r2")=(u16 *)scratch_stack;
        asm ("" : "+l"(temporary));
        register u32 bits asm("r7")=0x1640;
        asm ("" : "+l"(bits));
        register u32 copy asm("r1")=bits;
        asm ("" : "+l"(copy));
        *temporary=copy;
        display[0]=copy;
    }
    Dma3_Copy(gUnk_080F9F78,(void *)0x05000000,0x20);
    Dma3_Copy(gUnk_080F9F70,vram,gUnk_080F9F74);
    Dma3_Fill(0x00030003,background,clear_bytes);
    register u8 *saved_command_stack asm("sp");
    asm("" : "=r"(saved_command_stack));
    register DmaCommand *command_pointer asm("r4")=(DmaCommand *)(saved_command_stack+4);
    asm ("" : "+l"(command_pointer));
    register u8 *view_stack asm("sp");
    asm("" : "=r"(view_stack));
    register u8 *view_address asm("r0")=view_stack;
    asm("" : "+l"(view_address));
    view_address+=20;
    asm("" : "+l"(view_address));
    view=(MessageGraphicsFrame *)view_address;
    asm ("" : "+m"(view));
    register u8 *tiles_stack asm("sp");
    asm("" : "=r"(tiles_stack));
    register u8 *tiles_address asm("r1")=tiles_stack;
    asm("" : "+l"(tiles_address));
    tiles_address+=28;
    asm("" : "+l"(tiles_address));
    tiles=(MessageGraphicsSegment *)tiles_address;
    asm ("" : "+m"(tiles));
    register u8 *palettes_stack asm("sp");
    asm("" : "=r"(palettes_stack));
    register u8 *palettes_address asm("r2")=palettes_stack;
    asm("" : "+l"(palettes_address));
    palettes_address+=36;
    asm("" : "+l"(palettes_address));
    palettes=(MessageGraphicsSegment *)palettes_address;
    asm ("" : "+m"(palettes));
    register u32 left asm("r3")=8;
    asm ("" : "+l"(left));
    register u32 right asm("r2")=2;
    asm ("" : "+l"(right));
    register u16 *divider asm("r0")=(u16 *)0x0600f81c;
    asm ("" : "+l"(divider));
    register int row asm("r1")=19;
    asm ("" : "+l"(row));
    do
    {
        divider[0]=left;
        divider[1]=right;
        divider+=32;
        --row;
    }
    while(row>=0);
    Dma3_Fill(0x03ff03ff,(void *)0x0600f000,0x800);
    register DmaTransferQueue *queue asm("r6")=HardwareContext_GetDmaQueue(menu);
    asm ("" : "+l"(queue));
    register void const *command_source asm("r1")=gUnk_08750C8C;
    asm("" : "+l"(command_source));
    register u8 *command_stack asm("sp");
    asm("" : "=r"(command_stack));
    register DmaCommand *command_destination asm("r0")=(DmaCommand *)(command_stack+4);
    asm("" : "+l"(command_destination));
    register void *command_vram asm("r2")=(void *)0x06000400;
    asm("" : "+l"(command_vram));
    DmaCommand_InitializeCopy(command_destination,command_source,command_vram,0x1c0);
    {
        register DmaCommand const *value asm("r9")=command_pointer;
        asm ("" : "+r"(value));
        register DmaCommand *end asm("r1")=queue->end;
        asm ("" : "+l"(end));
        register DmaCommand *capacity asm("r0")=queue->capacity_end;
        asm ("" : "+l"(capacity));
        if(end!=capacity)
        {
            if(end)
            {
                register DmaCommand *destination asm("r0")=end;
                asm ("" : "+l"(destination));
                register DmaCommand const *source asm("r1")=value;
                asm ("" : "+l"(source));
                register u32 reserved asm("r2");
                asm ("" : "=r"(reserved));
                *destination=*source;
                asm ("" : : "r"(reserved));
            }
            ++queue->end;
            register u8 *a asm("r7")=menu+0x44;
            asm ("" : "+l"(a));
            animator=a;
            asm ("" : "+m"(animator));
            register u8 *w asm("r0")=menu+0x80;
            asm ("" : "+l"(w));
            window=w;
            asm ("" : "+m"(window));
        }
        else
        {
            asm ("" : "=m"(old_size), "=m"(count));
            DmaCommand *old_end, *saved_allocation;
            old_end=end;
            asm ("" : "+m"(old_end));
            register u32 count_value asm("r0")=1;
            asm ("" : : "l"(count_value));
            count=count_value;
            asm("" : "+m"(count));
            register DmaCommand *begin asm("r1")=queue->begin;
            asm ("" : "+l"(begin));
            register DmaCommand *previous_end asm("r2")=old_end;
            asm ("" : "+l"(previous_end));
            register i32 difference asm("r0")=(u8 *)previous_end-(u8 *)begin;
            asm ("" : "+l"(difference));
            register u32 cached_size asm("r4")=difference>>4;
            asm ("" : "+l"(cached_size));
            old_size=cached_size;
            register u32 const *count_address asm("r2")=&count;
            asm ("" : "+l"(count_address));
            register u32 const *growth_address asm("r0")=&old_size;
            asm ("" : "+l"(growth_address));
            growth_address=SelectDmaGrowthSize(cached_size,1,growth_address,count_address);
            register u32 growth asm("r0")=*growth_address;
            asm ("" : "+l"(growth));
            u32 size=(
            {
                register u32 result asm("r0")=cached_size+growth;
                asm("" : "+l"(result));
                result;
            });
            register u32 bytes asm("r10");
            DmaCommand *allocation;
            if(size!=0)
            {
                register u32 allocation_bytes asm("r4")=size*sizeof(DmaCommand);
                asm ("" : "+l"(allocation_bytes));
                allocation=(DmaCommand *)malloc(allocation_bytes);
                asm ("" : "+l"(allocation));
                bytes=allocation_bytes;
                asm ("" : "+r"(bytes));
                if(allocation==0) allocation=(DmaCommand *)func_080D3BC0(bytes);
                begin=queue->begin;
            }
            else
            {
                allocation=0;
                bytes=0;
                asm ("" : "+r"(bytes));
            }
            register DmaCommand *output asm("r5")=allocation;
            asm ("" : "+l"(output));
            saved_allocation=output;
            asm ("" : "+m"(saved_allocation));
            register DmaCommand *input asm("r2")=begin;
            asm ("" : "+l"(input));
            register DmaCommand *copy_output asm("r3")=output;
            asm ("" : "+l"(copy_output));
            register u8 *a asm("r4")=menu+0x44;
            asm ("" : "+l"(a));
            animator=a;
            asm ("" : "+m"(animator));
            register u8 *w asm("r5")=menu+0x80;
            asm ("" : "+l"(w));
            window=w;
            asm ("" : "+m"(window));
            if(input!=(
            {
                register DmaCommand *limit asm("r7")=old_end;
                asm("" : "+l"(limit));
                limit;
            }))do
            {
                if(copy_output) *copy_output=*input;
                ++input;
                ++copy_output;
            }
            while(input!=old_end);
            output=copy_output;
            asm ("" : "+l"(output));
            register u32 insert_count asm("r0")=count;
            asm ("" : "+l"(insert_count));
            if(insert_count==1)
            {
                if(output)
                {
                    register DmaCommand *destination asm("r0")=output;
                    asm ("" : "+l"(destination));
                    register DmaCommand const *source asm("r1")=value;
                    asm ("" : "+l"(source));
                    register u32 reserve asm("r7");
                    asm ("" : "=r"(reserve));
                    *destination=*source;
                    asm ("" : : "r"(reserve));
                }
                ++output;
            }
            else
            {
                register u32 remaining asm("r3")=insert_count;
                asm ("" : "+l"(remaining));
                DmaCommand *tail=output;
                register u32 tail_reserved0 asm("r0");
                register u32 tail_reserved1 asm("r1");
                register u32 tail_reserved4 asm("r4");
                register u32 tail_reserved5 asm("r5");
                register u32 tail_reserved7 asm("r7");
                asm("" : "=l"(tail_reserved0),"=l"(tail_reserved1),"=l"(tail_reserved4),"=l"(tail_reserved5),"=l"(tail_reserved7) : "l"(tail));
                asm("" : : "l"(tail_reserved0),"l"(tail_reserved1),"l"(tail_reserved4),"l"(tail_reserved5),"l"(tail_reserved7),"l"(tail));
                while(remaining!=0)
                {
                    asm("" : "+l"(tail));
                    if(tail)*tail=*value;
                    --remaining;
                    asm("" : "+l"(remaining));
                    ++tail;
                }
                output=tail;
                asm ("" : "+l"(output));
            }
            register DmaCommand *destroy_end asm("r2")=queue->end;
            asm ("" : "+l"(destroy_end));
            register DmaCommand *destroy_begin asm("r1")=queue->begin;
            asm ("" : "+l"(destroy_begin));
            DmaCommand *it=destroy_begin;
            if(destroy_begin!=destroy_end) do
            {
                ++it;
            }
            while(it!=destroy_end);
            if(destroy_begin)free(destroy_begin);
            register u8 *new_end asm("r0")=(u8 *)saved_allocation;
            asm ("" : "+l"(new_end));
            new_end+=bytes;
            asm ("" : "+l"(new_end));
            DmaCommand *new_begin=saved_allocation;
            asm ("" : "+l"(new_begin) : "l"(queue), "l"(output), "l"(new_end) : "r1", "r2", "r3", "r4");
            queue->begin=new_begin;
            queue->end=output;
            queue->capacity_end=(DmaCommand *)new_end;
        }
    }
    register u8 *owner asm("r0")=menu;
    asm("" : "+l"(owner));
    register void const *resource asm("r1")=*(void const **)(owner+0x44);
    asm("" : "+l"(resource));
    register MessageGraphicsFrameTable const *table asm("r3")=*(MessageGraphicsFrameTable const **)resource;
    asm("" : "+l"(table));
    register u8 *animation asm("r4")=animator;
    asm("" : "+l"(animation));
    register u32 index asm("r2")=*(u16 *)(animation+12);
    asm("" : "+l"(index));
    index*=4;
    asm("" : "+l"(index));
    register u8 *keys asm("r0")=*(u8 **)(owner+0x48);
    asm("" : "+l"(keys));
    keys+=index;
    asm("" : "+l"(keys));
    index=*(u16 *)keys;
    asm("" : "+l"(index));
    table->read_frame_into(view,resource,index);
    asm("" : : : "memory");
    register u8 *tile_stack asm("sp");
    asm("" : "=r"(tile_stack));
    void const *tile_source=(
    {
        register void const *result asm("r0")=*(void const **)(tile_stack+0x1c);
        asm("" : "+l"(result));
        result;
    });
    register u32 tile_size asm("r2")=0;
    asm("" : "+l"(tile_size));
    if(tile_source)
    {
        register MessageGraphicsSegment *tile_segment asm("r5")=tiles;
        asm("" : "+l"(tile_segment));
        tile_size=tile_segment->size;
    }
    Dma3_Copy(tile_source,(void *)0x06000380,tile_size);
    register u8 *palette_stack asm("sp");
    asm("" : "=r"(palette_stack));
    register void const *palette_source asm("r0")=*(void const **)(palette_stack+0x24);
    asm("" : "+l"(palette_source));
    register u32 palette_size asm("r2")=0;
    asm("" : "+l"(palette_size));
    asm volatile(
        "cmp %0, #0\n\t"
        "beq 1f\n\t"
        "ldr r7, %2\n\t"
        "ldrh %1, [r7, #4]\n"
        "1:"
        : "+l"(palette_source), "+l"(palette_size)
        : "m"(palettes)
        : "r7", "cc", "memory");
    Dma3_Copy(palette_source,(void *)0x05000020,palette_size);
    OpenMessageWindow(window);
}
