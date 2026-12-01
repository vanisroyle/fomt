#include "g5_inventory.hh"
#include "g5_graphics.hh"
#include "sprite_rendering.hh"
EC u32 TileHandle_GetTileIndex(void *,u32);
EC u32 ResourceHandle_GetIndex(void *,u32);
union MessageSpriteTemplate
{
    u64 value;
    u32 words[2];
};
EC MessageSpriteTemplate InitializeMessageSpriteAttributes(u32,u32,u32,u32,u32,u32,u32);
EC SECTION(".text.g5_080CC58C") void InventoryMenu_DrawResourceSlotCountSprites(void *panel_input,void *oam_input) // 0x080CC58C
{
    u8 *input=(u8 *)panel_input;
    SpriteOamBuffer *input_oam=(SpriteOamBuffer *)oam_input;
    register u8 *panel asm("r10")=input;
    SpriteOamBuffer *oam=input_oam;
    u32 slot;
    u32 *count_field;
    u32 empty;
    PruneInactivePanelDrawCommands(input);
    register u32 initial_zero asm("r0")=0;
    slot=initial_zero;
    register u32 *initial_count asm("r0")=(u32 *)(panel+0x214);
    register u32 length asm("r0")=*initial_count;
    register u32 first_slot asm("r1")=slot;
    if(first_slot<length)
    {
        register u32 *cached_count asm("r2")=(u32 *)(panel+0x214);
        asm ("" : "+l"(cached_count));
        count_field=cached_count;
        register u32 *handles_low asm("r0")=(u32 *)(panel+0x2b0);
        asm ("" : "+l"(handles_low));
        register u32 *handles asm("r9")=handles_low;
        register u32 *entry=(u32 *)(panel+0x21c);
        asm ("" : "+l"(entry) : : "r0","r1","r2","r3","r4","r5","r6");
        do
        {
            register u32 is_empty asm("r1")=entry[0]==0||entry[1]==0;
            empty=is_empty;
            if(is_empty==0)
            {
                register u32 index asm("r1")=slot;
                register u32 offset asm("r0")=index<<2;
                register DrawingPosition const *positions asm("r1")=gInventorySlotCountPositions;
                offset+=(u32)positions;
                register u32 y asm("r5")=*(u32 const *)offset;
                register u32 x asm("r6")=y;
                x+=15;
                x<<=24;
                register u32 mask asm("r2")=0xffffff00;
                y&=mask;
                x>>=21;
                y<<=16;
                y>>=21;
                register u32 slot_for_handle asm("r0")=slot;
                register u32 handle_offset asm("r4")=slot_for_handle<<3;
                register u8 *base_panel asm("r1")=panel;
                register u8 *tile_handle asm("r0")=(u8 *)(handle_offset+(u32)base_panel);
                register u32 tile_offset asm("r2")=0x2ac;
                asm ("" : "+l"(tile_offset));
                tile_handle+=tile_offset;
                register u32 *tile_values asm("r2")=handles;
                register u32 tile_id asm("r1")=tile_values[0];
                register u32 tile asm("r8")=TileHandle_GetTileIndex(tile_handle,tile_id);
                handle_offset+=(u32)panel;
                register u32 palette_offset asm("r0")=0x2ec;
                asm ("" : "+l"(palette_offset));
                handle_offset+=palette_offset;
                asm ("" : "+l"(handle_offset));
                register u32 *palette_values asm("r2")=handles;
                register u32 palette_id asm("r1")=palette_values[16];
                register u8 *palette_handle asm("r0")=(u8 *)handle_offset;
                u32 palette=ResourceHandle_GetIndex(palette_handle,palette_id);
                MessageSpriteTemplate regular_sprite=InitializeMessageSpriteAttributes(x,y,tile,palette,1,1,(
                {
                    register u32 last_argument asm("r0")=empty;
                    asm ("" : "+l"(last_argument));
                    last_argument;
                }));
                register SpriteOamBuffer *count_oam asm("r1")=oam;
                asm ("" : "+l"(count_oam));
                register u32 sprite_count asm("r2")=count_oam->sprite_count;
                if(sprite_count<=127)
                {
                    register u32 sprite_offset asm("r1")=sprite_count<<3;
                    sprite_offset+=4;
                    register SpriteOamBuffer *base_oam asm("r0")=oam;
                    register u8 *sprite_destination asm("r1")=(u8 *)base_oam+sprite_offset;
                    register u32 first_word asm("r0")=regular_sprite.words[0];
                    *(u32 *)sprite_destination=first_word;
                    MessageSpriteTemplate *saved_sprite=&regular_sprite;
                    register u32 half asm("r0")=*(u16 *)((u8 *)saved_sprite+4);
                    *(u16 *)(sprite_destination+4)=half;
                    register u32 next_count asm("r0")=sprite_count+1;
                    register SpriteOamBuffer *updated_oam asm("r1")=oam;
                    updated_oam->sprite_count=next_count;
                }
            }
            register u32 handle_step asm("r2")=8;
            asm ("" : "+l"(handle_step));
            handles=(u32 *)((u8 *)handles+handle_step);
            entry+=3;
            register u32 next_slot asm("r0")=slot;
            ++next_slot;
            slot=next_slot;
            register u32 *count_pointer asm("r1")=count_field;
            register u32 next_length asm("r0")=*count_pointer;
            register u32 current_slot asm("r2")=slot;
            asm ("" : "+l"(current_slot));
            if(current_slot>=next_length)break;
        }
        while(true);
    }
    register UiEntry *special asm("r1")=(UiEntry *)(panel+0x280);
    register u32 special_empty asm("r2")=special->tile_data==0||special->palette_data==0;
    register u32 missing=special_empty;
    if(missing==0)
    {
        register DrawingPosition const *position asm("r0")=&gInventorySpecialSlotCountPosition;
        register u32 y asm("r4")=*(u32 const *)position;
        register u32 x asm("r5")=y;
        x+=15;
        x<<=24;
        x>>=21;
        y>>=8;
        y<<=24;
        y>>=21;
        register u8 *tile_handle asm("r0")=panel+0x29c;
        register u32 tile_id asm("r1")=*(u32 *)(tile_handle+4);
        register u32 tile asm("r6")=TileHandle_GetTileIndex(tile_handle,tile_id);
        register u8 *palette_handle asm("r0")=panel+0x2a4;
        register u32 palette_id asm("r1")=*(u32 *)(palette_handle+4);
        u32 palette=ResourceHandle_GetIndex(palette_handle,palette_id);
        MessageSpriteTemplate special_sprite=InitializeMessageSpriteAttributes(x,y,tile,palette,1,1,missing);
        register SpriteOamBuffer *count_oam asm("r0")=oam;
        register u32 sprite_count asm("r2")=count_oam->sprite_count;
        if(sprite_count<=127)
        {
            register u32 sprite_offset asm("r0")=sprite_count<<3;
            sprite_offset+=4;
            register SpriteOamBuffer *base_oam asm("r1")=oam;
            register u8 *sprite_destination asm("r0")=(u8 *)base_oam+sprite_offset;
            register u32 first_word asm("r1")=special_sprite.words[0];
            *(u32 *)sprite_destination=first_word;
            MessageSpriteTemplate *saved_sprite=&special_sprite;
            register u32 half asm("r1")=*(u16 *)((u8 *)saved_sprite+4);
            *(u16 *)(sprite_destination+4)=half;
            register u32 next_count asm("r0")=sprite_count+1;
            register SpriteOamBuffer *updated_oam asm("r2")=oam;
            asm ("" : "+l"(updated_oam));
            updated_oam->sprite_count=next_count;
        }
    }
}
