#include "farmer_entity_layout.hh"
#include "entity_sound_channel.hh"

#define ENTITY_CODE(address) SECTION(".text.entities_part1." #address)

struct FarmerSlideTerrain
{
    void const * info;
    u8 const * map;
    u16 width;
    u16 height;
};

struct FarmerSlideGameVTable
{
    STRUCT_PAD(0x00, 0x34);
    FarmerSlideTerrain (*get_terrain)(GameObject *, u32);
};

EC void ClampEntityMovementToSolidTiles(FarmerSlideTerrain const * grid, Box const * box, i32 * down, i32 * up, i32 * left, i32 * right);
EC bool DoesEntityCollisionRectangleHitSolidTile(FarmerSlideTerrain const * grid, Box const * box);
EC u32 FarmerEntity_FindVerticalClearStep(FarmerEntity const * self, FarmerSlideTerrain const * map, Box const * box, i32 delta, u32 limit);
EC u32 FarmerEntity_FindHorizontalClearStep(FarmerEntity const * self, FarmerSlideTerrain const * map, Box const * box, i32 delta, u32 limit);
EC bool FarmerEntity_IsAdjacentBoxClear(FarmerEntity const * self, FarmerSlideTerrain const * map, i32 facing, Box const * box);

static inline bool IsFarmerSlideBoxClear(FarmerSlideTerrain const * grid, Box const & box)
{
    return !DoesEntityCollisionRectangleHitSolidTile(grid, &box);
}

static inline void ShiftBox(Box & box, i32 dx, i32 dy)
{
    box.x1 += dx;
    box.y1 += dy;
    box.x2 += dx;
    box.y2 += dy;
}

template <typename T> static inline T const & FarmerSlideMin(T const & a, T const & b)
{
    return a > b ? b : a;
}

EC void FarmerEntity_MoveWithSliding(FarmerEntity * self, i32 facing, u32 distance) ENTITY_CODE(0802536C);
EC void FarmerEntity_MoveWithSliding(FarmerEntity * self, i32 facing, u32 distance)
{
    u32 map = self->GetMap();
    GameObject * game = self->game_object;
    FarmerSlideTerrain terrain = (*reinterpret_cast<FarmerSlideGameVTable const **>(game))->get_terrain(game, map);
    FarmerSlideTerrain const * grid = &terrain;
    i32 x = self->x_q16 >> 16;
    i32 y = self->y_q16 >> 16;
    Box bounds = self->GetBox();

    i32 moved;

    switch (facing)
    {
    case 0:
        moved = distance;
        ClampEntityMovementToSolidTiles(grid, &bounds, &moved, nullptr, nullptr, nullptr);
        if (moved != 0)
        {
            y += moved;
            ShiftBox(bounds, 0, moved);
            distance -= abs(moved);
        }
        break;
    case 1:
        moved = -distance;
        ClampEntityMovementToSolidTiles(grid, &bounds, nullptr, &moved, nullptr, nullptr);
        if (moved != 0)
        {
            y += moved;
            ShiftBox(bounds, 0, moved);
            distance -= abs(moved);
        }
        break;
    case 2:
        moved = -distance;
        ClampEntityMovementToSolidTiles(grid, &bounds, nullptr, nullptr, &moved, nullptr);
        if (moved != 0)
        {
            x += moved;
            ShiftBox(bounds, moved, 0);
            distance -= abs(moved);
        }
        break;
    case 3:
        moved = distance;
        ClampEntityMovementToSolidTiles(grid, &bounds, nullptr, nullptr, nullptr, &moved);
        if (moved != 0)
        {
            x += moved;
            ShiftBox(bounds, moved, 0);
            distance -= abs(moved);
        }
        break;
    default:
        return;
    }

    if (distance != 0)
    {
        i32 slide = facing;
        u32 step = 0;
        Box probe = bounds;
        switch (facing)
        {
        case 0: ShiftBox(probe, 0, 1); break;
        case 1: ShiftBox(probe, 0, -1); break;
        case 2: ShiftBox(probe, -1, 0); break;
        case 3: ShiftBox(probe, 1, 0); break;
        }

        switch (facing)
        {
        case 0:
        case 1:
            step = FarmerEntity_FindHorizontalClearStep(self, grid, &probe, -1, 8);
            if (step <= 8 && IsFarmerSlideBoxClear(grid, bounds.Moved(-step, 0)))
                slide = 2;
            else
            {
                step = FarmerEntity_FindHorizontalClearStep(self, grid, &probe, 1, 8);
                if (step <= 8 && IsFarmerSlideBoxClear(grid, bounds.Moved(step, 0)))
                    slide = 3;
            }
            break;
        case 2:
        case 3:
            step = FarmerEntity_FindVerticalClearStep(self, grid, &probe, -1, 8);
            if (step <= 8 && IsFarmerSlideBoxClear(grid, bounds.Moved(0, -step)))
                slide = 1;
            else
            {
                step = FarmerEntity_FindVerticalClearStep(self, grid, &probe, 1, 8);
                if (step <= 8 && IsFarmerSlideBoxClear(grid, bounds.Moved(0, step)))
                    slide = 0;
            }
            break;
        }

        if ((slide == facing || step > 3) && map == 2 && self->motion == 2 && FarmerEntity_IsAdjacentBoxClear(self, grid, facing, &bounds))
        {
            AudioPlayer_StartSong(FindEntitySoundChannel(self->game_object), 0x69);
            i32 jump = 0;
            i32 target = 0;
            switch (facing)
            {
            case 0: jump = bounds.y2 - bounds.y1 + 16; target = y + jump; break;
            case 1: jump = -(bounds.y2 - bounds.y1 + 16); target = y + jump; break;
            case 2: jump = -(bounds.x2 - bounds.x1 + 16); target = x + jump; break;
            case 3: jump = bounds.x2 - bounds.x1 + 16; target = x + jump; break;
            }
            if (self->state == 0)
            {
                self->state = 0x2C;
                self->unk_80 = jump << 12;
                *reinterpret_cast<i16 *>(&self->unk_84) = target;
            }
            else if (self->state == 7)
            {
                self->state = 0x2D;
                self->unk_80 = (jump << 16) / 12;
                *reinterpret_cast<i16 *>(&self->unk_84) = target;
            }
        }
        else if (slide != facing)
        {
            u32 amount = FarmerSlideMin(step, distance);
            switch (slide)
            {
            case 0: y += amount; break;
            case 1: y -= amount; break;
            case 2: x -= amount; break;
            case 3: x += amount; break;
            }
        }
    }

    self->x_q16 = x << 16;
    self->y_q16 = y << 16;
}
