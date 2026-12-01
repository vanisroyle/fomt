#include "g5_graphics.hh"
#include "sprite_animation.hh"
#include "sprite_rendering.hh"
#include "dma_queue.hh"
#include <stdlib.h>
EC u32 TileHandle_GetTileIndex(void *,u32);
EC u32 ResourceHandle_GetIndex(void *,u32);
EC void func_0805E8F0(void *);
EC void func_0805E99C(void *,void const *,u32,SpriteFrameDrawOptions const *);
EC void *HardwareContext_GetOamBuffer(void *);
EC DmaTransferQueue *HardwareContext_GetDmaQueue(void *);
EC void *func_080D3BC0(u32);
struct DrawPrefix
{
    u32 words[3];
};
struct DrawTail
{
    u32 words[4];
};
struct PanelFrame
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
struct PanelDrawWork
{
    SpriteFrameDrawOptions options;
    PanelFrame frame;
    DmaCommand command;
};
struct PanelSource
{
    struct Table
    {
        u32 prefix[4];
        void (*read)(PanelFrame *,PanelSource const *,u32);
    } const *table;
};
static inline u32 const *SelectPanelDmaGrowth(u32 size,u32 count,u32 const *size_address,u32 const *count_address)
{
    return size<count?count_address:size_address;
}
typedef char PagedPanelDrawLayoutCheck[
    sizeof(DrawPrefix) == 12 && sizeof(DrawTail) == 16 &&
    sizeof(PanelFrame) == sizeof(SpriteFrameView) &&
    sizeof(PanelDrawWork) == 76 &&
    offsetof(PanelDrawWork, frame) == 28 &&
    offsetof(PanelDrawWork, command) == 60 &&
    offsetof(PanelFrame, tiles) == 8 ? 1 : -1];
