#include "entity.hh"
#include "placeholder.hh"

#include <string.h>

#define NPC_EXTRA_CODE(address) SECTION(".text.npc_extra." #address)

struct NpcJumpingTile
{
    u32 flags;
};

struct NpcJumpingTerrain
{
    NpcJumpingTile const * tiles;
    u8 const * indices;
    u16 width, height;
};

struct NpcJumpingBounds
{
    u32 words[2];
    NpcJumpingBounds() {}
};

struct NpcJumpingBoundsMethods
{
    STRUCT_PAD(0x00, 0x0C);
    void (*get_bounds)(NpcJumpingBounds *, void *);
};
struct NpcJumpingEntityLayout
{
    STRUCT_PAD(0x00, 0x14);
    NpcJumpingBoundsMethods * methods;
};

struct NpcJumpingMovement;
EC void ResetNpcJumpingDown(NpcJumpingMovement &) asm("ResetEntityMovementPositiveY");
EC void ResetNpcJumpingUp(NpcJumpingMovement &) asm("ResetEntityMovementNegativeY");
EC void ResetNpcJumpingLeft(NpcJumpingMovement &) asm("ResetEntityMovementNegativeX");
EC void ResetNpcJumpingRight(NpcJumpingMovement &) asm("ResetEntityMovementPositiveX");

struct NpcJumpingMovement
{
    i32 down, up, left, right;
    NpcJumpingTerrain terrain;
    NpcJumpingBounds bounds;
    i32 step;

    NpcJumpingMovement(NpcJumpingTerrain const & input_terrain, NpcJumpingBounds const & input_bounds, i32 limit, NpcJumpingTerrain & terrain_output, NpcJumpingBounds & bounds_output)
    {
        register NpcJumpingMovement * cursor asm("r5") = this;
        asm("" : "+l"(cursor));
        register i32 low_limit asm("r2") = limit;
        asm("" : "+l"(low_limit));
        register i32 saved_limit asm("r8") = low_limit;
        asm("" : "+h"(saved_limit));
        register i32 upper asm("r1") = limit + 1;
        asm("" : "+l"(upper));
        down = upper;
        register i32 lower asm("r0") = -limit - 1;
        asm("" : "+l"(lower));
        cursor->up = lower;
        cursor->left = lower;
        cursor->right = upper;
        terrain_output = input_terrain;
        register u32 copy_source_end asm("r0");
        asm("" : "=l"(copy_source_end));
        register u32 copy_destination_end asm("r1");
        asm("" : "=l"(copy_destination_end));
        register u32 copied_terrain_word asm("r2");
        asm("" : "=l"(copied_terrain_word));
        bounds_output = input_bounds;
        asm("" : : "l"(copy_source_end), "l"(copy_destination_end), "l"(copied_terrain_word));
        register i32 stored_limit asm("r4") = saved_limit;
        asm("" : "+l"(stored_limit));
        cursor->step = stored_limit;
    }

    i32 GetDown(NpcJumpingMovement * cursor)
    {
        i32 distance = down;
        if (distance > step)
        {
            ResetNpcJumpingDown(*cursor);
            register i32 result asm("r0") = down;
            asm("" : "+l"(result));
            return result;
        }
        register i32 result asm("r0") = distance;
        asm("" : "+l"(result));
        return result;
    }

    i32 GetUp(NpcJumpingMovement * cursor)
    {
        i32 distance = up;
        if (distance < -step)
        {
            ResetNpcJumpingUp(*cursor);
            register i32 result asm("r0") = up;
            asm("" : "+l"(result));
            return result;
        }
        register i32 result asm("r0") = distance;
        asm("" : "+l"(result));
        return result;
    }

    i32 GetLeft(NpcJumpingMovement * cursor)
    {
        i32 distance = left;
        if (distance < -step)
        {
            ResetNpcJumpingLeft(*cursor);
            register i32 result asm("r0") = left;
            asm("" : "+l"(result));
            return result;
        }
        register i32 result asm("r0") = distance;
        asm("" : "+l"(result));
        return result;
    }

    i32 GetRight(NpcJumpingMovement * cursor)
    {
        i32 distance = right;
        if (distance > step)
        {
            ResetNpcJumpingRight(*cursor);
            register i32 result asm("r0") = right;
            asm("" : "+l"(result));
            return result;
        }
        register i32 result asm("r0") = distance;
        asm("" : "+l"(result));
        return result;
    }
};

