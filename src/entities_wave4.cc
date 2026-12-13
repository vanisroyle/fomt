#include "entity_actor.hh"
#include "barn_animal.hh"
#include "dog.hh"
#include "horse.hh"
#include "chicken.hh"
#include "cow.hh"
#include "sheep.hh"
#include "sprite_animation.hh"

#define ENTITY_CODE(address) SECTION(".text.entities_part1." #address)
// The vtables in asm/vtables.s still refer to these routines by address.
#define ENTITY_CALLBACK(address) asm("EntityCallback_" #address) ENTITY_CODE(address)

struct AnimalBehaviorTimer
{
    u32 time : 16;
    u32 active : 8;
    u32 unused : 8;
};

struct AnimalReactionTimer
{
    u32 time : 16;
    u32 duration : 7;
    u32 repeat : 1;
    u32 unused : 8;
};

struct AnimalBehaviorTimerPair
{
    u32 time;
    u32 unknown;
};

struct DogEntity : AActorEntity
{
    DogEntity();
    u8 sprite_dirty;
    Dog * dog;
    void * unk_38;
    i16 saved_x;
    i16 saved_y;
    bool override_state;
    u8 state;
};

struct HorseEntity : AActorEntity
{
    HorseEntity();
    u8 sprite_dirty;
    Horse * horse;
    i16 saved_x;
    i16 saved_y;
    u8 state;
    bool override_state;
    bool suppress_effect;
};

struct ChickenEntity : AActorEntity
{
    ChickenEntity();
    u8 sprite_dirty;
    Chicken * chicken;
    u8 state;
};

struct SideEntity : AActorEntity
{
    SideEntity();
    u8 sprite_dirty;
};

struct AnimalClock
{
    STRUCT_PAD(0x00, 0x0A);
    GameTime time;
};

struct AnimalServices;
struct AnimalServicesVTable
{
    STRUCT_PAD(0x00, 0x144);
    AnimalClock * (*get_clock)(AnimalServices *);
};

struct AnimalServices
{
    AnimalServicesVTable * vtable;
};

struct AnimalSpriteStorage
{
    u8 bytes[0x8C];
};

struct CowEntity : AActorEntity
{
    CowEntity();
    u32 sound_flags;
    Cow * animal;
    u8 state;
};

struct SheepEntity : AActorEntity
{
    SheepEntity();
    u32 sound_flags;
    Sheep * animal;
    u8 state;
};

EC char const vtable_unk_080E6310[];
EC char const vtable_unk_080E6284[];
EC u32 func_08020018(u32 value);
EC u32 func_0802161C(u32 value);
EC u32 func_08021620(u32 value);
EC u32 func_08022B58(u32 value);
EC u32 func_08022B5C(u32 value);
EC u32 func_080237F0(u32 value);
EC u32 func_08023804(u32 value);
EC u32 func_080244C4(u32 value);
EC u32 func_080244D8(u32 value);
EC UnknownEntityThing * InitializeSideActorSpriteLayers(UnknownEntityThing * self, AActorEntity * actor, u32 layer, u32 animation, u32 priority, u32 palette, u32 flags, bool visible);
EC UnknownEntityThing * HorseEntitySprite_Init(UnknownEntityThing * self, AActorEntity * entity, u32 growth_stage) asm("ChickenEntitySprite_Init");
EC void func_08032384(AEntity * self, u32 effect, u32 argument);
EC void AEntity_PlayAnimationSound(AActorEntity * self, u32 sound);
EC u32 RollEntityMovementRandom(u32 bound);
EC u32 CowEntity_GetAnimationState(CowEntity * self);
EC void CowEntity_SetAnimationState(CowEntity * self, u32 state, u32 facing);
EC u32 SheepEntity_GetAnimationState(SheepEntity * self);
EC void SheepEntity_SetAnimationState(SheepEntity * self, u32 state, u32 facing);
EC void BarnAnimal_SetCallTimer(BarnAnimal * self, AnimalBehaviorTimer const * timer) asm("method_0809B968__10BarnAnimal");

