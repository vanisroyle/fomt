#include "g5_graphics.hh"
#include "dma_queue.hh"
#include <stdlib.h>
EC void *func_080D3BC0(u32);
EC void LoadMapBackgroundTiles(u8 *,DmaTransferQueue *);
EC u8 const gUnk_086D5508[],gUnk_08698E14[];
struct BackgroundUploadWork
{
    DmaCommand command;
    u32 first_size,first_count,second_size,second_count;
    DmaCommand *allocation;
};
typedef char BackgroundUploadLayoutCheck[sizeof(BackgroundUploadWork)==36 && offsetof(BackgroundUploadWork,first_size)==16 && offsetof(BackgroundUploadWork,second_size)==24 && offsetof(BackgroundUploadWork,allocation)==32 ? 1 : -1];
static inline u32 const *Growth(u32 size,u32 count,u32 const *a,u32 const *b)
{
    return size<count?b:a;
}
EC SECTION(".text.g5_080CFC7C") void MapGraphics_LoadBackgroundWithFarmOverlays(u8 *input,DmaTransferQueue *input_queue) // 0x080CFC7C
{
    register u8 *renderer asm("r4")=input;
    register DmaTransferQueue *queue asm("r5")=input_queue;
    asm("" : "+l"(renderer),"+l"(queue));
    LoadMapBackgroundTiles(input,input_queue);
    if(*(u32 *)(renderer+4)==0x3e)
    {
        DmaCommand command;
        u32 first_size,first_count,second_size,second_count;
        DmaCommand *saved_allocation;
        asm("" : "=m"(command.is_fill),"=m"(first_size),"=m"(first_count),"=m"(second_size),"=m"(second_count),"=m"(saved_allocation));
        register void const *first_source asm("r1")=gUnk_086D5508;
        asm("" : "+l"(first_source));
        register u8 *first_stack asm("sp");
        asm("" : "=r"(first_stack));
        register DmaCommand *first_command asm("r0")=(DmaCommand *)first_stack;
        asm("" : "+l"(first_command));
        register void *first_vram asm("r2")=(void *)0x06005fc0;
        asm("" : "+l"(first_vram));
        DmaCommand_InitializeCopy(first_command,first_source,first_vram,0xe60);
        {
            register u8 *stack asm("sp");
            asm("" : "=r"(stack));
            register DmaCommand const *value asm("r9")=(DmaCommand const *)stack;
            asm("" : "+r"(value));
            DmaCommand *end=queue->end;
            asm("" : "+l"(end));
            register DmaCommand *capacity asm("r0")=queue->capacity_end;
            asm("" : "+l"(capacity));
            if(end!=capacity)
            {
                if(end)
                {
                    register DmaCommand *destination asm("r0")=end;
                    asm("" : "+l"(destination));
                    register u8 *copy_stack asm("sp");
                    asm("" : "=r"(copy_stack));
                    register DmaCommand const *source asm("r1")=(DmaCommand const *)copy_stack;
                    asm("" : "+l"(source));
                    *destination=*source;
                }
                ++queue->end;
            }
            else
            {
                register DmaCommand *old_end asm("r10")=end;
                asm("" : "+r"(old_end));
                register u32 one asm("r0")=1;
                asm("" : "+l"(one));
                first_count=one;
                asm("" : "+m"(first_count));
                register DmaCommand *begin asm("r1")=queue->begin;
                asm("" : "+l"(begin));
                register DmaCommand *previous_end asm("r6")=old_end;
                asm("" : "+l"(previous_end));
                register i32 difference asm("r0")=(u8 *)previous_end-(u8 *)begin;
                asm("" : "+l"(difference));
                register u32 cached_size asm("r4")=difference>>4;
                asm("" : "+l"(cached_size));
                first_size=cached_size;
                register u32 const *count_address asm("r2")=&first_count;
                asm("" : "+l"(count_address));
                register u32 const *growth_address asm("r0")=&first_size;
                asm("" : "+l"(growth_address));
                growth_address=Growth(cached_size,1,growth_address,count_address);
                register u32 growth asm("r0")=*growth_address;
                asm("" : "+l"(growth));
                register u32 total asm("r0")=cached_size+growth;
                asm("" : "+l"(total));
                register u32 bytes asm("r8");
                DmaCommand *allocation;
                DmaCommand *copy_begin=begin;
                if(total)
                {
                    register u32 allocation_bytes asm("r4")=total*sizeof(DmaCommand);
                    asm("" : "+l"(allocation_bytes));
                    allocation=(DmaCommand *)malloc(allocation_bytes);
                    asm("" : "+l"(allocation));
                    bytes=allocation_bytes;
                    asm("" : "+r"(bytes));
                    if(!allocation)allocation=(DmaCommand *)func_080D3BC0(bytes);
                    copy_begin=queue->begin;
                    asm("" : "+l"(copy_begin));
                }
                else
                {
                    allocation=0;
                    bytes=0;
                    asm("" : "+r"(bytes));
                }
                register DmaCommand *output asm("r4")=allocation;
                asm("" : "+l"(output));
                saved_allocation=output;
                asm("" : "+m"(saved_allocation));
                register DmaCommand *input asm("r2")=copy_begin;
                asm("" : "+l"(input));
                register DmaCommand *copy_output asm("r3")=output;
                asm("" : "+l"(copy_output));
                if(input!=old_end)do
                {
                    if(copy_output)*copy_output=*input;
                    ++input;
                    ++copy_output;
                }
                while(input!=old_end);
                output=copy_output;
                asm("" : "+l"(output));
                register u32 count asm("r0")=first_count;
                asm("" : "+l"(count));
                if(count==1)
                {
                    if(output)
                    {
                        register DmaCommand *destination asm("r0")=output;
                        asm("" : "+l"(destination));
                        register DmaCommand const *source asm("r1")=value;
                        asm("" : "+l"(source));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        *destination=*source;
                        asm("" : : "l"(reserve6));
                    }
                    ++output;
                }
                else
                {
                    register u32 remaining asm("r3")=count;
                    asm("" : "+l"(remaining));
                    register DmaCommand *tail asm("r2")=output;
                    asm("" : "+l"(tail));
                    while(remaining)
                    {
                        if(tail)*tail=*value;
                        --remaining;
                        asm("" : "+l"(remaining));
                        ++tail;
                    }
                    output=tail;
                    asm("" : "+l"(output));
                }
                register DmaCommand *destroy_end asm("r2")=queue->end;
                asm("" : "+l"(destroy_end));
                register DmaCommand *destroy_begin asm("r1")=queue->begin;
                asm("" : "+l"(destroy_begin));
                register DmaCommand *cursor asm("r0")=destroy_begin;
                asm("" : "+l"(cursor));
                if(destroy_begin!=destroy_end)do
                {
                    ++cursor;
                }
                while(cursor!=destroy_end);
                if(destroy_begin)free(destroy_begin);
                register u8 *new_end asm("r0")=(u8 *)saved_allocation;
                asm("" : "+l"(new_end));
                new_end+=bytes;
                asm("" : "+l"(new_end));
                register DmaCommand *new_begin asm("r1")=saved_allocation;
                asm("" : "+l"(new_begin));
                queue->begin=new_begin;
                queue->end=output;
                queue->capacity_end=(DmaCommand *)new_end;
            }
        }
        register void const *second_source asm("r1")=gUnk_08698E14;
        asm("" : "+l"(second_source));
        register u8 *second_stack asm("sp");
        asm("" : "=r"(second_stack));
        register DmaCommand *second_command asm("r0")=(DmaCommand *)second_stack;
        asm("" : "+l"(second_command));
        register void *second_vram asm("r2")=(void *)0x06006e20;
        asm("" : "+l"(second_vram));
        DmaCommand_InitializeCopy(second_command,second_source,second_vram,0x11e0);
        {
            register u8 *stack asm("sp");
            asm("" : "=r"(stack));
            register DmaCommand const *value asm("r9")=(DmaCommand const *)stack;
            asm("" : "+r"(value));
            DmaCommand *end=queue->end;
            asm("" : "+l"(end));
            register DmaCommand *capacity asm("r0")=queue->capacity_end;
            asm("" : "+l"(capacity));
            if(end!=capacity)
            {
                if(end)
                {
                    register DmaCommand *destination asm("r0")=end;
                    asm("" : "+l"(destination));
                    register u8 *copy_stack asm("sp");
                    asm("" : "=r"(copy_stack));
                    register DmaCommand const *source asm("r1")=(DmaCommand const *)copy_stack;
                    asm("" : "+l"(source));
                    *destination=*source;
                }
                ++queue->end;
            }
            else
            {
                register DmaCommand *old_end asm("r10")=end;
                asm("" : "+r"(old_end));
                register u32 one asm("r0")=1;
                asm("" : "+l"(one));
                second_count=one;
                asm("" : "+m"(second_count));
                register DmaCommand *begin asm("r1")=queue->begin;
                asm("" : "+l"(begin));
                register DmaCommand *previous_end asm("r6")=old_end;
                asm("" : "+l"(previous_end));
                register i32 difference asm("r0")=(u8 *)previous_end-(u8 *)begin;
                asm("" : "+l"(difference));
                register u32 cached_size asm("r4")=difference>>4;
                asm("" : "+l"(cached_size));
                second_size=cached_size;
                register u32 const *count_address asm("r2")=&second_count;
                asm("" : "+l"(count_address));
                register u32 const *growth_address asm("r0")=&second_size;
                asm("" : "+l"(growth_address));
                growth_address=Growth(cached_size,1,growth_address,count_address);
                register u32 growth asm("r0")=*growth_address;
                asm("" : "+l"(growth));
                register u32 total asm("r0")=cached_size+growth;
                asm("" : "+l"(total));
                register u32 bytes asm("r8");
                DmaCommand *allocation;
                DmaCommand *copy_begin=begin;
                if(total)
                {
                    register u32 allocation_bytes asm("r4")=total*sizeof(DmaCommand);
                    asm("" : "+l"(allocation_bytes));
                    allocation=(DmaCommand *)malloc(allocation_bytes);
                    asm("" : "+l"(allocation));
                    bytes=allocation_bytes;
                    asm("" : "+r"(bytes));
                    if(!allocation)allocation=(DmaCommand *)func_080D3BC0(bytes);
                    copy_begin=queue->begin;
                    asm("" : "+l"(copy_begin));
                }
                else
                {
                    allocation=0;
                    bytes=0;
                    asm("" : "+r"(bytes));
                }
                register DmaCommand *output asm("r4")=allocation;
                asm("" : "+l"(output));
                saved_allocation=output;
                asm("" : "+m"(saved_allocation));
                register DmaCommand *input asm("r2")=copy_begin;
                asm("" : "+l"(input));
                register DmaCommand *copy_output asm("r3")=output;
                asm("" : "+l"(copy_output));
                if(input!=old_end)do
                {
                    if(copy_output)*copy_output=*input;
                    ++input;
                    ++copy_output;
                }
                while(input!=old_end);
                output=copy_output;
                asm("" : "+l"(output));
                register u32 count asm("r0")=second_count;
                asm("" : "+l"(count));
                if(count==1)
                {
                    if(output)
                    {
                        register DmaCommand *destination asm("r0")=output;
                        asm("" : "+l"(destination));
                        register DmaCommand const *source asm("r1")=value;
                        asm("" : "+l"(source));
                        register u32 reserve6 asm("r6");
                        asm("" : "=l"(reserve6));
                        *destination=*source;
                        asm("" : : "l"(reserve6));
                    }
                    ++output;
                }
                else
                {
                    register u32 remaining asm("r3")=count;
                    asm("" : "+l"(remaining));
                    register DmaCommand *tail asm("r2")=output;
                    asm("" : "+l"(tail));
                    while(remaining)
                    {
                        if(tail)*tail=*value;
                        --remaining;
                        asm("" : "+l"(remaining));
                        ++tail;
                    }
                    output=tail;
                    asm("" : "+l"(output));
                }
                register DmaCommand *destroy_end asm("r2")=queue->end;
                asm("" : "+l"(destroy_end));
                register DmaCommand *destroy_begin asm("r1")=queue->begin;
                asm("" : "+l"(destroy_begin));
                register DmaCommand *cursor asm("r0")=destroy_begin;
                asm("" : "+l"(cursor));
                if(destroy_begin!=destroy_end)do
                {
                    ++cursor;
                }
                while(cursor!=destroy_end);
                if(destroy_begin)free(destroy_begin);
                register u8 *new_end asm("r0")=(u8 *)saved_allocation;
                asm("" : "+l"(new_end));
                new_end+=bytes;
                asm("" : "+l"(new_end));
                register DmaCommand *new_begin asm("r1")=saved_allocation;
                asm("" : "+l"(new_begin));
                queue->begin=new_begin;
                queue->end=output;
                queue->capacity_end=(DmaCommand *)new_end;
            }
        }
    }
}
