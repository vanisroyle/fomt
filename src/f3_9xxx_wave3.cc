#include "prelude.h"
#include "sprite_rendering.hh"

EC void func_0809A3E0(void *);
EC u32 TileHandle_GetTileIndex(void *, u32);
EC u16 ResourceHandle_GetIndex(void *, u32);
EC SpriteOamBuffer * HardwareContext_GetOamBuffer(void *);

struct F3TileOwner
{
    void * registry;
    u32 handle;
};

struct F3GridSprite
{
    i32 y : 8;
    u32 affine_mode : 2;
    u32 object_mode : 2;
    u32 mosaic : 1;
    u32 color_mode : 1;
    u32 shape : 2;
    i32 x : 9;
    u32 affine_index_low : 3;
    u32 horizontal_flip : 1;
    u32 vertical_flip : 1;
    u32 size : 2;
    u32 tile : 10;
    u32 priority : 2;
    u32 palette : 4;
    u32 affine_parameter : 16;
};

struct F3StorageScene
{
    STRUCT_PAD(0x000, 0x300);
    F3TileOwner gridTiles;
    F3TileOwner gridPalette;
};

static inline u32 F3TileIndex(F3TileOwner * owner)
{
    return TileHandle_GetTileIndex(owner, owner->handle);
}

static inline u16 F3PaletteIndex(F3TileOwner * owner)
{
    return ResourceHandle_GetIndex(owner, owner->handle);
}

static inline void F3AppendSprite(SpriteOamBuffer * oam, F3GridSprite const & sprite)
{
    u32 count = oam->sprite_count;
    if (count < ARRAY_COUNT(oam->sprites))
    {
        SpriteAttributes * destination = &oam->sprites[count];
        destination->words[0] = reinterpret_cast<u32 const *>(&sprite)[0];
        reinterpret_cast<u16 *>(destination)[2] = reinterpret_cast<u16 const *>(&sprite)[2];
        oam->sprite_count = count + 1;
    }
}

EC SECTION(".text.f3_08099000") void func_08099000(F3StorageScene * self, u8 drawGrid)
{
    func_0809A3E0(self);
    if (drawGrid == 1)
    {
        F3GridSprite sprite;
        sprite.affine_mode = 0;
        sprite.object_mode = 0;
        sprite.mosaic = 1;
        sprite.color_mode = 0;
        sprite.shape = 2;
        sprite.affine_index_low = 0;
        sprite.horizontal_flip = 0;
        sprite.vertical_flip = 0;
        sprite.size = 0;
        sprite.palette = F3PaletteIndex(&self->gridPalette);
        sprite.affine_parameter = 0;
        sprite.priority = 1;
        for (int row = 0; row <= 4; row++)
        {
            for (int column = 0; column <= 9; column++)
            {
                sprite.x = column * 8 + 0x98;
                sprite.y = static_cast<u8>(row * 16 + 16);
                sprite.tile = static_cast<u16>(F3TileIndex(&self->gridTiles) + (row * 20 + column * 2));
                F3AppendSprite(HardwareContext_GetOamBuffer(self), sprite);
            }
        }
    }
}
