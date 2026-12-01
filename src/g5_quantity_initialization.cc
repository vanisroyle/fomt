#include "g5_quantity.hh"
#include "dma_queue.hh"
#include <stdlib.h>
EC DmaTransferQueue *HardwareContext_GetDmaQueue(void *);
EC void *func_080D3BC0(u32);
EC u8 const gUnk_08750C8C[];
struct QuantityDrawWork
{
    DmaCommand command;
    u32 size,count;
    QuantitySelector *selector;
    DmaCommand *old_end;
};
typedef char QuantityDrawLayoutCheck[sizeof(QuantityDrawWork)==32 && offsetof(QuantityDrawWork,selector)==24 && offsetof(QuantityDrawWork,old_end)==28 ? 1 : -1];
static inline u32 const *SelectQuantityGrowth(u32 size,u32 count,u32 const *a,u32 const *b)
{
    return size<count?b:a;
}
EC SECTION(".text.g5_080CA770") QuantitySelector *InventoryMenu_InitializeQuantitySelector(QuantitySelector *input,QuantityContext *context) // 0x080CA770
{
    DmaCommand command;
    u32 queue_size,insert_count;
    asm ("" : "=m"(command.is_fill),"=m"(queue_size),"=m"(insert_count));
    QuantitySelector *selector=input;
    DmaCommand *old_end;
    asm ("" : "+m"(selector),"=m"(old_end));
    register QuantityContext *owner asm("r0")=context;
    asm ("" : "+l"(owner));
    register u32 zero asm("r2")=0;
    asm ("" : "+l"(zero));
    register QuantitySelector *price_selector asm("r1")=selector;
    asm ("" : "+l"(price_selector));
    price_selector->unit_price=zero;
    register u32 limit asm("r1")=99;
    asm ("" : "+l"(limit));
    register QuantitySelector *fields asm("r3")=selector;
    asm ("" : "+l"(fields));
    fields->limit=limit;
    fields->active=zero;
    fields->row=zero;
    fields->column=zero;
    register u32 one asm("r4")=1;
    asm ("" : "+l"(one));
    fields->quantity=one;
    fields->context=owner;
    register DmaTransferQueue *queue asm("r5")=HardwareContext_GetDmaQueue(owner);
    asm ("" : "+l"(queue));
    register u8 const *graphics asm("r1")=gUnk_08750C8C;
    asm ("" : "+l"(graphics));
    register DmaCommand *command_destination asm("r0")=&command;
    asm ("" : "+l"(command_destination));
    register void *vram asm("r2")=(void *)0x06000480;
    asm ("" : "+l"(vram));
    DmaCommand_InitializeCopy(command_destination,graphics,vram,448);
    register u8 *command_stack asm("sp");
    asm ("" : "=r"(command_stack));
    register DmaCommand const *value asm("r10")=(DmaCommand const *)(command_stack+offsetof(QuantityDrawWork,command));
    asm ("" : "+r"(value));
    register DmaCommand *end=queue->end;
    asm ("" : "+l"(end));
    register DmaCommand *capacity asm("r0")=queue->capacity_end;
    asm ("" : "+l"(capacity));
    if(end!=capacity)
    {
        if(end)
        {
            register DmaCommand *destination asm("r0")=end;
            asm ("" : "+l"(destination));
            register u8 *copy_stack asm("sp");
            asm ("" : "=r"(copy_stack));
            register DmaCommand const *source asm("r1")=(DmaCommand const *)(copy_stack+offsetof(QuantityDrawWork,command));
            asm ("" : "+l"(source));
            register u32 reserve2 asm("r2"),reserve3 asm("r3");
            asm ("" : "=l"(reserve2),"=l"(reserve3));
            *destination=*source;
            asm ("" : : "l"(reserve2),"l"(reserve3));
        }
        ++queue->end;
    }
    else
    {
        old_end=end;
        asm ("" : "+m"(old_end));
        insert_count=one;
        asm ("" : "+m"(insert_count));
        register DmaCommand *begin asm("r1")=queue->begin;
        asm ("" : "+l"(begin));
        register DmaCommand *previous_end asm("r2")=old_end;
        asm ("" : "+l"(previous_end));
        register i32 difference asm("r0")=(u8 *)previous_end-(u8 *)begin;
        asm ("" : "+l"(difference));
        register u32 cached_size asm("r4")=difference>>4;
        asm ("" : "+l"(cached_size));
        queue_size=cached_size;
        register u32 const *count_address asm("r2")=&insert_count;
        asm ("" : "+l"(count_address));
        register u32 const *growth_address asm("r0")=&queue_size;
        asm ("" : "+l"(growth_address));
        growth_address=SelectQuantityGrowth(cached_size,1,growth_address,count_address);
        register u32 growth asm("r0")=*growth_address;
        asm ("" : "+l"(growth));
        register u32 total asm("r0")=cached_size+growth;
        asm ("" : "+l"(total));
        register u32 bytes asm("r9");
        DmaCommand *allocation;
        DmaCommand *copy_begin=begin;
        if(total!=0)
        {
            register u32 allocation_bytes asm("r4")=total*sizeof(DmaCommand);
            asm ("" : "+l"(allocation_bytes));
            allocation=(DmaCommand *)malloc(allocation_bytes);
            asm ("" : "+l"(allocation));
            bytes=allocation_bytes;
            asm ("" : "+r"(bytes));
            if(allocation==0)allocation=(DmaCommand *)func_080D3BC0(bytes);
            copy_begin=queue->begin;
            asm ("" : "+l"(copy_begin));
        }
        else
        {
            allocation=0;
            bytes=0;
            asm ("" : "+r"(bytes));
        }
        register DmaCommand *output asm("r4")=allocation;
        asm ("" : "+l"(output));
        register DmaCommand *saved_allocation asm("r8")=output;
        asm ("" : "+r"(saved_allocation));
        register DmaCommand *input asm("r2")=copy_begin;
        asm ("" : "+l"(input));
        register DmaCommand *copy_output asm("r3")=saved_allocation;
        asm ("" : "+l"(copy_output));
        register DmaCommand *copy_limit asm("r4")=old_end;
        asm ("" : "+l"(copy_limit));
        if(input!=copy_limit)do
        {
            if(copy_output)*copy_output=*input;
            ++input;
            ++copy_output;
        }
        while(input!=(
        {
            register DmaCommand *pinned asm("r6")=old_end;
            asm ("" : "+l"(pinned));
            pinned;
        }));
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
                register u32 reserve6 asm("r6");
                asm ("" : "=l"(reserve6));
                *destination=*source;
                asm ("" : : "l"(reserve6));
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
        register DmaCommand *destroy_end asm("r2")=queue->end;
        asm ("" : "+l"(destroy_end));
        DmaCommand *destroy_begin=(
        {
            register DmaCommand *pinned asm("r1")=queue->begin;
            asm ("" : "+l"(pinned));
            pinned;
        });
        register DmaCommand *cursor asm("r0")=destroy_begin;
        asm ("" : "+l"(cursor));
        if(destroy_begin!=destroy_end)do
        {
            ++cursor;
        }
        while(cursor!=destroy_end);
        if(destroy_begin)free(destroy_begin);
        register u32 new_end asm("r0")=bytes;
        asm ("" : "+l"(new_end));
        new_end+=(u32)saved_allocation;
        asm ("" : "+l"(new_end));
        register DmaCommand *new_begin asm("r1")=saved_allocation;
        asm ("" : "+l"(new_begin));
        queue->begin=new_begin;
        queue->end=output;
        queue->capacity_end=(DmaCommand *)new_end;
    }
    return selector;
}
