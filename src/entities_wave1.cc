#include "farmer_entity_layout.hh"
#include "item.hh"

#define ENTITY_CODE(address) SECTION(".text.entities_part1." #address)

struct FarmerUpdateInput
{
    void const * input;
    bool stamina_tick;
};

struct FarmerContactPoint
{
    FarmerContactPoint(i32 x, i32 y) : x(x), y(y) {}

    i16 x;
    i16 y;
};

template <typename T, u32 Capacity> struct FarmerFixedVector
{
    FarmerFixedVector() : count(0) {}
    ~FarmerFixedVector()
    {
        T * last = end();
        for (T * it = begin(); it != last; ++it)
            it->~T();
    }

    T * begin() { return reinterpret_cast<T *>(reinterpret_cast<u8 *>(this) + sizeof(count)); }
    T * end()
    {
        u32 offset = sizeof(count) + count * sizeof(T);
        return reinterpret_cast<T *>(reinterpret_cast<u8 *>(this) + offset);
    }

    void push_back(T const & value)
    {
        if (count < Capacity)
        {
            u32 offset = sizeof(count) + count * sizeof(T);
            new (reinterpret_cast<u8 *>(this) + offset) T(value);
            count++;
        }
    }

    u32 count;
    u32 storage[(sizeof(T) * Capacity + 3) / 4];
};

struct FarmerUpdateTerrainInfo
{
    u32 reserved : 2;
    u32 interaction_script : 15;
};

struct FarmerUpdateGameState
{
    STRUCT_PAD(0x0000, 0x1BD8);
    Farmer farmer;
};

struct FarmerUpdateTerrain
{
    FarmerUpdateTerrainInfo const * Get(u32 x, u32 y) const
    {
        FarmerUpdateTerrainInfo const * properties = info;
        u32 columns = width;
        if (properties != nullptr && x <= columns && y <= height)
        {
            u8 const * indirect = map;
            u32 index = y * columns + x;
            return properties + (indirect != nullptr ? indirect[index] : index);
        }
        return nullptr;
    }

    FarmerUpdateTerrainInfo const * info;
    u8 const * map;
    u16 width;
    u16 height;
};

struct FarmerUpdateScriptEvent
{
    FarmerUpdateScriptEvent(u32 id, u32 argument) : id(id), argument(argument) {}

    u32 id;
    u32 argument;
};

struct FarmerUpdateGameVTable
{
    STRUCT_PAD(0x00, 0x34);
    FarmerUpdateTerrain (*get_terrain)(GameObject *, u32);
    STRUCT_PAD(0x38, 0x140);
    void (*queue_script_event)(GameObject *, FarmerUpdateScriptEvent const &, u32);
};

struct FarmerUpdateActorVTable
{
    STRUCT_PAD(0x00, 0x64);
    void (*change_stamina)(FarmerEntity *, i32, i32);
};

EC void func_0802F0EC(FarmerEntity * self, void const * input, bool stamina_tick);
EC void UpdateFarmerMovementCollision(FarmerEntity * self);
EC u32 SelectFarmerAnimation(FarmerEntity * self);

EC void func_08024CD0(FarmerEntity * self, FarmerUpdateInput const * update) ENTITY_CODE(08024CD0);
EC void func_08024CD0(FarmerEntity * self, FarmerUpdateInput const * update)
{
    func_0802F0EC(self, update->input, update->stamina_tick);
    UpdateFarmerMovementCollision(self);
    u16 anim = SelectFarmerAnimation(self);
    if (self->anim_id != anim)
        self->SetAnim(anim);

    if (self->unk_24 != 0)
        self->unk_24--;
    else
        self->unk_24 = self->unk_26;

    UnknownEntityThing * graphics = self->unk_10.Get();
    if (graphics != nullptr)
        graphics->vfunc_0C();

    if ((self->x_speed_q16 != 0 || self->y_speed_q16 != 0) && self->state != 0x35)
    {
        Box original = self->GetBox();
        Box bounds = original;
        Box const * box = &bounds;
        FarmerFixedVector<FarmerContactPoint, 4> points;

        switch (self->facing)
        {
        case 0:
            points.push_back(FarmerContactPoint(box->x1, box->y2 - 1));
            points.push_back(FarmerContactPoint(box->x2 - 1, box->y2 - 1));
            break;
        case 1:
            points.push_back(FarmerContactPoint(box->x1, box->y1));
            points.push_back(FarmerContactPoint(box->x2 - 1, box->y1));
            break;
        case 2:
            points.push_back(FarmerContactPoint(box->x1, box->y1));
            points.push_back(FarmerContactPoint(box->x1, box->y2 - 1));
            break;
        case 3:
            points.push_back(FarmerContactPoint(box->x2 - 1, box->y1));
            points.push_back(FarmerContactPoint(box->x2 - 1, box->y2 - 1));
            break;
        }

        u32 map = self->location_map;
        GameObject * game = self->game_object;
        FarmerUpdateTerrain terrain = (*reinterpret_cast<FarmerUpdateGameVTable const **>(game))->get_terrain(game, map);
        FarmerUpdateTerrain const * view = &terrain;
        for (u32 i = 0; i < points.count; i++)
        {
            FarmerUpdateTerrainInfo const * info = view->Get(points.begin()[i].x >> 3, points.begin()[i].y >> 3);
            if (info != nullptr && (*reinterpret_cast<u32 const *>(info) & 0x1FFFC) != 0)
            {
                (*reinterpret_cast<FarmerUpdateGameVTable const **>(game))->queue_script_event(game,
                    FarmerUpdateScriptEvent(info->interaction_script, 0), 0);
                break;
            }
        }
    }

    if (update->stamina_tick)
    {
        FarmerUpdateGameState * state = static_cast<FarmerUpdateGameState *>(self->game_state);
        ToolStack const & tools = state->farmer.unk_5C;
        if (!tools.IsEmpty() && tools.GetTool().GetId() == 0x4E)
            reinterpret_cast<FarmerUpdateActorVTable const **>(self)[5]->change_stamina(self, 1, 0);
        if (!tools.IsEmpty() && tools.GetTool().GetId() == 0x4F)
            if (func_0800EE2C(static_cast<FarmerUpdateGameState *>(self->game_state)->farmer))
                reinterpret_cast<FarmerUpdateActorVTable const **>(self)[5]->change_stamina(self, 0, -1);
    }
}
