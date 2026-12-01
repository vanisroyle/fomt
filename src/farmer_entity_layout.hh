#ifndef FARMER_ENTITY_LAYOUT_HH
#define FARMER_ENTITY_LAYOUT_HH

#include "entity_actor.hh"
#include "farmer.hh"

struct ThrownItemMotion
{
    bool active;
    u8 display_mode;
    STRUCT_PAD(0x02, 0x04);
    i32 x_speed;
    i32 y_speed;
    i32 x_velocity;
    i32 y_velocity;
    i32 z_speed;
    i32 z_velocity;

    void Init()
    {
        active = false;
        display_mode = 0;
        x_speed = 0;
        y_speed = 0;
        x_velocity = 0;
        y_velocity = 0;
        z_speed = 0;
        z_velocity = 0;
    }

    bool IsActive() const { return active == true; }

    void Launch(i32 x, i32 y, i32 z)
    {
        x_speed = x;
        y_speed = y;
        z_speed = z;
    }
};

EC char const gUnk_080F0E80[];
EC void __12RucksackItem(RucksackItem * self);

struct FarmerHeldItemAnimation
{
    void const * data;
    u16 frame;
    STRUCT_PAD(0x06, 0x08);
    RucksackItem item;
    bool unk_0C;
    bool unk_0D;
    STRUCT_PAD(0x0E, 0x10);
    i32 remaining;
    bool unk_14;
    STRUCT_PAD(0x15, 0x18);

    void Init()
    {
        data = gUnk_080F0E80;
        frame = 0;
        __12RucksackItem(&item);
        unk_0C = false;
        unk_0D = false;
        remaining = 59;
        unk_14 = false;
    }

    bool HasResult() const
    {
        return unk_0C || !item.IsEmpty();
    }
};

union FarmerToolEffect
{
    struct
    {
        void const * pattern;
        u8 progress;
        u8 limit;
        u8 unk_06;
        u8 power;
    } area;

    struct
    {
        u8 row;
        u8 last_row;
        u8 columns[5];
        STRUCT_PAD(0x07, 0x08);
        u16 bonus;
        bool special;
        STRUCT_PAD(0x0B, 0x0C);
    } swing;
};

struct FarmerEntity : AActorEntity
{
    FarmerEntity();
    u32 sound_flags;
    void * game_state;
    Farmer * farmer;
    u8 state;
    u8 unk_3D;
    u8 motion;
    u8 tool_state;
    u8 tool_level;
    u8 tool_charge_limit;
    u8 tool_charge_ticks;
    u8 unk_43;
    u16 unk_44;
    STRUCT_PAD(0x46, 0x48);
    FarmerToolEffect tool_effect;
    u16 fishing_timer;
    STRUCT_PAD(0x56, 0x58);
    u16 fishing_bite_wait;
    u16 fishing_hook_window;
    i32 fishing_region;
    FarmerHeldItemAnimation held_anim;
    bool unk_78;
    u8 pet_interaction_flags;
    bool tool_action_finished;
    u8 unk_7B;
    u16 icon;
    u16 unk_7E;
    i32 unk_80;
    i32 unk_84;
    ThrownItemMotion thrown_item;
    bool item_animation_override;
    u8 unk_A5;
    u16 unk_A6;
    i32 last_discarded_item_kind;
    i32 last_discarded_item_id;
    bool last_discard_special;
    u8 target_cow_slot;
    u8 interaction_target_slot;
    bool unk_B3;
    bool unk_B4;
    STRUCT_PAD(0xB5, 0xB8);
    i32 ride_x_speed;
    i32 ride_y_speed;
    bool consume_animation_active;
    bool idle_this_frame;
    bool update_paused;
    u8 exhaustion_state;
    bool unk_C4;
    u8 input_block_frames;
};

#endif
