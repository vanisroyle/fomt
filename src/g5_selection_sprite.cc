#include "g5_graphics.hh"
#include "g5_navigation.hh"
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
struct SelectionFrame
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
struct SelectionDrawWork
{
    SpriteFrameDrawOptions options;
    SelectionFrame frame;
    DmaCommand command;
};
struct SelectionSource
{
    struct Table
    {
        u32 prefix[4];
        void (*read)(SelectionFrame *,SelectionSource const *,u32);
    } const *table;
};
static inline u32 const *SelectSelectionDmaGrowth(u32 size,u32 count,u32 const *size_address,u32 const *count_address)
{
    return size<count?count_address:size_address;
}
typedef char SelectionDrawLayoutCheck[
    sizeof(DrawPrefix) == 12 && sizeof(DrawTail) == 16 &&
    sizeof(SelectionFrame) == sizeof(SpriteFrameView) &&
    sizeof(SelectionDrawWork) == 76 &&
    offsetof(SelectionDrawWork, frame) == 28 &&
    offsetof(SelectionDrawWork, command) == 60 &&
    offsetof(SelectionFrame, tiles) == 8 ? 1 : -1];

EC SECTION(".text.g5_080CDDD4") void InventoryMenu_DrawSelectionSprite(u8 *input) // 0x080CDDD4
{
    SpriteFrameDrawOptions options;
    SelectionFrame frame;
    DmaCommand command;
    u8 position[sizeof(G5Position)];
    u32 size_one,count_one,size_two,count_two;
    u8 *palette_storage;
    u8 const *palette_slice;
    DmaTransferQueue *queue_storage;
    DmaCommand *saved_allocation;
    asm ("" : "=m"(command.is_fill),"=m"(size_one),"=m"(count_one),"=m"(size_two),"=m"(count_two),"=m"(palette_storage),"=m"(palette_slice),"=m"(queue_storage),"=m"(saved_allocation));
    register u8 *panel asm("r7")=input;
    asm ("" : "+l"(panel));
    register u8 *flag asm("r6")=panel+0x88;
    asm ("" : "+l"(flag));
    register u32 zero asm("r4")=0;
    asm ("" : "+l"(zero));
    register u32 initial_one asm("r0")=1;
    asm ("" : "+l"(initial_one));
    register u32 one asm("r10")=initial_one;
    asm ("" : "+r"(one));
    register u32 byte_one asm("r1")=one;
    asm ("" : "+l"(byte_one));
    *flag=byte_one;
    register InventoryNavigationOwner *owner asm("r1")=*(InventoryNavigationOwner **)panel;
    asm ("" : "+l"(owner));
    register int selected asm("r2")=*(int *)(panel+4);
    asm ("" : "+l"(selected));
    register u8 *position_pointer asm("r5")=position;
    asm ("" : "+l"(position_pointer));
    InventoryMenu_GetSelectionPosition((G5Position *)position_pointer,owner,selected);
    register u32 x asm("r0")=position_pointer[0];
    asm ("" : "+l"(x));
    register u32 x_offset asm("r2")=0x54;
    asm ("" : "+l"(x_offset));
    register u16 *x_low=(u16 *)(x_offset+(u32)panel);
    asm ("" : "+l"(x_low));
    register u16 *x_field asm("r8")=x_low;
    asm ("" : "+r"(x_field));
    register u32 byte_zero asm("r1")=0;
    asm ("" : "+l"(byte_zero));
    *x_low=x;
    register u32 y asm("r0")=position_pointer[1];
    asm ("" : "+l"(y));
    register u16 *y_field=(u16 *)(panel+0x56);
    asm ("" : "+l"(y_field));
    *y_field=y;
    register SpriteFrameDrawOptions *initial_options=&options;
    asm ("" : "+l"(initial_options));
    initial_options->offset_x=zero;
    asm ("" : "+l"(zero));
    initial_options->offset_y=zero;
    asm ("" : "+l"(zero));
    initial_options->palette_base=zero;
    asm ("" : "+l"(zero));
    initial_options->tile_base=zero;
    asm ("" : "+l"(zero));
    initial_options->priority=zero;
    asm ("" : "+l"(zero));
    options.object_mode=zero;
    initial_options->flip=byte_zero;
    initial_options->affine_index=byte_zero;
    options.affine_mode=zero;
    initial_options->mosaic=byte_zero;
    if(*flag)
    {
        register u32 mode asm("r0")=*(u32 *)(*(u8 **)panel+0x88);
        asm ("" : "+l"(mode));
        register SpriteAnimator *animator asm("r4")=(SpriteAnimator *)(panel+0x58);
        asm ("" : "+l"(animator));
        if(mode==3)func_0805E8F0(animator);
        register SelectionFrame *frame_low asm("r3")=&frame;
        asm ("" : "+l"(frame_low));
        register SelectionFrame *frame_pointer asm("r9")=frame_low;
        asm ("" : "+r"(frame_pointer));
        register SelectionSource *source asm("r1")=*(SelectionSource **)(panel+0x58);
        asm ("" : "+l"(source));
        register SelectionSource::Table const *vtable asm("r3")=source->table;
        asm ("" : "+l"(vtable));
        register u32 frame_offset asm("r2")=animator->keyframe;
        asm ("" : "+l"(frame_offset));
        frame_offset*=4;
        asm ("" : "+l"(frame_offset));
        register u8 *keys asm("r0")=*(u8 **)(panel+0x5c);
        asm ("" : "+l"(keys));
        keys+=frame_offset;
        asm ("" : "+l"(keys));
        register u32 frame_id asm("r2")=*(u16 *)keys;
        asm ("" : "+l"(frame_id));
        register SelectionFrame *destination asm("r0")=frame_pointer;
        asm ("" : "+l"(destination));
        typedef void (*ReadFrame)(SelectionFrame *,SelectionSource const *,u32);
        register ReadFrame reader asm("r3")=vtable->read;
        asm ("" : "+l"(reader));
        reader(destination,source,frame_id);
        asm ("" : "+l"(panel));
        {
            register DrawPrefix *out asm("r1")=(DrawPrefix *)&options;
            asm ("" : "+l"(out));
            register DrawPrefix const *in asm("r0")=(DrawPrefix const *)(panel+0x6c);
            asm ("" : "+l"(in));
            {
                register u32 reserve asm("r3");
                asm ("" : "=l"(reserve));
                *out=*in;
                asm ("" : : "l"(reserve));
            }
            ++out;
            ++in;
            asm ("" : "=l"(out),"=l"(in));
            {
                register u32 reserve_tail asm("r2");
                asm ("" : "=l"(reserve_tail));
                *(DrawTail *)out=*(DrawTail const *)in;
                asm ("" : : "l"(reserve_tail));
            }
            asm ("" : "+l"(panel));
        }
        register SpriteFrameDrawOptions *x_options asm("r1")=&options;
        asm ("" : "+l"(x_options));
        register u16 *x_read asm("r2")=x_field;
        asm ("" : "+l"(x_read));
        x_options->offset_x=*x_read;
        x_options->offset_y=*y_field;
        register SpriteFrameDrawOptions *draw_options asm("r0")=&options;
        asm ("" : "+l"(draw_options));
        register u32 mosaic asm("r5")=1;
        asm ("" : "+l"(mosaic));
        register u32 priority asm("r3")=one;
        asm ("" : "+l"(priority));
        draw_options->priority=priority;
        register u8 *palette_handle asm("r4")=panel+0x1c;
        asm ("" : "+l"(palette_handle));
        options.palette_base=ResourceHandle_GetIndex(palette_handle,*(u32 *)(palette_handle+4));
        register u8 *tile_handle asm("r6")=panel+0x14;
        asm ("" : "+l"(tile_handle));
        options.tile_base=TileHandle_GetTileIndex(tile_handle,*(u32 *)(tile_handle+4));
        options.mosaic=mosaic;
        register void *oam asm("r0")=HardwareContext_GetOamBuffer(*(void **)panel);
        asm ("" : "+l"(oam));
        register void const *objects=*(void const *const *)(
        {
            register u8 *stack asm("sp");
            asm ("" : "=r"(stack));
            stack+offsetof(SelectionDrawWork,frame);
        });
        asm ("" : "+l"(objects));
        register u32 object_count asm("r2")=0;
        asm ("" : "+l"(object_count));
        palette_storage=palette_handle;
        asm ("" : "+m"(palette_storage));
        if(objects)
        {
            register SelectionFrame *count_frame asm("r4")=frame_pointer;
            asm ("" : "+l"(count_frame));
            object_count=count_frame->count;
        }
        func_0805E99C(oam,objects,object_count,&options);
        register DmaTransferQueue *queue asm("r4")=HardwareContext_GetDmaQueue(*(void **)panel);
        asm ("" : "+l"(queue));
        register u8 *tile_stack asm("sp");
        asm ("" : "=r"(tile_stack));
        register void const *tile_source asm("r5")=*(void const *const *)(tile_stack+offsetof(SelectionDrawWork,frame)+offsetof(SelectionFrame,tiles));
        asm ("" : "+l"(tile_source));
        register u32 tile_index asm("r2")=TileHandle_GetTileIndex(tile_handle,*(u32 *)(tile_handle+4));
        asm ("" : "+l"(tile_index));
        register u8 *slice_stack asm("sp");
        asm ("" : "=r"(slice_stack));
        register u8 const *tile_slice asm("r1")=slice_stack+offsetof(SelectionDrawWork,frame)+offsetof(SelectionFrame,tiles);
        asm ("" : "+l"(tile_slice));
        void const *tile_data=*(void const *const *)(tile_stack+offsetof(SelectionDrawWork,frame)+offsetof(SelectionFrame,tiles));
        asm ("" : "+l"(tile_data));
        register u32 tile_bytes asm("r3")=0;
        asm ("" : "+l"(tile_bytes));
        if(tile_data)tile_bytes=*(u16 const *)(tile_slice+4);
        queue_storage=queue;
        asm ("" : "+m"(queue_storage));
        tile_index<<=5;
        asm ("" : "+l"(tile_index));
        register u32 vram asm("r6")=0x06010000;
        asm ("" : "+l"(vram));
        tile_index+=vram;
        asm ("" : "+l"(tile_index));
        register DmaCommand *command_destination asm("r0");
        register u8 *command_stack asm("sp");
        asm ("" : "=r"(command_stack));
        command_destination=(DmaCommand *)(command_stack+offsetof(SelectionDrawWork,command));
        asm ("" : "+l"(command_destination));
        register void const *source_argument asm("r1")=tile_source;
        asm ("" : "+l"(source_argument));
        DmaCommand_InitializeCopy(command_destination,source_argument,(void *)tile_index,tile_bytes);
        {
            register DmaCommand *command_pointer asm("r0");
            register u8 *command_stack asm("sp");
            asm ("" : "=r"(command_stack));
            command_pointer=(DmaCommand *)(command_stack+offsetof(SelectionDrawWork,command));
            asm ("" : "+l"(command_pointer));
            register DmaCommand const * value asm("r9")=command_pointer;
            asm ("" : "+r"(value));
            register DmaCommand * end=queue->end;
            asm ("" : "+l"(end));
            register DmaCommand * capacity asm("r0")=queue->capacity_end;
            asm ("" : "+l"(capacity));
            if(end!=capacity)
            {
                if(end)
                {
                    register DmaCommand * destination asm("r0")=end;
                    asm ("" : "+l"(destination));
                    register u8 *copy_stack asm("sp");
                    asm ("" : "=r"(copy_stack));
                    register DmaCommand const * source asm("r1")=(DmaCommand const *)(copy_stack+offsetof(SelectionDrawWork,command));
                    asm ("" : "+l"(source));
                    {
                        register u32 reserved_5 asm("r5");
                        register u32 reserved_6 asm("r6");
                        register u32 reserved_7 asm("r7");
                        asm ("" : "=l"(reserved_5),"=l"(reserved_6),"=l"(reserved_7));
                        *destination=*source;
                        asm ("" : : "l"(reserved_5),"l"(reserved_6),"l"(reserved_7));
                    }
                }
                register DmaTransferQueue *stored asm("r5")=queue_storage;
                asm ("" : "+l"(stored));
                ++stored->end;
                register u8 *slice_base asm("r6")=(u8 *)&options;
                asm ("" : "+l"(slice_base));
                register u8 const *slice asm("r6")=slice_base+offsetof(SelectionDrawWork,frame)+offsetof(SelectionFrame,palettes);
                asm ("" : "+l"(slice));
                palette_slice=slice;
                asm ("" : "+m"(palette_slice));
            }
            else
            {
                register DmaCommand * previous_end asm("r8")=end;
                asm ("" : "+r"(previous_end));
                count_one=(
                {
                    register u32 insert_one asm("r0")=one;
                    asm ("" : "+l"(insert_one));
                    insert_one;
                });
                register DmaTransferQueue *for_size asm("r1")=queue_storage;
                asm ("" : "+l"(for_size));
                register DmaCommand * begin asm("r0")=for_size->begin;
                asm ("" : "+l"(begin));
                register DmaCommand *end_for_size asm("r2")=previous_end;
                asm ("" : "+l"(end_for_size));
                register i32 difference asm("r0")=(u8 *)end_for_size-(u8 *)begin;
                asm ("" : "+l"(difference));
                register u32 cached_size asm("r4")=difference>>4;
                asm ("" : "+l"(cached_size));
                size_one=cached_size;
                register u32 const * count_address asm("r1")=&count_one;
                asm ("" : "+l"(count_address));
                register u32 const * growth_address asm("r0")=&size_one;
                asm ("" : "+l"(growth_address));
                growth_address=SelectSelectionDmaGrowth(cached_size,1,growth_address,count_address);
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
                register DmaCommand * output asm("r5")=allocation;
                asm ("" : "+l"(output));
                saved_allocation=output;
                asm ("" : "+m"(saved_allocation));
                register DmaTransferQueue *for_copy asm("r3")=queue_storage;
                asm ("" : "+l"(for_copy));
                DmaCommand * input=(
                {
                    register DmaCommand * pinned asm("r2")=for_copy->begin;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand * copy_output=(
                {
                    register DmaCommand * pinned asm("r3")=output;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                register u8 *slice_base asm("r4")=(u8 *)&options;
                asm ("" : "+l"(slice_base));
                register u8 const *slice asm("r4")=slice_base+offsetof(SelectionDrawWork,frame)+offsetof(SelectionFrame,palettes);
                asm ("" : "+l"(slice));
                palette_slice=slice;
                asm ("" : "+m"(palette_slice));
                DmaCommand *limit=previous_end;
                if(input!=limit) do
                {
                    if(copy_output)
                    {
                        register u32 keep7 asm("r7");
                        asm ("" : "=l"(keep7));
                        *copy_output=*input;
                        asm ("" : : "l"(keep7));
                    }
                    ++input;
                    ++copy_output;
                }
                while(input!=previous_end);
                output=copy_output;
                asm ("" : "+l"(output));
                register u32 insert_count asm("r0")=count_one;
                asm ("" : "+l"(insert_count));
                if(insert_count==1)
                {
                    register DmaCommand *checked_output asm("r5")=output;
                    asm ("" : "+l"(checked_output));
                    if(checked_output)
                    {
                        register DmaCommand * destination asm("r0")=checked_output;
                        asm ("" : "+l"(destination));
                        register DmaCommand const * source asm("r1")=value;
                        asm ("" : "+l"(source));
                        {
                            register u32 reserved_4 asm("r4");
                            register u32 reserved_7 asm("r7");
                            asm ("" : "=l"(reserved_4),"=l"(reserved_7));
                            *destination=*source;
                            asm ("" : : "l"(reserved_4),"l"(reserved_7));
                        }
                    }
                    ++output;
                }
                else
                {
                    register u32 remaining asm("r8")=insert_count;
                    asm ("" : "+r"(remaining));
                    register DmaCommand *tail asm("r2")=output;
                    asm ("" : "+l"(tail));
                    if(insert_count!=0)do
                    {
                        register DmaCommand *checked_tail asm("r2")=tail;
                        asm ("" : "+l"(checked_tail));
                        if(checked_tail)
                        {
                            register u32 reserve asm("r3"),keep7 asm("r7");
                            asm ("" : "=l"(reserve),"=l"(keep7));
                            *checked_tail=*value;
                            asm ("" : : "l"(reserve),"l"(keep7));
                        }
                        register u32 decrement asm("r0")=(u32)-1;
                        asm ("" : "+l"(decrement));
                        remaining+=decrement;
                        asm ("" : "+r"(remaining));
                        ++tail;
                        register u32 test asm("r1")=remaining;
                        asm ("" : "+l"(test));
                        u32 tested;
                        asm ("" : "=l"(tested) : "0"(test));
                        if(tested==0)break;
                    }
                    while(true);
                    output=tail;
                    asm ("" : "+l"(output));
                }
                register DmaTransferQueue *for_destroy asm("r3")=queue_storage;
                asm ("" : "+l"(for_destroy));
                DmaCommand * destroy_end=(
                {
                    register DmaCommand * pinned asm("r2")=for_destroy->end;
                    asm ("" : "+l"(pinned));
                    pinned;
                });
                DmaCommand * destroy_begin=(
                {
                    register DmaCommand * pinned asm("r0")=for_destroy->begin;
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
                register DmaCommand * new_begin asm("r4")=saved_allocation;
                asm ("" : "+l"(new_begin));
                register DmaTransferQueue *for_store asm("r6")=queue_storage;
                asm ("" : "+l"(for_store));
                for_store->begin=new_begin;
                for_store->end=output;
                for_store->capacity_end=(DmaCommand *)new_end;
            }
        }
        register DmaTransferQueue *palette_queue asm("r4")=HardwareContext_GetDmaQueue(*(void **)panel);
        asm ("" : "+l"(palette_queue));
        register u8 *palette_stack asm("sp");
        asm ("" : "=r"(palette_stack));
        register void const *palette_source asm("r5")=*(void const *const *)(palette_stack+offsetof(SelectionDrawWork,frame)+offsetof(SelectionFrame,palettes));
        asm ("" : "+l"(palette_source));
        register u8 *handle asm("r7")=palette_storage;
        asm ("" : "+l"(handle));
        register u32 palette_index asm("r2")=ResourceHandle_GetIndex(handle,*(u32 *)(handle+4));
        asm ("" : "+l"(palette_index));
        void const *palette_data=*(void const *const *)(palette_stack+offsetof(SelectionDrawWork,frame)+offsetof(SelectionFrame,palettes));
        asm ("" : "+l"(palette_data));
        register u32 palette_bytes asm("r3")=0;
        asm ("" : "+l"(palette_bytes));
        if(palette_data)
        {
            register u8 const *slice asm("r0")=palette_slice;
            asm ("" : "+l"(slice));
            palette_bytes=*(u16 const *)(slice+4);
        }
        register DmaTransferQueue *queue_second asm("r6")=palette_queue;
        asm ("" : "+l"(queue_second));
        palette_index<<=5;
        asm ("" : "+l"(palette_index));
        register u32 base asm("r1")=0x05000200;
        asm ("" : "+l"(base));
        palette_index+=base;
        asm ("" : "+l"(palette_index));
        register DmaCommand *palette_command asm("r0");
        register u8 *palette_command_stack asm("sp");
        asm ("" : "=r"(palette_command_stack));
        palette_command=(DmaCommand *)(palette_command_stack+offsetof(SelectionDrawWork,command));
        asm ("" : "+l"(palette_command));
        register void const *palette_argument asm("r1")=palette_source;
        asm ("" : "+l"(palette_argument));
        DmaCommand_InitializeCopy(palette_command,palette_argument,(void *)palette_index,palette_bytes);
        {
            register DmaCommand *command_pointer asm("r2");
            register u8 *command_stack asm("sp");
            asm ("" : "=r"(command_stack));
            command_pointer=(DmaCommand *)(command_stack+offsetof(SelectionDrawWork,command));
            asm ("" : "+l"(command_pointer));
            register DmaCommand const * value asm("r8")=command_pointer;
            asm ("" : "+r"(value));
            register DmaCommand * end=queue_second->end;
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
                        register u32 reserved_2 asm("r2");
                        register u32 reserved_7 asm("r7");
                        asm ("" : "=l"(reserved_2),"=l"(reserved_7));
                        *destination=*source;
                        asm ("" : : "l"(reserved_2),"l"(reserved_7));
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
                    register u32 insert_one asm("r0")=1;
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
                growth_address=SelectSelectionDmaGrowth(cached_size,1,growth_address,count_address);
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
                register DmaCommand * output asm("r5")=allocation;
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
                    register DmaCommand *checked_output asm("r5")=output;
                    asm ("" : "+l"(checked_output));
                    if(checked_output)
                    {
                        register DmaCommand * destination asm("r0")=checked_output;
                        asm ("" : "+l"(destination));
                        register DmaCommand const * source asm("r1")=value;
                        asm ("" : "+l"(source));
                        {
                            register u32 reserved_4 asm("r4");
                            asm ("" : "=l"(reserved_4));
                            *destination=*source;
                            asm ("" : : "l"(reserved_4));
                        }
                    }
                    ++output;
                }
                else
                {
                    register u32 remaining asm("r3")=insert_count;
                    asm ("" : "+l"(remaining));
                    register DmaCommand * tail asm("r2")=output;
                    asm ("" : "+l"(tail));
                    while(remaining!=0)
                    {
                        register DmaCommand *checked_tail asm("r2")=tail;
                        asm ("" : "+l"(checked_tail));
                        if(checked_tail)
                        {
                            register u32 reserved asm("r3");
                            asm ("" : "=l"(reserved));
                            *checked_tail=*value;
                            asm ("" : : "l"(reserved));
                        }
                        --remaining;
                        asm ("" : "+l"(remaining));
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
