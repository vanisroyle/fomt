#include "entity_actor.hh"
#include "unknown_types.hh"
#include <stdlib.h>

struct ActivityMotion
{
    u32 facing;
    i16 x;
    i16 y;
    i32 fixedX;
    i32 fixedY;
    i16 timer;
    i8 phase;
};

struct NpcActivitySprite
{
    void * game;
    u16 animation;
    STRUCT_PAD(0x06, 0x30);
    u8 animator[0x14];
    u8 redraw;
    u8 reserved45;
    u8 frame;
    u8 newAnimation;
    STRUCT_PAD(0x48, 0x4C);
    void const * methods;
    ActivityMotion motion;
};

struct SwayingActivitySprite : NpcActivitySprite
{
    u16 angle;
    u16 angleStep;
    i32 height;
};

EC u32 RollEntityMovementRandom(u32);
EC i16 GetSideEntitySine(void *, u32);
EC i16 GetSideEntityCosine(void *, u32);
EC void SetActivityAnimation(void *, u32) asm("func_0805E860");
EC u32 GetActivityAnimationFlags(void *) asm("func_0805E8F0");

static inline void SetSpriteAnimation(NpcActivitySprite * sprite, u32 animation)
{
    if (sprite->animation == animation)
        return;
    SetActivityAnimation(sprite->animator, animation);
    sprite->redraw = 1;
    sprite->frame = 0;
    sprite->newAnimation = 1;
    sprite->animation = animation;
}

static inline void UpdateAnimationRedraw(NpcActivitySprite * sprite)
{
    if (!sprite->newAnimation)
    {
        if (i32(GetActivityAnimationFlags(sprite->animator) << 30) < 0)
            sprite->redraw = 1;
    }
    else
        sprite->newAnimation = 0;
}

EC void UpdateSwayingActivitySprite(SwayingActivitySprite *)
    asm("func_080DDC78") SECTION(".text.linkonce.after_npc_wrappers.080DDC78");

EC void UpdateSwayingActivitySprite(SwayingActivitySprite * sprite)
{
    enum { StartMotion, Sway, Rest };
    switch (sprite->motion.phase)
    {
    case StartMotion:
    {
        i32 phase;
        phase = sprite->motion.phase = ((rand() >> 8) & 1) + 1;
        if (phase == Sway)
        {
            sprite->motion.timer = (RollEntityMovementRandom(4) << 8) + 0x100;
            sprite->angle = ((rand() >> 8) & phase) << 11;
        }
        else
            sprite->motion.timer = RollEntityMovementRandom(2) * 60 + 180;
        sprite->angleStep = RollEntityMovementRandom(2) * 4 + 12;
        break;
    }
    case Sway:
    {
        if ((sprite->angle & 0xFF0) == 0)
            SetSpriteAnimation(sprite, 0x205);
        else if ((sprite->angle & 0xFF0) == 0x800)
            SetSpriteAnimation(sprite, 0x204);

        i32 index = i16(sprite->angle) >> 4;
        u32 mask = 0xFF;
        i32 sine = GetSideEntitySine(sprite, index & mask);
        i32 cosine = GetSideEntityCosine(sprite, ((i16(sprite->angle) >> 4) * 2) & mask);
        sprite->angle += sprite->angleStep;
        sprite->motion.fixedX += sine * 64;
        sprite->motion.fixedY += cosine * 64;
        sprite->motion.x = sprite->motion.fixedX >> 16;
        sprite->motion.y = sprite->motion.fixedY >> 16;
        if (sprite->height <= 0x7FFFF)
            sprite->height += 0x2000;
        break;
    }
    case Rest:
        if (sprite->height > 0)
            sprite->height -= 0x2000;
        break;
    }
    if (--sprite->motion.timer < 0)
        sprite->motion.phase = StartMotion;
    UpdateAnimationRedraw(sprite);
}

struct G1NpcSchedule;
struct Farmer;

struct ScriptActorCollection
{
    virtual ~ScriptActorCollection();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual u32 vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual i32 vfunc_2C(u32 map_id);
    virtual i32 vfunc_30(u32 map_id);
    virtual UnkMap GetMap(u32 map_id);
    virtual void vfunc_38();
    virtual void vfunc_3C();
    virtual AEntity * FindActor(i32 id);
};

struct ScriptActorRuntime
{
    STRUCT_PAD(0x00, 0x8C);
    u8 * saveData;
    STRUCT_PAD(0x90, 0xA8);
    ScriptActorCollection * actors;
};

EC void AdvanceNpcScheduleDailyCounter(G1NpcSchedule *);
EC bool RecordHighestMineFloor(Farmer &, u32) asm("func_0800EECC");

EC void MoveScriptActorAndUpdateFarmState(ScriptActorRuntime *, i32, u32, i32, i32, u32)
    asm("func_080D7F9C") SECTION(".text.linkonce.before_npc_wrappers.080D7F9C");

EC void MoveScriptActorAndUpdateFarmState(ScriptActorRuntime * runtime, i32 actorId, u32 mapArgument, i32 x, i32 y, u32 facing)
{
    u32 map = mapArgument;
    if (actorId <= 0x49)
    {
        AActorEntity * actor = static_cast<AActorEntity *>(runtime->actors->FindActor(actorId));
        if (actor)
        {
            actor->SetLocation(ActorLocation(Location(map, x, y), facing));
            actor->vfunc_20();
        }
    }
    else
    {
        AEntity * actor = runtime->actors->FindActor(actorId);
        if (actor)
        {
            actor->SetLocation(Location(map, x, y));
            actor->vfunc_20();
        }
    }

    if (actorId == 0)
    {
        if (map == 0x19)
            AdvanceNpcScheduleDailyCounter(reinterpret_cast<G1NpcSchedule *>(runtime->saveData + 0x1CD4));
        i32 mineFloor = 0;
        if (map - 0x35 <= 0xFE)
            mineFloor = map - 0x34;
        else if (map - 0x135 <= 0xFE)
            mineFloor = map - 0x134;
        if (mineFloor > 0)
            RecordHighestMineFloor(*reinterpret_cast<Farmer *>(runtime->saveData + 0x1BD8), mineFloor);
    }
}