EC void CowEntity_Destroy(CowEntity * self, u32 flags) ENTITY_CALLBACK(08022C60);
EC void CowEntity_Destroy(CowEntity * self, u32 flags)
{
    reinterpret_cast<void const **>(self)[5] = vtable_unk_080E6310;
    self->animal->SetLocation(self->GetLocation());
    self->AEntity::~AEntity();
    if (flags & 1)
        delete reinterpret_cast<u8 *>(self);
}

EC void CowEntity_SetIdleTime(CowEntity * self, u16 time) ENTITY_CALLBACK(08022CB4);
EC void CowEntity_SetIdleTime(CowEntity * self, u16 time)
{
    AnimalBehaviorTimer timer;
    timer.time = time;
    timer.active = 0;
    self->animal->method_0809B940(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
    CowEntity_SetAnimationState(self, CowEntity_GetAnimationState(self), self->facing);
}

EC void CowEntity_StopFollowing(CowEntity * self) ENTITY_CALLBACK(080234F8);
EC void CowEntity_StopFollowing(CowEntity * self)
{
    Cow * animal = self->animal;
    if (animal->unk_28 == 3)
    {
        AnimalBehaviorTimer timer;
        timer.time = 180;
        timer.active = 0;
        animal->method_0809B940(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
        CowEntity_SetAnimationState(self, CowEntity_GetAnimationState(self), self->facing);
    }
}

EC void CowEntity_StartleRepeating(CowEntity * self) ENTITY_CALLBACK(08023708);
EC void CowEntity_StartleRepeating(CowEntity * self)
{
    if (!self->animal->IsPregnant())
    {
        AnimalReactionTimer timer;
        timer.time = RollEntityMovementRandom(120) + 240;
        timer.duration = 60;
        timer.repeat = true;
        timer.unused = 0;
        self->animal->method_0809B94C(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
        CowEntity_SetAnimationState(self, CowEntity_GetAnimationState(self), self->facing);
    }
    self->animal->SubtractAffection(10);
    self->animal->SetUnhappy();
    func_08032384(self, 0, 0);
    AEntity_PlayAnimationSound(self, 162);
}

EC void CowEntity_Call(CowEntity * self, u32 facing, u32 distance) ENTITY_CALLBACK(08023794);
EC void CowEntity_Call(CowEntity * self, u32 facing, u32 distance)
{
    if (!self->animal->IsPregnant() && distance > 59)
    {
        if (self->facing != facing)
            self->SetAnimFacing(facing);
        AnimalBehaviorTimer timer;
        timer.time = 60;
        BarnAnimal_SetCallTimer(self->animal, &timer);
        CowEntity_SetAnimationState(self, CowEntity_GetAnimationState(self), self->facing);
    }
}

EC void SheepEntity_Destroy(SheepEntity * self, u32 flags) ENTITY_CALLBACK(080238F4);
EC void SheepEntity_Destroy(SheepEntity * self, u32 flags)
{
    reinterpret_cast<void const **>(self)[5] = vtable_unk_080E6284;
    self->animal->SetLocation(self->GetLocation());
    self->AEntity::~AEntity();
    if (flags & 1)
        delete reinterpret_cast<u8 *>(self);
}

EC void SheepEntity_SetIdleTime(SheepEntity * self, u16 time) ENTITY_CALLBACK(08023948);
EC void SheepEntity_SetIdleTime(SheepEntity * self, u16 time)
{
    AnimalBehaviorTimer timer;
    timer.time = time;
    timer.active = 0;
    self->animal->method_0809B940(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
    SheepEntity_SetAnimationState(self, SheepEntity_GetAnimationState(self), self->facing);
}

EC void SheepEntity_StopFollowing(SheepEntity * self) ENTITY_CALLBACK(080241AC);
EC void SheepEntity_StopFollowing(SheepEntity * self)
{
    Sheep * animal = self->animal;
    if (animal->unk_28 == 3)
    {
        AnimalBehaviorTimer timer;
        timer.time = 180;
        timer.active = 0;
        animal->method_0809B940(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
        SheepEntity_SetAnimationState(self, SheepEntity_GetAnimationState(self), self->facing);
    }
}

EC void SheepEntity_StartleRepeating(SheepEntity * self) ENTITY_CALLBACK(080243DC);
EC void SheepEntity_StartleRepeating(SheepEntity * self)
{
    if (!self->animal->IsPregnant())
    {
        AnimalReactionTimer timer;
        timer.time = RollEntityMovementRandom(120) + 240;
        timer.duration = 60;
        timer.repeat = true;
        timer.unused = 0;
        self->animal->method_0809B94C(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
        SheepEntity_SetAnimationState(self, SheepEntity_GetAnimationState(self), self->facing);
    }
    self->animal->SubtractAffection(10);
    self->animal->SetUnhappy();
    func_08032384(self, 0, 0);
    AEntity_PlayAnimationSound(self, 164);
}

EC void SheepEntity_Call(SheepEntity * self, u32 facing, u32 distance) ENTITY_CALLBACK(08024468);
EC void SheepEntity_Call(SheepEntity * self, u32 facing, u32 distance)
{
    if (!self->animal->IsPregnant() && distance > 59)
    {
        if (self->facing != facing)
            self->SetAnimFacing(facing);
        AnimalBehaviorTimer timer;
        timer.time = 60;
        BarnAnimal_SetCallTimer(self->animal, &timer);
        SheepEntity_SetAnimationState(self, SheepEntity_GetAnimationState(self), self->facing);
    }
}

static inline void ShowSleepOverlay(UnknownEntityThing * sprite)
{
    SetSpriteAnimatorClip(&sprite->sprite_animator_70, 8);
    sprite->unk_84 = 1;
    sprite->unk_86 = 0;
    sprite->unk_87 = 1;
    u32 mode = 2;
    sprite->unk_8A_0 = mode;
}

EC UnknownEntityThing * DogEntity_CreateSpriteLayers(DogEntity * self) ENTITY_CODE(08021634);
EC UnknownEntityThing * DogEntity_CreateSpriteLayers(DogEntity * self)
{
    u32 const stage = self->dog->GetGrowthStage();
    UnknownEntityThing * const storage = reinterpret_cast<UnknownEntityThing *>(new AnimalSpriteStorage);
    u32 const size = func_0802161C(stage);
    u32 const variant = func_08021620(stage);
    UnknownEntityThing * const sprite = InitializeSideActorSpriteLayers(storage, self, 2, 6, size, variant, 0, false);
    if (self->state == 8)
        ShowSleepOverlay(sprite);
    return sprite;
}

EC UnknownEntityThing * HorseEntity_CreateSpriteLayers(HorseEntity * self) ENTITY_CALLBACK(08022348);
EC UnknownEntityThing * HorseEntity_CreateSpriteLayers(HorseEntity * self)
{
    UnknownEntityThing * const storage = reinterpret_cast<UnknownEntityThing *>(new AnimalSpriteStorage);
    UnknownEntityThing * const sprite = HorseEntitySprite_Init(storage, self, self->horse->GetGrowthStage());
    if (self->state == 4)
        ShowSleepOverlay(sprite);
    return sprite;
}

EC UnknownEntityThing * ChickenEntity_CreateSpriteLayers(ChickenEntity * self) ENTITY_CALLBACK(08022B70);
EC UnknownEntityThing * ChickenEntity_CreateSpriteLayers(ChickenEntity * self)
{
    u32 const stage = self->chicken->GetGrowthStage();
    UnknownEntityThing * const storage = reinterpret_cast<UnknownEntityThing *>(new AnimalSpriteStorage);
    u32 const size = func_08022B58(stage);
    u32 const variant = func_08022B5C(stage);
    UnknownEntityThing * const sprite = InitializeSideActorSpriteLayers(storage, self, 2, 9, size, variant, 0, false);
    u32 const current_stage = self->chicken->GetGrowthStage();
    u32 sleep_state = 0;
    if (current_stage != 0)
        sleep_state = 3;
    if (self->state == sleep_state)
    {
        AnimalServices * const services = reinterpret_cast<AnimalServices *>(self->game_object);
        u32 const hour = services->vtable->get_clock(services)->time.clock_hour;
        if (hour - 6 > 14)
            ShowSleepOverlay(sprite);
    }
    return sprite;
}

EC UnknownEntityThing * CowEntity_CreateSpriteLayers(CowEntity * self) ENTITY_CALLBACK(08023820);
EC UnknownEntityThing * CowEntity_CreateSpriteLayers(CowEntity * self)
{
    u32 const stage = self->animal->GetGrowthStage();
    UnknownEntityThing * const storage = reinterpret_cast<UnknownEntityThing *>(new AnimalSpriteStorage);
    u32 const size = func_080237F0(stage);
    u32 const variant = func_08023804(stage);
    UnknownEntityThing * const sprite = InitializeSideActorSpriteLayers(storage, self, 4, 12, size, variant, 0, false);
    if (self->state == 4)
        ShowSleepOverlay(sprite);
    return sprite;
}

EC UnknownEntityThing * SheepEntity_CreateSpriteLayers(SheepEntity * self) ENTITY_CALLBACK(080244EC);
EC UnknownEntityThing * SheepEntity_CreateSpriteLayers(SheepEntity * self)
{
    u32 const stage = self->animal->GetGrowthStage();
    UnknownEntityThing * const storage = reinterpret_cast<UnknownEntityThing *>(new AnimalSpriteStorage);
    u32 const size = func_080244C4(stage);
    u32 const variant = func_080244D8(stage);
    UnknownEntityThing * const sprite = InitializeSideActorSpriteLayers(storage, self, 4, 11, size, variant, 0, false);
    if (self->state == 4)
        ShowSleepOverlay(sprite);
    return sprite;
}

EC void CowEntity_TalkIfNearby(CowEntity * self, Location const * target) ENTITY_CALLBACK(08023414);
EC void CowEntity_TalkIfNearby(CowEntity * self, Location const * target)
{
    if (target->GetMap() == self->GetMap() && !self->animal->IsPregnant())
    {
        u32 affection = self->animal->GetAffection();
        i32 radius = func_08020018(affection);
        i32 x = self->GetQ16X() >> 16;
        i32 dx = target->GetX() - x;
        i32 y = self->GetQ16Y() >> 16;
        i32 dy = target->GetY() - y;
        if (dx * dx + dy * dy <= radius * radius)
        {
            u32 chance;
            if (self->animal->IsSick())
                chance = 30;
            else
                chance = self->animal->IsUnhappy() ? 70 : 100;
            if (RollEntityMovementRandom(100) < chance)
            {
                AnimalBehaviorTimerPair timer;
                timer.time = u16(480 + affection * 960 / 256);
                self->animal->method_0809B958(reinterpret_cast<UnkBarnAnimal2C_x2 const *>(&timer));
                CowEntity_SetAnimationState(self, CowEntity_GetAnimationState(self), self->facing);
            }
        }
    }
}

EC void SheepEntity_TalkIfNearby(SheepEntity * self, Location const * target) ENTITY_CALLBACK(080240D0);
EC void SheepEntity_TalkIfNearby(SheepEntity * self, Location const * target)
{
    if (target->GetMap() == self->GetMap() && !self->animal->IsPregnant())
    {
        i32 radius = func_08020018(self->animal->GetAffection());
        i32 x = self->GetQ16X() >> 16;
        i32 dx = target->GetX() - x;
        i32 y = self->GetQ16Y() >> 16;
        i32 dy = target->GetY() - y;
        if (dx * dx + dy * dy <= radius * radius)
        {
            u32 chance;
            if (self->animal->IsSick())
                chance = 30;
            else
                chance = self->animal->IsUnhappy() ? 70 : 100;
            if (RollEntityMovementRandom(100) < chance)
            {
                AnimalBehaviorTimerPair timer;
                timer.time = u16(480 + self->animal->GetAffection() * 960 / 256);
                self->animal->method_0809B958(reinterpret_cast<UnkBarnAnimal2C_x2 const *>(&timer));
                SheepEntity_SetAnimationState(self, SheepEntity_GetAnimationState(self), self->facing);
            }
        }
    }
}

EC void SideEntity_Tick(SideEntity * self) ENTITY_CALLBACK(0802459C);
EC void SideEntity_Tick(SideEntity * self)
{
    self->sprite_dirty = 0;
    if (self->unk_24 != 0)
        --self->unk_24;
    else
        self->unk_24 = self->unk_26;
    if (self->unk_10.Get() != nullptr)
        self->unk_10->vfunc_0C();
}
