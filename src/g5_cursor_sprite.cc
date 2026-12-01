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
struct CursorFrame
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
struct CursorDrawWork
{
    CursorFrame frame;
    SpriteFrameDrawOptions options;
    DmaCommand command;
};
struct CursorSource
{
    struct Table
    {
        u32 prefix[4];
        void (*read)(CursorFrame *,CursorSource const *,u32);
    } const *table;
};
static inline u32 const *SelectCursorDmaGrowth(u32 size,u32 count,u32 const *size_address,u32 const *count_address)
{
    return size<count?count_address:size_address;
}
typedef char CursorDrawLayoutCheck[
    sizeof(DrawPrefix) == 12 && sizeof(DrawTail) == 16 &&
    sizeof(CursorFrame) == sizeof(SpriteFrameView) &&
    sizeof(CursorDrawWork) == 76 &&
    offsetof(CursorDrawWork, frame) == 0 &&
    offsetof(CursorDrawWork, command) == 60 &&
    offsetof(CursorFrame, tiles) == 8 ? 1 : -1];

EC SECTION(".text.g5_080CECE8") void InventoryMenu_DrawConditionalCursorSprite(u8 *input) // 0x080CECE8
{
    CursorFrame frame;
    SpriteFrameDrawOptions options;
    DmaCommand command;
    u32 tile_queue_size,tile_insert_count,palette_queue_size,palette_insert_count;
    u8 *saved_palette_handle;
    u8 const *palette_frame_slice;
    DmaCommand *old_queue_end,*grown_buffer;
    asm ("" : "=m"(command.is_fill),"=m"(tile_queue_size),"=m"(tile_insert_count),"=m"(palette_queue_size),"=m"(palette_insert_count),"=m"(saved_palette_handle),"=m"(palette_frame_slice),"=m"(old_queue_end),"=m"(grown_buffer));
    register u8 *panel asm("r8")=input;
    asm ("" : "+r"(panel));
    register u8 *initial_panel asm("r0")=input;
    asm ("" : "+l"(initial_panel));
    if(initial_panel[0x84])
    {
        register u8 *owner_panel asm("r1")=panel;
        asm ("" : "+l"(owner_panel));
        register u8 *state asm("r0")=*(u8 **)(*(u8 **)owner_panel+0x94);
        asm ("" : "+l"(state));
        if(state)
        {
            register u32 *page_field asm("r2")=(u32 *)(panel+0x80);
            asm ("" : "+l"(page_field));
            state+=0xbc;
            asm ("" : "+l"(state));
            register u32 page asm("r1")=*(u32 *)state;
            asm ("" : "+l"(page));
            register u32 current asm("r0")=*page_field;
            asm ("" : "+l"(current));
            u8 *visibility;
            u32 visible;
            if(current==page)goto show_cursor;
            {
                register u8 *slot_panel asm("r2")=panel;
                asm ("" : "+l"(slot_panel));
                register i32 slot asm("r0")=*(i32 *)(slot_panel+0x7c);
                asm ("" : "+l"(slot));
                if(slot<=9)goto show_cursor;
                register u8 *flag asm("r1")=panel+0x68;
                asm ("" : "+l"(flag));
                visibility=flag;
                register u32 disabled asm("r0")=0;
                asm ("" : "+l"(disabled));
                visible=disabled;
                goto apply_visibility;
            }
            show_cursor:
            {
                register u8 *flag asm("r1")=panel+0x68;
                asm ("" : "+l"(flag));
                visibility=flag;
                register u32 enabled asm("r0")=1;
                asm ("" : "+l"(enabled));
                visible=enabled;
            }
            apply_visibility:*visibility=visible;
        }
    }
    if(panel[0x68])
    {
        register u8 *mode_panel asm("r3")=panel;
        asm ("" : "+l"(mode_panel));
        register u32 mode asm("r0")=*(u32 *)(*(u8 **)mode_panel+0x88);
        asm ("" : "+l"(mode));
        register SpriteAnimator *animator asm("r4")=(SpriteAnimator *)(panel+0x38);
        asm ("" : "+l"(animator));
        if(mode==3)func_0805E8F0(animator);
        register u8 *frame_panel asm("r5")=panel;
        asm ("" : "+l"(frame_panel));
        register CursorSource *source asm("r1")=*(CursorSource **)(frame_panel+0x38);
        asm ("" : "+l"(source));
        register CursorSource::Table const *vtable asm("r3")=source->table;
        asm ("" : "+l"(vtable));
        register u32 frame_offset asm("r2")=animator->keyframe;
        asm ("" : "+l"(frame_offset));
        frame_offset*=4;
        asm ("" : "+l"(frame_offset));
        register u8 *keys asm("r0")=*(u8 **)(frame_panel+0x3c);
        asm ("" : "+l"(keys));
        keys+=frame_offset;
        asm ("" : "+l"(keys));
        register u32 frame_id asm("r2")=*(u16 *)keys;
        asm ("" : "+l"(frame_id));
        register CursorFrame *destination asm("r0")=&frame;
        asm ("" : "+l"(destination));
        typedef void (*ReadFrame)(CursorFrame *,CursorSource const *,u32);
        register ReadFrame reader asm("r3")=vtable->read;
        asm ("" : "+l"(reader));
        reader(destination,source,frame_id);
        register SpriteFrameDrawOptions *draw_options asm("r6")=&options;
        asm ("" : "+l"(draw_options));
        register u32 byte_zero asm("r1")=0;
        asm ("" : "+l"(byte_zero));
        register u32 zero asm("r0")=0;
        asm ("" : "+l"(zero));
        draw_options->offset_x=zero;
        asm ("" : "+l"(zero));
        draw_options->offset_y=zero;
        asm ("" : "+l"(zero));
        draw_options->palette_base=zero;
        asm ("" : "+l"(zero));
        draw_options->tile_base=zero;
        asm ("" : "+l"(zero));
        draw_options->priority=zero;
        asm ("" : "+l"(zero));
        draw_options->object_mode=zero;
        draw_options->flip=byte_zero;
        draw_options->affine_index=byte_zero;
        draw_options->affine_mode=zero;
        draw_options->mosaic=byte_zero;
        register CursorFrame *frame_pointer asm("r1")=&frame;
        asm ("" : "+l"(frame_pointer));
        register void const *objects asm("r0")=frame.objects;
        asm ("" : "+l"(objects));
        register u32 object_count asm("r2")=0;
        asm ("" : "+l"(object_count));
        if(objects)object_count=frame_pointer->count;
        if(object_count)
        {
            {
                register DrawPrefix *out asm("r1")=(DrawPrefix *)draw_options;
                asm ("" : "+l"(out));
                register DrawPrefix const *in asm("r0")=(DrawPrefix const *)(panel+0x4c);
                asm ("" : "+l"(in));
                {
                    register u32 reserve4 asm("r4"),reserve5 asm("r5");
                    asm ("" : "=l"(reserve4),"=l"(reserve5));
                    *out=*in;
                    asm ("" : : "l"(reserve4),"l"(reserve5));
                }
                ++out;
                ++in;
                asm ("" : "=l"(out),"=l"(in));
                {
                    register u32 reserve2 asm("r2"),reserve3 asm("r3");
                    asm ("" : "=l"(reserve2),"=l"(reserve3));
                    *(DrawTail *)out=*(DrawTail const *)in;
                    asm ("" : : "l"(reserve2),"l"(reserve3));
                }
            }
            register u8 *coordinate_panel asm("r1")=panel;
            asm ("" : "+l"(coordinate_panel));
            draw_options->offset_x=*(u16 *)(coordinate_panel+0x34);
            draw_options->offset_y=*(u16 *)(coordinate_panel+0x36);
            register u32 mosaic asm("r5")=1;
            asm ("" : "+l"(mosaic));
            register u32 one_low asm("r2")=1;
            asm ("" : "+l"(one_low));
            register u32 one asm("r10")=one_low;
            asm ("" : "+r"(one));
            register u32 priority asm("r3")=one;
            asm ("" : "+l"(priority));
            draw_options->priority=priority;
            register u8 *palette_handle asm("r4")=panel+0x74;
            asm ("" : "+l"(palette_handle));
            draw_options->palette_base=ResourceHandle_GetIndex(palette_handle,*(u32 *)(palette_handle+4));
            register u8 *tile_handle asm("r7")=panel+0x6c;
            asm ("" : "+l"(tile_handle));
            draw_options->tile_base=TileHandle_GetTileIndex(tile_handle,*(u32 *)(tile_handle+4));
            draw_options->mosaic=mosaic;
            register u8 *owner_panel asm("r5")=panel;
            asm ("" : "+l"(owner_panel));
            register void *oam asm("r0")=HardwareContext_GetOamBuffer(*(void **)owner_panel);
            asm ("" : "+l"(oam));
            register u8 *object_stack asm("sp");
            asm ("" : "=r"(object_stack));
            register void const *draw_objects asm("r1")=*(void const *const *)(object_stack+offsetof(CursorDrawWork,frame));
            asm ("" : "+l"(draw_objects));
            register CursorFrame *count_frame asm("r3")=&frame;
            asm ("" : "+l"(count_frame));
            register u32 draw_count asm("r2")=0;
            asm ("" : "+l"(draw_count));
            saved_palette_handle=palette_handle;
            asm ("" : "+m"(saved_palette_handle));
            if(draw_objects)draw_count=count_frame->count;
            func_0805E99C(oam,draw_objects,draw_count,draw_options);
            register DmaTransferQueue *tile_queue asm("r5")=HardwareContext_GetDmaQueue(*(
            {
                register u8 *pinned asm("r1")=panel;
                asm ("" : "+l"(pinned));
                (void **)pinned;
            }));
            asm ("" : "+l"(tile_queue));
            register u8 const *tile_slice asm("r4")=(u8 const *)&frame.tiles;
            asm ("" : "+l"(tile_slice));
            register u8 *tile_stack asm("sp");
            asm ("" : "=r"(tile_stack));
            register void const *tile_low asm("r2")=*(void const *const *)(tile_stack+offsetof(CursorDrawWork,frame)+offsetof(CursorFrame,tiles));
            asm ("" : "+l"(tile_low));
            register void const *tile_source asm("r9")=tile_low;
            asm ("" : "+r"(tile_source));
            register u32 tile_index asm("r2")=TileHandle_GetTileIndex(tile_handle,*(u32 *)(tile_handle+4));
            asm ("" : "+l"(tile_index));
            void const *tile_data=*(void const *const *)(tile_stack+offsetof(CursorDrawWork,frame)+offsetof(CursorFrame,tiles));
            asm ("" : "+l"(tile_data));
            register u32 tile_bytes asm("r3")=0;
            asm ("" : "+l"(tile_bytes));
            if(tile_data)tile_bytes=*(u16 const *)(tile_slice+4);
            register DmaTransferQueue *queue asm("r6")=tile_queue;
            asm ("" : "+l"(queue));
            tile_index<<=5;
            asm ("" : "+l"(tile_index));
            register u32 vram asm("r4")=0x06010000;
            asm ("" : "+l"(vram));
            tile_index+=vram;
            asm ("" : "+l"(tile_index));
            register DmaCommand *command_destination asm("r0");
            register u8 *command_stack asm("sp");
            asm ("" : "=r"(command_stack));
            command_destination=(DmaCommand *)(command_stack+offsetof(CursorDrawWork,command));
            asm ("" : "+l"(command_destination));
            register void const *tile_argument asm("r1")=tile_source;
            asm ("" : "+l"(tile_argument));
            DmaCommand_InitializeCopy(command_destination,tile_argument,(void *)tile_index,tile_bytes);
            {
                register DmaCommand *command_pointer asm("r5");
                register u8 *command_stack asm("sp");
                asm ("" : "=r"(command_stack));
                command_pointer=(DmaCommand *)(command_stack+offsetof(CursorDrawWork,command));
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
                        register DmaCommand const * source asm("r1")=(DmaCommand const *)(copy_stack+offsetof(CursorDrawWork,command));
                        asm ("" : "+l"(source));
                        {
                            register u32 reserved_4 asm("r4");
                            register u32 reserved_5 asm("r5");
                            asm ("" : "=l"(reserved_4),"=l"(reserved_5));
                            *destination=*source;
                            asm ("" : : "l"(reserved_4),"l"(reserved_5));
                        }
                    }
                    ++queue->end;
                    register u8 *slice_base asm("r4")=(u8 *)&frame;
                    asm ("" : "+l"(slice_base));
                    register u8 const *slice asm("r4")=slice_base+offsetof(CursorFrame,palettes);
                    asm ("" : "+l"(slice));
                    palette_frame_slice=slice;
                    asm ("" : "+m"(palette_frame_slice));
                }
                else
                {
                    old_queue_end=end;
                    asm ("" : "+m"(old_queue_end));
                    tile_insert_count=(
                    {
                        register u32 insert_one asm("r5")=one;
                        asm ("" : "+l"(insert_one));
                        insert_one;
                    });
                    register DmaCommand * begin asm("r0")=queue->begin;
                    asm ("" : "+l"(begin));
                    register DmaCommand *old_for_size asm("r7")=end;
                    asm ("" : "+l"(old_for_size));
                    register i32 difference asm("r0")=(u8 *)old_for_size-(u8 *)begin;
                    asm ("" : "+l"(difference));
                    register u32 cached_size asm("r4")=difference>>4;
                    asm ("" : "+l"(cached_size));
                    tile_queue_size=cached_size;
                    register u32 const * count_address asm("r1")=&tile_insert_count;
                    asm ("" : "+l"(count_address));
                    register u32 const * growth_address asm("r0")=&tile_queue_size;
                    asm ("" : "+l"(growth_address));
                    growth_address=SelectCursorDmaGrowth(cached_size,1,growth_address,count_address);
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
                    grown_buffer=output;
                    asm ("" : "+m"(grown_buffer));
                    DmaCommand * input=(
                    {
                        register DmaCommand * pinned asm("r2")=queue->begin;
                        asm ("" : "+l"(pinned));
                        pinned;
                    });
                    DmaCommand * copy_output=(
                    {
                        register DmaCommand * pinned asm("r3")=output;
                        asm ("" : "+l"(pinned));
                        pinned;
                    });
                    register u8 *slice_base asm("r0")=(u8 *)&frame;
                    asm ("" : "+l"(slice_base));
                    register u8 const *slice asm("r0")=slice_base+offsetof(CursorFrame,palettes);
                    asm ("" : "+l"(slice));
                    palette_frame_slice=slice;
                    asm ("" : "+m"(palette_frame_slice));
                    DmaCommand *limit=(
                    {
                        register DmaCommand *pinned asm("r1")=old_queue_end;
                        asm ("" : "+l"(pinned));
                        pinned;
                    });
                    if(input!=limit) do
                    {
                        if(copy_output)*copy_output=*input;
                        ++input;
                        ++copy_output;
                    }
                    while(input!=(
                    {
                        register DmaCommand *pinned asm("r0")=old_queue_end;
                        asm ("" : "+l"(pinned));
                        pinned;
                    }));
                    output=copy_output;
                    asm ("" : "+l"(output));
                    register u32 insert_count asm("r0")=tile_insert_count;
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
                                register u32 reserved_7 asm("r7");
                                asm ("" : "=l"(reserved_7));
                                *destination=*source;
                                asm ("" : : "l"(reserved_7));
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
                        register DmaCommand * pinned asm("r2")=queue->end;
                        asm ("" : "+l"(pinned));
                        pinned;
                    });
                    DmaCommand * destroy_begin=(
                    {
                        register DmaCommand * pinned asm("r0")=queue->begin;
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
                    register u8 * new_end asm("r0")=(u8 *)grown_buffer;
                    asm ("" : "+l"(new_end));
                    new_end+=bytes;
                    asm ("" : "+l"(new_end));
                    register DmaCommand * new_begin asm("r7")=grown_buffer;
                    asm ("" : "+l"(new_begin));
                    queue->begin=new_begin;
                    queue->end=output;
                    queue->capacity_end=(DmaCommand *)new_end;
                }
            }
            register DmaTransferQueue *palette_queue asm("r4")=HardwareContext_GetDmaQueue(*(
            {
                register u8 *pinned asm("r1")=panel;
                asm ("" : "+l"(pinned));
                (void **)pinned;
            }));
            asm ("" : "+l"(palette_queue));
            register u8 *palette_stack asm("sp");
            asm ("" : "=r"(palette_stack));
            register void const *palette_source asm("r5")=*(void const *const *)(palette_stack+offsetof(CursorDrawWork,frame)+offsetof(CursorFrame,palettes));
            asm ("" : "+l"(palette_source));
            register u8 *handle asm("r2")=saved_palette_handle;
            asm ("" : "+l"(handle));
            register u32 palette_index asm("r2")=ResourceHandle_GetIndex(handle,*(u32 *)(handle+4));
            asm ("" : "+l"(palette_index));
            void const *palette_data=*(void const *const *)(palette_stack+offsetof(CursorDrawWork,frame)+offsetof(CursorFrame,palettes));
            asm ("" : "+l"(palette_data));
            register u32 palette_bytes asm("r3")=0;
            asm ("" : "+l"(palette_bytes));
            if(palette_data)
            {
                register u16 const *slice=(u16 const *)palette_frame_slice;
                asm ("" : "+l"(slice) : : "r0","r1","r3","r6");
                palette_bytes=slice[2];
            }
            register DmaTransferQueue *queue_second asm("r6")=palette_queue;
            asm ("" : "+l"(queue_second));
            palette_index<<=5;
            asm ("" : "+l"(palette_index));
            register u32 base asm("r0")=0x05000200;
            asm ("" : "+l"(base));
            palette_index+=base;
            asm ("" : "+l"(palette_index));
            register DmaCommand *palette_command asm("r0");
            register u8 *palette_command_stack asm("sp");
            asm ("" : "=r"(palette_command_stack));
            palette_command=(DmaCommand *)(palette_command_stack+offsetof(CursorDrawWork,command));
            asm ("" : "+l"(palette_command));
            register void const *palette_argument asm("r1")=palette_source;
            asm ("" : "+l"(palette_argument));
            DmaCommand_InitializeCopy(palette_command,palette_argument,(void *)palette_index,palette_bytes);
            {
                register DmaCommand *command_pointer asm("r1");
                register u8 *command_stack asm("sp");
                asm ("" : "=r"(command_stack));
                command_pointer=(DmaCommand *)(command_stack+offsetof(CursorDrawWork,command));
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
                            register u32 reserved_5 asm("r5");
                            register u32 reserved_7 asm("r7");
                            asm ("" : "=l"(reserved_5),"=l"(reserved_7));
                            *destination=*source;
                            asm ("" : : "l"(reserved_5),"l"(reserved_7));
                        }
                    }
                    ++queue_second->end;
                }
                else
                {
                    register DmaCommand * previous_end asm("r10")=end;
                    asm ("" : "+r"(previous_end));
                    palette_insert_count=(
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
                    palette_queue_size=cached_size;
                    register u32 const * count_address asm("r1")=&palette_insert_count;
                    asm ("" : "+l"(count_address));
                    register u32 const * growth_address asm("r0")=&palette_queue_size;
                    asm ("" : "+l"(growth_address));
                    growth_address=SelectCursorDmaGrowth(cached_size,1,growth_address,count_address);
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
                    grown_buffer=output;
                    asm ("" : "+m"(grown_buffer));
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
                    register u32 insert_count asm("r0")=palette_insert_count;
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
                    register u8 * new_end asm("r0")=(u8 *)grown_buffer;
                    asm ("" : "+l"(new_end));
                    new_end+=bytes;
                    asm ("" : "+l"(new_end));
                    register DmaCommand * new_begin asm("r1")=grown_buffer;
                    asm ("" : "+l"(new_begin));
                    queue_second->begin=new_begin;
                    queue_second->end=output;
                    queue_second->capacity_end=(DmaCommand *)new_end;
                }
            }
        }
    }
}