inline void * operator new(size_t, NpcJumpingMovement * movement) { return movement; }

struct NpcJumpingEntity : AEntity
{
    NpcJumpingEntity();
    Location * saved_location;
    i32 height_q16;
    i32 vertical_speed_q16;
    u8 facing;
    bool jumping;
};

struct NpcJumpingServices
{
    struct Methods
    {
        STRUCT_PAD(0x00, 0x34);
        NpcJumpingTerrain (*get_terrain)(NpcJumpingServices *, u32);
        STRUCT_PAD(0x38, 0x40);
        AEntity * (*get_actor)(NpcJumpingServices *, u32);
        STRUCT_PAD(0x44, 0x13C);
        void (*play_landing)(NpcJumpingServices *, u32);
    } * methods;
};

EC void PlayNpcJumpingDogSound(AEntity *, Location const *) asm("DogEntity_PlayIfNearby");

inline i32 GetNpcJumpingMinimumStep()
{
    register i32 limit asm("r0") = -116508;
    asm("" : "+l"(limit));
    return limit;
}

EC void UpdateJumpingNpcPhysics(NpcJumpingEntity *) NPC_EXTRA_CODE(08038110);
EC void UpdateJumpingNpcPhysics(NpcJumpingEntity * input_self)
{
    register NpcJumpingEntity * self asm("r6") = input_self;
    asm("" : "+l"(self));
    register bool * jumping asm("r4") = &self->jumping;
    asm("" : "+l"(jumping));
    if (!*jumping)
        return;
    NpcJumpingServices * game = reinterpret_cast<NpcJumpingServices *>(self->game_object);
    asm("" : "+l"(game));
    register u32 map asm("r2") = self->location_map;
    asm("" : "+l"(map));
    NpcJumpingTerrain terrain = game->methods->get_terrain(game, map);
    register NpcJumpingTerrain * landing_terrain asm("r8") = &terrain;
    asm("" : "+h"(landing_terrain));
    i32 speed = self->vertical_speed_q16 - 18339;
    self->vertical_speed_q16 = speed;
    i32 height = self->height_q16 + speed;
    self->height_q16 = height;
    if (height > 0)
    {
        NpcJumpingBounds bounds;
        NpcJumpingBounds returned_bounds;
        Placeholder<NpcJumpingMovement> movement_storage;
        register NpcJumpingBoundsMethods * box_methods asm("r1") = reinterpret_cast<NpcJumpingEntityLayout *>(self)->methods;
        asm("" : "+l"(box_methods));
        register NpcJumpingBounds * box_output asm("r0");
        asm("add %0, sp, %1" : "=l"(box_output) : "I"(sizeof(NpcJumpingTerrain) + sizeof(NpcJumpingMovement)));
        register void (*get_bounds)(NpcJumpingBounds *, void *) asm("r2") = box_methods->get_bounds;
        asm("" : "+l"(get_bounds));
        get_bounds(box_output, self);
        register u32 first_bound asm("r1") = returned_bounds.words[0];
        asm("" : "+l"(first_bound));
        register u32 second_bound asm("r2") = returned_bounds.words[1];
        asm("" : "+l"(second_bound));
        bounds.words[0] = first_bound;
        bounds.words[1] = second_bound;
        new (reinterpret_cast<NpcJumpingMovement *>(&movement_storage)) NpcJumpingMovement(terrain, bounds, 32, reinterpret_cast<NpcJumpingMovement *>(&movement_storage)->terrain, reinterpret_cast<NpcJumpingMovement *>(&movement_storage)->bounds);
        register NpcJumpingMovement * movement asm("r5");
        asm("" : "=l"(movement));
        register i32 x asm("r4") = self->x_q16;
        i32 y = self->y_q16;
        asm("" : "+l"(x), "+l"(y));
        register i32 distance asm("r1");
        switch (self->facing)
        {
        case 1:
            distance = reinterpret_cast<NpcJumpingMovement *>(&movement_storage)->GetUp(movement) << 16;
            asm("" : "+l"(distance));
            if (distance > GetNpcJumpingMinimumStep())
                goto apply_y;
            {
                register i32 limit asm("r5") = -116508;
                asm("" : "+l"(limit));
                y += limit;
            }
            break;
        case 0:
            distance = reinterpret_cast<NpcJumpingMovement *>(&movement_storage)->GetDown(movement) << 16;
            asm("" : "+l"(distance));
            if (distance >= 116508)
                goto clamp_down;
        apply_y:
            y += distance;
            break;
        clamp_down:
            {
                register i32 limit asm("r0") = 116508;
                asm("" : "+l"(limit));
                y += limit;
            }
            break;
        case 3:
            distance = reinterpret_cast<NpcJumpingMovement *>(&movement_storage)->GetRight(movement) << 16;
            asm("" : "+l"(distance));
            if (distance >= 116508)
                distance = 116508;
        apply_x:
            x += distance;
            break;
        case 2:
            distance = reinterpret_cast<NpcJumpingMovement *>(&movement_storage)->GetLeft(movement) << 16;
            asm("" : "+l"(distance));
            if (distance > GetNpcJumpingMinimumStep())
                goto apply_x;
            {
                register i32 limit asm("r2") = -116508;
                asm("" : "+l"(limit));
                x += limit;
            }
            break;
        }
        self->x_q16 = x;
        self->y_q16 = y;
    }
    else
    {
        self->height_q16 = 0;
        *jumping = false;
        Location location = self->GetLocation();
        memcpy(self->saved_location, &location, sizeof(Location));
        register i32 tile_x asm("r0") = self->x_q16;
        register i32 tile_y asm("r1") = self->y_q16;
        asm("" : "+l"(tile_x), "+l"(tile_y));
        tile_x >>= 19;
        asm("" : "+l"(tile_x));
        register u32 column asm("r12") = tile_x;
        asm("" : "+h"(column));
        register u32 row asm("r3") = tile_y >> 19;
        asm("" : "+l"(row));
        register NpcJumpingTile const * tiles asm("r1") = terrain.tiles;
        asm("" : "+l"(tiles));
        register NpcJumpingTerrain * grid asm("r5") = landing_terrain;
        asm("" : "+l"(grid));
        register u32 width asm("r0") = grid->width;
        asm("" : "+l"(width));
        NpcJumpingTile const * tile;
        if (tiles != nullptr && column <= width)
        {
            register u32 height asm("r2") = grid->height;
            asm("" : "+l"(height));
            if (row > height)
                goto missing_tile;
            register u8 const * indices asm("r2") = terrain.indices;
            asm("" : "+l"(indices));
            register u32 index asm("r0") = row * width;
            asm("" : "+l"(index));
            index += column;
            asm("" : "+l"(index));
            if (indices != nullptr)
                index = indices[index];
            tile = &tiles[index];
        }
        else
        {
        missing_tile:
            tile = nullptr;
        }
        asm("" : : "l"(game));
        if (tile == nullptr)
        {
            register u8 * method_address asm("r0") = reinterpret_cast<u8 *>(game->methods);
            asm("" : "+l"(method_address));
            register u32 offset asm("r3") = offsetof(NpcJumpingServices::Methods, play_landing);
            asm("" : "+l"(offset));
            method_address += offset;
            asm("" : "+l"(method_address));
            typedef void (*PlayLandingSound)(NpcJumpingServices *, u32);
            register PlayLandingSound play_sound asm("r2") = *reinterpret_cast<PlayLandingSound *>(method_address);
            asm("" : "+l"(play_sound));
            play_sound(game, 1);
        }
        else if (static_cast<i32>(tile->flags << 30) < 0)
        {
            register u8 * method_address asm("r0") = reinterpret_cast<u8 *>(game->methods);
            asm("" : "+l"(method_address));
            register u32 offset asm("r4") = offsetof(NpcJumpingServices::Methods, play_landing);
            asm("" : "+l"(offset));
            method_address += offset;
            asm("" : "+l"(method_address));
            typedef void (*PlayLandingSound)(NpcJumpingServices *, u32);
            register PlayLandingSound play_sound asm("r2") = *reinterpret_cast<PlayLandingSound *>(method_address);
            asm("" : "+l"(play_sound));
            play_sound(game, 0);
        }
        else
        {
            NpcJumpingServices * sound_game = reinterpret_cast<NpcJumpingServices *>(self->game_object);
            AEntity * dog = sound_game->methods->get_actor(sound_game, 43);
            if (dog != nullptr)
                PlayNpcJumpingDogSound(dog, &location);
        }
    }
}