EC SECTION(".text.g5_080CE790") void InventoryMenu_DrawPagedPanelSprites(u8 * input) // 0x080CE790
{
    SpriteFrameDrawOptions options;
    PanelFrame frame;
    DmaCommand command;
    u32 size_one,count_one,size_two,count_two;
    DmaTransferQueue *queue_storage;
    union
    {
        DmaCommand *old_end;
        DmaCommand *saved_allocation;
    };
    asm ("" : "=m"(command.is_fill),"=m"(size_one),"=m"(count_one),"=m"(size_two),"=m"(count_two),"=m"(queue_storage),"=m"(old_end));
    register u8 *panel asm("r6")=input;
    asm ("" : "+l"(panel));
    register u8 * first_flag asm("r3")=panel+0x80;
    asm ("" : "+l"(first_flag));
    register u32 word_zero asm("r1")=0;
    asm ("" : "+l"(word_zero));
    register u32 one_low asm("r0")=1;
    asm ("" : "+l"(one_low));
    u32 first_one=(
    {
        register u32 pinned asm("r8")=one_low;
        asm ("" : "+r"(pinned));
        pinned;
    });
    register u32 one_byte asm("r2")=first_one;
    asm ("" : "+l"(one_byte));
    *first_flag=one_byte;
    *(panel+0xb8)=one_byte;
    register SpriteFrameDrawOptions * initial_options asm("r0")=&options;
    asm ("" : "+l"(initial_options));
    register u32 byte_zero asm("r2")=0;
    asm ("" : "+l"(byte_zero));
    initial_options->offset_x=(u16)word_zero;
    asm ("" : "+l"(word_zero));
    initial_options->offset_y=(u16)word_zero;
    asm ("" : "+l"(word_zero));
    initial_options->palette_base=(u16)word_zero;
    asm ("" : "+l"(word_zero));
    initial_options->tile_base=(u16)word_zero;
    asm ("" : "+l"(word_zero));
    initial_options->priority=(u16)word_zero;
    asm ("" : "+l"(word_zero));
    options.object_mode=word_zero;
    initial_options->flip=byte_zero;
    initial_options->affine_index=byte_zero;
    options.affine_mode=word_zero;
    initial_options->mosaic=byte_zero;
    if(*first_flag)
    {
        register u32 mode asm("r0")=*(u32 *)(*(u8 **)panel+0x88);
        asm ("" : "+l"(mode));
        register SpriteAnimator * animator asm("r4")=(SpriteAnimator *)(panel+0x50);
        asm ("" : "+l"(animator));
        if(mode==3)func_0805E8F0(animator);
        PanelFrame *frame_pointer=&frame;
        asm ("" : : "l"(frame_pointer));
        register PanelSource * source asm("r1")=*(PanelSource **)(panel+0x50);
        asm ("" : "+l"(source));
        register PanelSource::Table const * vtable asm("r3")=source->table;
        asm ("" : "+l"(vtable));
        register u32 frame_offset asm("r2")=animator->keyframe;
        asm ("" : "+l"(frame_offset));
        frame_offset*=4;
        asm ("" : "+l"(frame_offset));
        register u8 * keys asm("r0")=*(u8 **)(panel+0x54);
        asm ("" : "+l"(keys));
        keys+=frame_offset;
        asm ("" : "+l"(keys));
        register u32 frame_id asm("r2")=*(u16 *)keys;
        asm ("" : "+l"(frame_id));
        register PanelFrame * frame_destination asm("r0")=frame_pointer;
        asm ("" : "+l"(frame_destination));
        typedef void (*ReadFrame)(PanelFrame *,PanelSource const *,u32);
        register ReadFrame reader asm("r3")=vtable->read;
        asm ("" : "+l"(reader));
        reader(frame_destination,source,frame_id);
        {
            register DrawPrefix *out asm("r1")=(DrawPrefix *)&options;
            asm ("" : "+l"(out));
            register DrawPrefix const *in asm("r0")=(DrawPrefix const *)(panel+0x64);
            asm ("" : "+l"(in));
            {
                register u32 reserve asm("r2");
                asm ("" : "=l"(reserve));
                *out=*in;
                asm ("" : : "l"(reserve));
            }
            // Read back the block copy's post-incremented register cursors.
            ++out;
            ++in;
            asm ("" : "=l"(out),"=l"(in));
            *(DrawTail *)out=*(DrawTail const *)in;
        }
        options.offset_x=*(u16 *)(panel+0x4c);
        options.offset_y=*(u16 *)(panel+0x4c+2);
        register SpriteFrameDrawOptions *draw_options asm("r0")=&options;
        asm ("" : "+l"(draw_options));
        register u32 mosaic asm("r4")=1;
        asm ("" : "+l"(mosaic));
        draw_options->priority=first_one;
        register u8 * palette_handle asm("r0")=panel+0x14;
        asm ("" : "+l"(palette_handle));
        options.palette_base=ResourceHandle_GetIndex(palette_handle,*(u32 *)(palette_handle+4));
        register u8 * tile_handle asm("r5")=panel+4;
        asm ("" : "+l"(tile_handle));
        options.tile_base=TileHandle_GetTileIndex(tile_handle,*(u32 *)(tile_handle+4));
        options.mosaic=mosaic;
        func_0805E99C(HardwareContext_GetOamBuffer(*(void **)panel),frame.objects,frame.objects?frame_pointer->count:0,&options);
        register DmaTransferQueue * queue asm("r4")=HardwareContext_GetDmaQueue(*(void **)panel);
        asm ("" : "+l"(queue));
        register u8 *tile_stack asm("sp");
        asm ("" : "=r"(tile_stack));
        register void const * tile_source asm("r7")=*(void const *const *)(tile_stack+offsetof(PanelDrawWork,frame)+offsetof(PanelFrame,tiles));
        asm ("" : "+l"(tile_source));
        register u32 tile_index asm("r2")=TileHandle_GetTileIndex(tile_handle,*(u32 *)(tile_handle+4));
        asm ("" : "+l"(tile_index));
        register u8 const * tile_slice asm("r1")=(u8 const *)&frame.tiles;
        asm ("" : "+l"(tile_slice));
        void const *tile_data=*(void const *const *)(tile_stack+offsetof(PanelDrawWork,frame)+offsetof(PanelFrame,tiles));
        asm ("" : "+l"(tile_data));
        register u32 tile_bytes asm("r3")=0;
        asm ("" : "+l"(tile_bytes));
        if(tile_data)tile_bytes=*(u16 const *)(tile_slice+4);
        queue_storage=queue;
        asm ("" : "+m"(queue_storage));
        tile_index<<=5;
        asm ("" : "+l"(tile_index));
        register u32 vram asm("r0")=0x06010000;
        asm ("" : "+l"(vram));
        tile_index+=vram;
        asm ("" : "+l"(tile_index));
        register DmaCommand *command_destination asm("r0");
        register u8 *command_stack asm("sp");
        asm ("" : "=r"(command_stack));
        command_destination=(DmaCommand *)(command_stack+offsetof(PanelDrawWork,command));
        asm ("" : "+l"(command_destination));
        register void const * source_argument asm("r1")=tile_source;
        asm ("" : "+l"(source_argument));
        DmaCommand_InitializeCopy(command_destination,source_argument,(void *)tile_index,tile_bytes);
        {
            register DmaCommand *command_pointer asm("r1");
            register u8 *command_stack asm("sp");
            asm ("" : "=r"(command_stack));
            command_pointer=(DmaCommand *)(command_stack+offsetof(PanelDrawWork,command));
            asm ("" : "+l"(command_pointer));
            register DmaCommand const * value asm("r9")=command_pointer;
            asm ("" : "+r"(value));
            register DmaCommand * end asm("r1")=queue->end;
            asm ("" : "+l"(end));
            register DmaCommand * capacity asm("r0")=queue->capacity_end;
            asm ("" : "+l"(capacity));
            if(end!=capacity)
            {
                if(end)
                {
                    register DmaCommand * destination asm("r0")=end;
                    asm ("" : "+l"(destination));
                    register DmaCommand const * source asm("r1")=value;
                    asm ("" : "+l"(source));
                    {
                        register u32 copy_reserve_7 asm("r7");
                        asm ("" : "=l"(copy_reserve_7));
                        *destination=*source;
                        asm ("" : : "l"(copy_reserve_7));
                    }
                }
                register DmaTransferQueue * stored_queue asm("r5")=queue_storage;
                asm ("" : "+l"(stored_queue));
                ++stored_queue->end;
            }
            else
            {
                old_end=end;
                asm ("" : "+m"(old_end));
                register u32 one_for_insert asm("r7")=first_one;
                asm ("" : "+l"(one_for_insert));
                count_one=one_for_insert;
                register DmaTransferQueue * queue_for_size asm("r1")=queue_storage;
                asm ("" : "+l"(queue_for_size));
                register DmaCommand * begin asm("r0")=queue_for_size->begin;
                asm ("" : "+l"(begin));
                register DmaCommand * previous_end asm("r2")=old_end;
                asm ("" : "+l"(previous_end));
                register i32 difference asm("r0")=(u8 *)previous_end-(u8 *)begin;
                asm ("" : "+l"(difference));
                register u32 cached_size asm("r4")=difference>>4;
                asm ("" : "+l"(cached_size));
                size_one=cached_size;
                register u32 const * count_address asm("r1")=&count_one;
                asm ("" : "+l"(count_address));
                register u32 const * growth_address asm("r0")=&size_one;
                asm ("" : "+l"(growth_address));
                growth_address=SelectPanelDmaGrowth(cached_size,1,growth_address,count_address);
                u32 growth=(
                {
                    register u32 pinned asm("r0")=*growth_address;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                u32 total=(
                {
                    register u32 pinned asm("r0")=cached_size+growth;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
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
                    if(allocation==0)allocation=(DmaCommand *)func_080D3BC0(bytes);
                }
                else
                {
                    allocation=0;
                    bytes=0;
                    asm ("" : "+r"(bytes));
                }
                register DmaCommand * output asm("r4")=allocation;
                asm ("" : "+l"(output));
                DmaCommand * buffer=(
                {
                    register DmaCommand * pinned asm("r8")=output;
                    asm ("" : "+r"(pinned));
                    pinned;
                });
                register DmaTransferQueue * queue_for_copy asm("r3")=queue_storage;
                asm ("" : "+l"(queue_for_copy));
                DmaCommand * input=(
                {
                    register DmaCommand * pinned asm("r2")=queue_for_copy->begin;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand * copy_output=(
                {
                    register DmaCommand * pinned asm("r3")=buffer;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand * limit=(
                {
                    register DmaCommand * pinned asm("r4")=old_end;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                if(input!=limit) do
                {
                    if(copy_output)*copy_output=*input;
                    ++input;
                    ++copy_output;
                    register DmaCommand * again asm("r5")=old_end;
                    asm ("" : "+l"(again));
                    if(input==again)break;
                }
                while(true);
                output=copy_output;
                asm ("" : "+l"(output));
                u32 insert_count=count_one;
                asm ("" : "+l"(insert_count));
                if(insert_count==1)
                {
                    if(output)
                    {
                        register DmaCommand * destination asm("r0")=output;
                        asm ("" : "+l"(destination));
                        register DmaCommand const * source asm("r1")=value;
                        asm ("" : "+l"(source));
                        {
                            register u32 copy_reserve_5 asm("r5");
                            asm ("" : "=l"(copy_reserve_5));
                            *destination=*source;
                            asm ("" : : "l"(copy_reserve_5));
                        }
                    }
                    ++output;
                }
                else
                {
                    register u32 remaining asm("r12")=insert_count;
                    asm ("" : : "r"(remaining));
                    register DmaCommand * tail asm("r2")=output;
                    asm ("" : "+l"(tail));
                    if(insert_count!=0)do
                    {
                        if(tail)
                        {
                            register u32 copy_reserve_3 asm("r3");
                            asm ("" : "=l"(copy_reserve_3));
                            *tail=*value;
                            asm ("" : : "l"(copy_reserve_3));
                        }
                        register u32 decrement asm("r0")=(u32)-1;
                        asm ("" : "+l"(decrement));
                        remaining+=decrement;
                        asm ("" : "+r"(remaining));
                        ++tail;
                        register u32 test asm("r1")=remaining;
                        asm ("" : "+l"(test));
                        if(test==0)break;
                    }
                    while(true);
                    output=tail;
                    asm ("" : "+l"(output));
                }
                register DmaTransferQueue * queue_for_destroy asm("r3")=queue_storage;
                asm ("" : "+l"(queue_for_destroy));
                DmaCommand * destroy_end=(
                {
                    register DmaCommand * pinned asm("r2")=queue_for_destroy->end;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand * destroy_begin=(
                {
                    register DmaCommand * pinned asm("r0")=queue_for_destroy->begin;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand * cursor=(
                {
                    register DmaCommand * pinned asm("r1")=destroy_begin;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                if(destroy_begin!=destroy_end)do
                {
                    ++cursor;
                }
                while(cursor!=destroy_end);
                if(destroy_begin)free(destroy_begin);
                register u8 * new_end asm("r0")=(u8 *)bytes;
                asm ("" : "+l"(new_end));
                new_end+=(u32)buffer;
                asm ("" : "+l"(new_end));
                register DmaCommand * new_begin asm("r5")=buffer;
                asm ("" : "+l"(new_begin));
                register u32 reserve_one asm("r1"),reserve_two asm("r2"),reserve_three asm("r3");
                asm ("" : "=l"(reserve_one),"=l"(reserve_two),"=l"(reserve_three));
                DmaTransferQueue *new_queue=queue_storage;
                new_queue->begin=new_begin;
                new_queue->end=output;
                new_queue->capacity_end=(DmaCommand *)new_end;
                asm ("" : : "l"(reserve_one),"l"(reserve_two),"l"(reserve_three));
            }
        }
    }
    if(panel[0xb8])
    {
        register u32 mode asm("r0")=*(u32 *)(*(u8 **)panel+0x88);
        asm ("" : "+l"(mode));
        register SpriteAnimator * animator asm("r4")=(SpriteAnimator *)(panel+0x88);
        asm ("" : "+l"(animator));
        if(mode==3)func_0805E8F0(animator);
        PanelFrame *frame_pointer=&frame;
        asm ("" : : "l"(frame_pointer));
        register PanelSource * source asm("r1")=(PanelSource *)animator->source;
        asm ("" : "+l"(source));
        register PanelSource::Table const * vtable asm("r3")=source->table;
        asm ("" : "+l"(vtable));
        register u32 frame_offset asm("r2")=animator->keyframe;
        asm ("" : "+l"(frame_offset));
        register u8 *keys_field asm("r0")=panel+0x8c;
        asm ("" : "+l"(keys_field));
        frame_offset*=4;
        asm ("" : "+l"(frame_offset));
        register u8 * keys asm("r0")=*(u8 **)keys_field;
        asm ("" : "+l"(keys));
        keys+=frame_offset;
        asm ("" : "+l"(keys));
        register u32 frame_id asm("r2")=*(u16 *)keys;
        asm ("" : "+l"(frame_id));
        register PanelFrame * frame_destination asm("r0")=frame_pointer;
        asm ("" : "+l"(frame_destination));
        typedef void (*ReadFrame)(PanelFrame *,PanelSource const *,u32);
        register ReadFrame reader asm("r3")=vtable->read;
        asm ("" : "+l"(reader));
        reader(frame_destination,source,frame_id);
        options=*(SpriteFrameDrawOptions *)(panel+0x9c);
        options.offset_x=*(u16 *)(panel+0x84);
        options.offset_y=*(u16 *)(panel+0x84+2);
        register SpriteFrameDrawOptions *draw_options asm("r0")=&options;
        asm ("" : "+l"(draw_options));
        register u32 mosaic asm("r4")=1;
        asm ("" : "+l"(mosaic));
        register u32 second_one_low asm("r5")=1;
        asm ("" : "+l"(second_one_low));
        register u32 second_one asm("r9")=second_one_low;
        asm ("" : "+r"(second_one));
        register u32 priority asm("r1")=second_one;
        asm ("" : "+l"(priority));
        draw_options->priority=priority;
        register u8 * palette_handle asm("r0")=panel+0x14;
        asm ("" : "+l"(palette_handle));
        options.palette_base=ResourceHandle_GetIndex(palette_handle,*(u32 *)(palette_handle+4));
        register u8 * tile_handle asm("r5")=panel+0xc;
        asm ("" : "+l"(tile_handle));
        options.tile_base=TileHandle_GetTileIndex(tile_handle,*(u32 *)(tile_handle+4));
        options.mosaic=mosaic;
        func_0805E99C(HardwareContext_GetOamBuffer(*(void **)panel),frame.objects,frame.objects?frame_pointer->count:0,&options);
        register DmaTransferQueue * queue asm("r4")=HardwareContext_GetDmaQueue(*(void **)panel);
        asm ("" : "+l"(queue));
        register u8 *tile_stack asm("sp");
        asm ("" : "=r"(tile_stack));
        register void const * tile_source asm("r6")=*(void const *const *)(tile_stack+offsetof(PanelDrawWork,frame)+offsetof(PanelFrame,tiles));
        asm ("" : "+l"(tile_source));
        register u32 tile_index asm("r2")=TileHandle_GetTileIndex(tile_handle,*(u32 *)(tile_handle+4));
        asm ("" : "+l"(tile_index));
        register u8 const * tile_slice asm("r1")=(u8 const *)&frame.tiles;
        asm ("" : "+l"(tile_slice));
        void const *tile_data=*(void const *const *)(tile_stack+offsetof(PanelDrawWork,frame)+offsetof(PanelFrame,tiles));
        asm ("" : "+l"(tile_data));
        register u32 tile_bytes asm("r3")=0;
        asm ("" : "+l"(tile_bytes));
        if(tile_data)tile_bytes=*(u16 const *)(tile_slice+4);
        register DmaTransferQueue * queue_second asm("r5")=queue;
        asm ("" : "+l"(queue_second));
        tile_index<<=5;
        asm ("" : "+l"(tile_index));
        register u32 vram asm("r4")=0x06010000;
        asm ("" : "+l"(vram));
        tile_index+=vram;
        asm ("" : "+l"(tile_index));
        register DmaCommand *command_destination asm("r0");
        register u8 *command_stack asm("sp");
        asm ("" : "=r"(command_stack));
        command_destination=(DmaCommand *)(command_stack+offsetof(PanelDrawWork,command));
        asm ("" : "+l"(command_destination));
        register void const * source_argument asm("r1")=tile_source;
        asm ("" : "+l"(source_argument));
        DmaCommand_InitializeCopy(command_destination,source_argument,(void *)tile_index,tile_bytes);
        {
            register DmaCommand *command_pointer asm("r6");
            register u8 *command_stack asm("sp");
            asm ("" : "=r"(command_stack));
            command_pointer=(DmaCommand *)(command_stack+offsetof(PanelDrawWork,command));
            asm ("" : "+l"(command_pointer));
            register DmaCommand const * value asm("r8")=command_pointer;
            asm ("" : "+r"(value));
            register DmaCommand * end asm("r1")=queue_second->end;
            asm ("" : "+l"(end));
            register DmaCommand * capacity asm("r0")=queue_second->capacity_end;
            asm ("" : "+l"(capacity));
            if(end!=capacity)
            {
                if(end)
                {
                    register DmaCommand * destination asm("r0")=end;
                    asm ("" : "+l"(destination));
                    register DmaCommand const * source asm("r1")=value;
                    asm ("" : "+l"(source));
                    {
                        register u32 copy_reserve_4 asm("r4");
                        register u32 copy_reserve_6 asm("r6");
                        asm ("" : "=l"(copy_reserve_4),"=l"(copy_reserve_6));
                        *destination=*source;
                        asm ("" : : "l"(copy_reserve_4),"l"(copy_reserve_6));
                    }
                }
                ++queue_second->end;
            }
            else
            {
                register DmaCommand * previous_end asm("r10")=end;
                asm ("" : "+r"(previous_end));
                count_two=(
                {
                    register u32 insert_one asm("r4")=second_one;
                    asm ("" : "+l"(insert_one));
                    insert_one;
                });
                register DmaCommand * begin asm("r0")=queue_second->begin;
                asm ("" : "+l"(begin));
                register i32 difference asm("r0")=(u8 *)end-(u8 *)begin;
                asm ("" : "+l"(difference));
                register u32 cached_size asm("r4")=difference>>4;
                asm ("" : "+l"(cached_size));
                size_two=cached_size;
                register u32 const * count_address asm("r1")=&count_two;
                asm ("" : "+l"(count_address));
                register u32 const * growth_address asm("r0")=&size_two;
                asm ("" : "+l"(growth_address));
                growth_address=SelectPanelDmaGrowth(cached_size,1,growth_address,count_address);
                u32 growth=(
                {
                    register u32 pinned asm("r0")=*growth_address;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                u32 total=(
                {
                    register u32 pinned asm("r0")=cached_size+growth;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                register u32 bytes asm("r9");
                DmaCommand *allocation;
                if(total!=0)
                {
                    register u32 allocation_bytes asm("r4")=total*sizeof(DmaCommand);
                    asm ("" : "+l"(allocation_bytes));
                    allocation=(DmaCommand *)malloc(allocation_bytes);
                    asm ("" : "+l"(allocation));
                    bytes=allocation_bytes;
                    asm ("" : "+r"(bytes));
                    if(allocation==0)allocation=(DmaCommand *)func_080D3BC0(bytes);
                }
                else
                {
                    allocation=0;
                    bytes=0;
                    asm ("" : "+r"(bytes));
                }
                register DmaCommand * output asm("r4")=allocation;
                asm ("" : "+l"(output));
                saved_allocation=output;
                asm ("" : "+m"(saved_allocation));
                DmaCommand * input=(
                {
                    register DmaCommand * pinned asm("r2")=queue_second->begin;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand * copy_output=(
                {
                    register DmaCommand * pinned asm("r3")=output;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand *limit=previous_end;
                if(input!=limit) do
                {
                    if(copy_output)*copy_output=*input;
                    ++input;
                    ++copy_output;
                }
                while(input!=previous_end);
                output=copy_output;
                asm ("" : "+l"(output));
                register u32 insert_count asm("r0")=count_two;
                asm ("" : "+l"(insert_count));
                if(insert_count==1)
                {
                    if(output)
                    {
                        register DmaCommand * destination asm("r0")=output;
                        asm ("" : "+l"(destination));
                        register DmaCommand const * source asm("r1")=value;
                        asm ("" : "+l"(source));
                        {
                            register u32 copy_reserve_3 asm("r3");
                            asm ("" : "=l"(copy_reserve_3));
                            *destination=*source;
                            asm ("" : : "l"(copy_reserve_3));
                        }
                    }
                    ++output;
                }
                else
                {
                    u32 remaining=(
                    {
                        register u32 pinned asm("r3")=insert_count;
                        asm ("" : "+l"(pinned));
                        pinned;
                    });
                    register DmaCommand * tail asm("r2")=output;
                    asm ("" : "+l"(tail));
                    while(remaining!=0)
                    {
                        if(tail)*tail=*value;
                        --remaining;
                        ++tail;
                    }
                    output=tail;
                    asm ("" : "+l"(output));
                }
                DmaCommand * destroy_end=(
                {
                    register DmaCommand * pinned asm("r2")=queue_second->end;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand * destroy_begin=(
                {
                    register DmaCommand * pinned asm("r0")=queue_second->begin;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand * cursor=(
                {
                    register DmaCommand * pinned asm("r1")=destroy_begin;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                if(destroy_begin!=destroy_end)do
                {
                    ++cursor;
                }
                while(cursor!=destroy_end);
                if(destroy_begin)free(destroy_begin);
                register u8 * new_end asm("r0")=(u8 *)saved_allocation;
                asm ("" : "+l"(new_end));
                new_end+=bytes;
                asm ("" : "+l"(new_end));
                register DmaCommand * new_begin asm("r1")=saved_allocation;
                asm ("" : "+l"(new_begin));
                queue_second->begin=new_begin;
                queue_second->end=output;
                queue_second->capacity_end=(DmaCommand *)new_end;
            }
        }
    }
}
