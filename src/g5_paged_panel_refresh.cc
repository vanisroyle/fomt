#include "g5_graphics.hh"
#include "dma_queue.hh"
#include <stdlib.h>
EC void *func_080D3BC0(u32);
// Palette stack arguments occupy full ABI words.
EC void QueuePagedPanelNumberDrawWordPalette(u8 *,u32,void *,u16,u32,u32) asm("QueuePagedPanelNumberDraw");
EC void QueuePagedPanelTileDrawWordPalette(u8 *,void *,u16,u32,u32,u32,u32) asm("QueuePagedPanelTileDraw");
EC DmaTransferQueue *HardwareContext_GetDmaQueue(void *);
EC u32 ResourceHandle_GetIndex(void *,u32);
struct PageFrame
{
    void const *objects;
    u16 count;
    void const *tiles;
    u16 tile_bytes;
    void const *palettes;
    u16 palette_bytes;
    void const *extras;
    u16 extra_count;
};
struct PageFrameSource
{
    struct Table
    {
        u32 prefix[4];
        PageFrame (*read)(PageFrameSource const *,u32);
    } const *table;
};
struct PageUploadWork
{
    u32 outgoing[3];
    PageFrame frame;
    DmaCommand command;
    u32 size,count;
    u16 *second_x,*second_y,*first_x,*first_y;
    u32 *page;
    DmaTransferQueue *queue;
    DmaCommand *allocation;
};
typedef char PageUploadLayoutCheck[sizeof(PageFrame)==32 && sizeof(PageUploadWork)==96 && offsetof(PageUploadWork,frame)==12 && offsetof(PageUploadWork,command)==44 && offsetof(PageUploadWork,second_x)==68 && offsetof(PageUploadWork,queue)==88 && offsetof(PageUploadWork,allocation)==92 ? 1 : -1];
static inline u32 const *Growth(u32 size,u32 count,u32 const *a,u32 const *b)
{
    return size<count?b:a;
}
EC SECTION(".text.g5_080CE598") void InventoryMenu_RefreshPagedDrawPanel(u8 *input) // 0x080CE598
{
    register u8 *panel asm("r6")=input;
    asm ("" : "+l"(panel));
    register u8 *source_field asm("r0")=input+0x50;
    asm ("" : "+l"(source_field));
    register PageFrameSource const *source asm("r1")=*(PageFrameSource const **)(panel+0x50);
    asm ("" : "+l"(source));
    register PageFrameSource::Table const *table asm("r3")=source->table;
    asm ("" : "+l"(table));
    register u32 frame_offset asm("r2")=*(u16 *)(source_field+0xc);
    asm ("" : "+l"(frame_offset));
    frame_offset<<=2;
    asm ("" : "+l"(frame_offset));
    register u8 const *keys asm("r0")=*(u8 const **)(panel+0x54);
    asm ("" : "+l"(keys));
    keys+=frame_offset;
    asm ("" : "+l"(keys));
    register u32 frame_id asm("r2")=*(u16 *)keys;
    asm ("" : "+l"(frame_id));
    PageFrame frame=table->read(source,frame_id);
    DmaCommand command;
    u32 queue_size,insert_count;
    u16 *second_x,*second_y,*first_x,*first_y;
    u32 *page;
    DmaTransferQueue *queue_storage;
    DmaCommand *saved_allocation;
    asm ("" : "=m"(command.is_fill),"=m"(queue_size),"=m"(insert_count),"=m"(second_x),"=m"(second_y),"=m"(first_x),"=m"(first_y),"=m"(page),"=m"(queue_storage),"=m"(saved_allocation));
    register DmaTransferQueue *queue asm("r5")=HardwareContext_GetDmaQueue(*(void **)panel);
    asm ("" : "+l"(queue));
    register u8 const *slice asm("r4")=(u8 const *)&frame.palettes;
    asm ("" : "+l"(slice));
    register void const *palette_low asm("r0")=frame.palettes;
    asm ("" : "+l"(palette_low));
    register void const *palette asm("r8")=palette_low;
    asm ("" : "+r"(palette));
    register u8 *palette_handle asm("r0")=panel+0x14;
    asm ("" : "+l"(palette_handle));
    register u32 palette_index asm("r2")=ResourceHandle_GetIndex(palette_handle,*(u32 *)(palette_handle+4));
    asm ("" : "+l"(palette_index));
    register void const *data asm("r0")=frame.palettes;
    asm ("" : "+l"(data));
    register u32 palette_bytes asm("r3")=0;
    asm ("" : "+l"(palette_bytes));
    if(data)palette_bytes=*(u16 const *)(slice+4);
    queue_storage=queue;
    asm ("" : "+m"(queue_storage));
    palette_index<<=5;
    asm ("" : "+l"(palette_index));
    register u32 base asm("r1")=0x05000200;
    asm ("" : "+l"(base));
    palette_index+=base;
    asm ("" : "+l"(palette_index));
    register u8 *init_stack asm("sp");
    asm ("" : "=r"(init_stack));
    register DmaCommand *init_destination asm("r0")=(DmaCommand *)(init_stack+offsetof(PageUploadWork,command));
    asm ("" : "+l"(init_destination));
    register void const *init_source asm("r1")=palette;
    asm ("" : "+l"(init_source));
    DmaCommand_InitializeCopy(init_destination,init_source,(void *)palette_index,palette_bytes);
    register u8 *stack asm("sp");
    asm ("" : "=r"(stack));
    register DmaCommand *command_low asm("r2")=(DmaCommand *)(stack+offsetof(PageUploadWork,command));
    asm ("" : "+l"(command_low));
    register DmaCommand const *value asm("r9")=command_low;
    asm ("" : "+r"(value));
    DmaCommand *end=queue->end;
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
            register u32 reserve2 asm("r2"),reserve7 asm("r7");
            asm ("" : "=l"(reserve2),"=l"(reserve7));
            *destination=*source;
            asm ("" : : "l"(reserve2),"l"(reserve7));
        }
        DmaTransferQueue *stored_queue=queue_storage;
        asm ("" : "+&l"(stored_queue) : "l"(panel) : "r0","r1","r2","r3","r4","r5");
        ++stored_queue->end;
        {
            register u16 *x1 asm("r0")=(u16 *)(panel+0x4c);
            asm ("" : "+l"(x1));
            first_x=x1;
            asm ("" : "+m"(first_x));
            register u16 *y1 asm("r1")=(u16 *)(panel+0x4e);
            asm ("" : "+l"(y1));
            first_y=y1;
            asm ("" : "+m"(first_y));
            register u16 *x2 asm("r2")=(u16 *)(panel+0x84);
            asm ("" : "+l"(x2));
            second_x=x2;
            asm ("" : "+m"(second_x));
            register u16 *y2 asm("r3")=(u16 *)(panel+0x86);
            asm ("" : "+l"(y2));
            second_y=y2;
            asm ("" : "+m"(second_y));
            register u32 *p asm("r4")=(u32 *)(panel+0xbc);
            asm ("" : "+l"(p));
            page=p;
            asm ("" : "+m"(page));
        }
    }
    else
    {
        register DmaCommand *old_end asm("r8")=end;
        asm ("" : "+r"(old_end));
        register u32 one asm("r0")=1;
        asm ("" : "+l"(one));
        insert_count=one;
        asm ("" : "+m"(insert_count));
        register DmaTransferQueue *size_queue asm("r5")=queue_storage;
        asm ("" : "+l"(size_queue));
        register DmaCommand *begin asm("r0")=size_queue->begin;
        asm ("" : "+l"(begin));
        register i32 difference asm("r0")=(u8 *)end-(u8 *)begin;
        asm ("" : "+l"(difference));
        register u32 cached_size asm("r4")=difference>>4;
        asm ("" : "+l"(cached_size));
        queue_size=cached_size;
        register u32 const *count_address asm("r1")=&insert_count;
        asm ("" : "+l"(count_address));
        register u32 const *growth_address asm("r0")=&queue_size;
        asm ("" : "+l"(growth_address));
        growth_address=Growth(cached_size,1,growth_address,count_address);
        register u32 growth asm("r0")=*growth_address;
        asm ("" : "+l"(growth));
        register u32 total asm("r0")=cached_size+growth;
        asm ("" : "+l"(total));
        register u32 bytes asm("r10");
        DmaCommand *allocation;
        if(total!=0)
        {
            register u32 allocation_bytes asm("r4")=total*sizeof(DmaCommand);
            asm ("" : "+l"(allocation_bytes));
            allocation=(DmaCommand *)malloc(allocation_bytes);
            asm ("" : "+l"(allocation));
            bytes=allocation_bytes;
            asm ("" : "+r"(bytes));
            if(!allocation)allocation=(DmaCommand *)func_080D3BC0(bytes);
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
        DmaTransferQueue *copy_queue=queue_storage;
        asm ("" : "+&l"(copy_queue) : "l"(panel),"l"(output) : "r0","r1","r2","r3","r4");
        DmaCommand *input=(
        {
            register DmaCommand *pinned asm("r2")=copy_queue->begin;
            asm ("" : "+l"(pinned));
            pinned;
        });
        DmaCommand *copy_output=(
        {
            register DmaCommand *pinned asm("r3")=output;
            asm ("" : "+l"(pinned));
            pinned;
        });
        {
            register u16 *x1 asm("r0")=(u16 *)(panel+0x4c);
            asm ("" : "+l"(x1));
            first_x=x1;
            asm ("" : "+m"(first_x));
            register u16 *y1 asm("r1")=(u16 *)(panel+0x4e);
            asm ("" : "+l"(y1));
            first_y=y1;
            asm ("" : "+m"(first_y));
            register u16 *x2 asm("r4")=(u16 *)(panel+0x84);
            asm ("" : "+l"(x2));
            second_x=x2;
            asm ("" : "+m"(second_x));
            register u16 *y2 asm("r5")=(u16 *)(panel+0x86);
            asm ("" : "+l"(y2));
            second_y=y2;
            asm ("" : "+m"(second_y));
            register u32 *p asm("r7")=(u32 *)(panel+0xbc);
            asm ("" : "+l"(p));
            page=p;
            asm ("" : "+m"(page));
        }
        if(input!=old_end)do
        {
            if(copy_output)*copy_output=*input;
            ++input;
            ++copy_output;
        }
        while(input!=old_end);
        output=copy_output;
        asm ("" : "+l"(output));
        register u32 count asm("r0")=insert_count;
        asm ("" : "+l"(count));
        if(count==1)
        {
            if(output)
            {
                register DmaCommand *destination asm("r0")=output;
                asm ("" : "+l"(destination));
                register DmaCommand const *source asm("r1")=value;
                asm ("" : "+l"(source));
                register u32 reserve7 asm("r7");
                asm ("" : "=l"(reserve7));
                *destination=*source;
                asm ("" : : "l"(reserve7));
            }
            ++output;
        }
        else
        {
            register u32 remaining asm("r3")=count;
            asm ("" : "+l"(remaining));
            register DmaCommand *tail asm("r2")=output;
            asm ("" : "+l"(tail));
            while(remaining!=0)
            {
                if(tail)*tail=*value;
                --remaining;
                asm ("" : "+l"(remaining));
                ++tail;
            }
            output=tail;
            asm ("" : "+l"(output));
        }
        DmaTransferQueue *destroy_queue=queue_storage;
        asm ("" : "+&l"(destroy_queue) : "l"(panel),"l"(output) : "r0","r1","r2","r3","r4");
        DmaCommand *destroy_end=(
        {
            register DmaCommand *pinned asm("r2")=destroy_queue->end;
            asm ("" : "+l"(pinned));
            pinned;
        });
        DmaCommand *destroy_begin=(
        {
            register DmaCommand *pinned asm("r0")=destroy_queue->begin;
            asm ("" : "+l"(pinned));
            pinned;
        });
        register DmaCommand *cursor asm("r1")=destroy_begin;
        asm ("" : "+l"(cursor));
        if(destroy_begin!=destroy_end)do
        {
            ++cursor;
        }
        while(cursor!=destroy_end);
        if(destroy_begin)free(destroy_begin);
        register u8 *new_end asm("r0")=(u8 *)saved_allocation;
        asm ("" : "+l"(new_end));
        new_end+=bytes;
        asm ("" : "+l"(new_end));
        register DmaCommand *new_begin asm("r1")=saved_allocation;
        asm ("" : "+l"(new_begin));
        register DmaTransferQueue *final_queue asm("r2")=queue_storage;
        asm ("" : "+l"(final_queue));
        final_queue->begin=new_begin;
        final_queue->end=output;
        final_queue->capacity_end=(DmaCommand *)new_end;
    }
    register u32 zero asm("r5")=0;
    asm ("" : "+l"(zero));
    register u32 x asm("r1")=232;
    asm ("" : "+l"(x));
    register u16 *x1 asm("r3")=first_x;
    asm ("" : "+l"(x1));
    *x1=x;
    register u32 y1 asm("r0")=40;
    asm ("" : "+l"(y1));
    register u16 *first_y_pointer asm("r4")=first_y;
    asm ("" : "+l"(first_y_pointer));
    *first_y_pointer=y1;
    u16 *x2=second_x;
    asm ("" : "+&l"(x2) : "l"(zero),"l"(panel),"l"(x) : "r0","r2","r3","r4");
    *x2=x;
    register u32 y2 asm("r0")=80;
    asm ("" : "+l"(y2));
    register u16 *second_y_pointer asm("r1")=second_y;
    asm ("" : "+l"(second_y_pointer));
    *second_y_pointer=y2;
    register u32 *page_pointer asm("r2")=page;
    asm ("" : "+l"(page_pointer));
    register u32 page_number asm("r1")=*page_pointer;
    asm ("" : "+l"(page_number));
    ++page_number;
    asm ("" : "+l"(page_number));
    QueuePagedPanelNumberDrawWordPalette(panel,page_number,(void *)0x0600f0f6,0x20,zero,0x20);
    QueuePagedPanelTileDrawWordPalette(panel,(void *)0x0600f0f8,0x2d,1,1,zero,0x20);
    QueuePagedPanelNumberDrawWordPalette(panel,8,(void *)0x0600f0fa,0x20,zero,0x20);
}
