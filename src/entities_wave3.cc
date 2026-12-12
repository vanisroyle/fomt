#include "entity_actor.hh"
#include "dog.hh"
#include "horse.hh"
#include "chicken.hh"
#include "barn_animal.hh"
#include "cow.hh"
#include "sheep.hh"

#define ENTITY_CODE(address) SECTION(".text.entities_part1." #address)
// The vtables in asm/vtables.s still refer to these routines by address.
#define ENTITY_CALLBACK(address) asm("EntityCallback_" #address) ENTITY_CODE(address)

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

// UnknownEntityThing plus the farm region stored in its last byte.
struct AnimalSideSprite
{
    AEntity const * entity;
    STRUCT_PAD(0x04, 0x8B);
    u8 farm_region;
};

struct FarmerQueryVTable
{
    STRUCT_PAD(0x00, 0xA0);
    bool (*is_riding_horse)(AEntity * self);
};

struct EntityLookupGameVTable
{
    STRUCT_PAD(0x00, 0x40);
    AEntity * (*get_entity)(GameObject * game, u32 id);
};

EC char const vtable_unk_080E64C8[];
EC char const vtable_unk_080E6428[];
EC char const vtable_unk_080E639C[];
EC void * __builtin_new(size_t size);
EC void func_080204CC(DogEntity * self);
EC void ChickenEntity_Update(ChickenEntity * self, void const * context);
EC bool func_08032370(AActorEntity & self);
EC void AdvanceSideEntitySlide(AActorEntity * self, u32 argument);
EC void func_08032384(AEntity * self, u32 effect, u32 argument);
EC void AEntity_PlayAnimationSound(AActorEntity * self, u32 sound);
EC u32 RollEntityMovementRandom(u32 bound);
EC void DogEntity_PlaceCarriedTarget(DogEntity * self);
EC u32 DogEntity_GetAnimationState(DogEntity * self);
EC void DogEntity_SetAnimationState(DogEntity * self, u32 state, u32 facing);
EC u32 HorseEntity_GetAnimationState(HorseEntity * self);
EC void HorseEntity_SetAnimationState(HorseEntity * self, u32 state, u32 facing);
EC u32 ChickenEntity_GetAnimationState(ChickenEntity * self);
EC void ChickenEntity_SetAnimationState(ChickenEntity * self, u32 state, u32 facing);
EC void Horse_SetCallTimer(Horse * self, AnimalBehaviorTimer const * timer) asm("method_0809BC40__5Horse");
EC u32 ClassifySideEntityFarmRegion(u32 map, i32 x, i32 y);
EC void DrawSpriteWorkerLayers(UnknownEntityThing * self, void const * context);

static inline void TickAnimationCounter(AActorEntity * self)
{
    if (self->unk_24 != 0)
        --self->unk_24;
    else
        self->unk_24 = self->unk_26;
    if (self->unk_10.Get() != nullptr)
        self->unk_10->vfunc_0C();
}

// Default animal-entity virtuals shared by the dog, horse, chicken and barn animal vtables.
EC u32 AnimalEntity_DefaultQuery_080202CC(AActorEntity * self) ENTITY_CALLBACK(080202CC);
EC u32 AnimalEntity_DefaultQuery_080202CC(AActorEntity * self) { return 0; }
EC u32 AnimalEntity_DefaultQuery_080202D0(AActorEntity * self) ENTITY_CALLBACK(080202D0);
EC u32 AnimalEntity_DefaultQuery_080202D0(AActorEntity * self) { return 0; }
EC u32 AnimalEntity_DefaultQuery_080202D4(AActorEntity * self) ENTITY_CALLBACK(080202D4);
EC u32 AnimalEntity_DefaultQuery_080202D4(AActorEntity * self) { return 0; }
EC u32 AnimalEntity_DefaultQuery_080202D8(AActorEntity * self) ENTITY_CALLBACK(080202D8);
EC u32 AnimalEntity_DefaultQuery_080202D8(AActorEntity * self) { return 0; }
EC u32 AnimalEntity_DefaultQuery_080202DC(AActorEntity * self) ENTITY_CALLBACK(080202DC);
EC u32 AnimalEntity_DefaultQuery_080202DC(AActorEntity * self) { return 0; }
EC u32 AnimalEntity_DefaultQuery_080202E0(AActorEntity * self) ENTITY_CALLBACK(080202E0);
EC u32 AnimalEntity_DefaultQuery_080202E0(AActorEntity * self) { return 0; }
EC u32 AnimalEntity_DefaultQuery_080202E4(AActorEntity * self) ENTITY_CALLBACK(080202E4);
EC u32 AnimalEntity_DefaultQuery_080202E4(AActorEntity * self) { return 0; }
EC u32 AnimalEntity_DefaultQuery_080202E8(AActorEntity * self) ENTITY_CALLBACK(080202E8);
EC u32 AnimalEntity_DefaultQuery_080202E8(AActorEntity * self) { return 0; }
EC void AnimalEntity_DefaultAction_080202EC(AActorEntity * self) ENTITY_CALLBACK(080202EC);
EC void AnimalEntity_DefaultAction_080202EC(AActorEntity * self) {}
EC void AnimalEntity_DefaultAction_080202F0(AActorEntity * self) ENTITY_CALLBACK(080202F0);
EC void AnimalEntity_DefaultAction_080202F0(AActorEntity * self) {}
EC void AnimalEntity_DefaultAction_080202F4(AActorEntity * self) ENTITY_CALLBACK(080202F4);
EC void AnimalEntity_DefaultAction_080202F4(AActorEntity * self) {}
EC void AnimalEntity_DefaultAction_080202F8(AActorEntity * self) ENTITY_CALLBACK(080202F8);
EC void AnimalEntity_DefaultAction_080202F8(AActorEntity * self) {}
EC u32 AnimalEntity_DefaultKind_080202FC(AActorEntity * self) ENTITY_CALLBACK(080202FC);
EC u32 AnimalEntity_DefaultKind_080202FC(AActorEntity * self) { return 5; }
EC u32 AnimalEntity_DefaultKind_08020300(AActorEntity * self) ENTITY_CALLBACK(08020300);
EC u32 AnimalEntity_DefaultKind_08020300(AActorEntity * self) { return 5; }
EC void AnimalEntity_DefaultAction_08020304(AActorEntity * self) ENTITY_CALLBACK(08020304);
EC void AnimalEntity_DefaultAction_08020304(AActorEntity * self) {}
EC void AnimalEntity_DefaultAction_08020308(AActorEntity * self) ENTITY_CALLBACK(08020308);
EC void AnimalEntity_DefaultAction_08020308(AActorEntity * self) {}
EC void AnimalEntity_DefaultAction_0802030C(AActorEntity * self) ENTITY_CALLBACK(0802030C);
EC void AnimalEntity_DefaultAction_0802030C(AActorEntity * self) {}

EC void DogEntity_Destroy(DogEntity * self, u32 flags) ENTITY_CALLBACK(080203A4);
EC void DogEntity_Destroy(DogEntity * self, u32 flags)
{
    reinterpret_cast<void const **>(self)[5] = vtable_unk_080E64C8;
    if (self->override_state)
    {
        self->x_q16 = self->saved_x << 16;
        self->y_q16 = self->saved_y << 16;
    }
    self->dog->SetLocation(self->GetLocation());
    self->AEntity::~AEntity();
    if (flags & 1)
        delete reinterpret_cast<u8 *>(self);
}

EC void DogEntity_Tick(DogEntity * self) ENTITY_CALLBACK(08020474);
EC void DogEntity_Tick(DogEntity * self)
{
    func_080204CC(self);
    self->sprite_dirty = 0;
    TickAnimationCounter(self);
}

EC void DogEntity_TickSliding(DogEntity * self, u32 argument) ENTITY_CALLBACK(080204A8);
EC void DogEntity_TickSliding(DogEntity * self, u32 argument)
{
    if (func_08032370(*self))
        func_080204CC(self);
    AdvanceSideEntitySlide(self, argument);
}

EC void DogEntity_Startle(DogEntity * self) ENTITY_CALLBACK(080213B0);
EC void DogEntity_Startle(DogEntity * self)
{
    if (!self->override_state)
    {
        if (self->dog->unk_20 == 5)
            DogEntity_PlaceCarriedTarget(self);
        AnimalReactionTimer timer;
        timer.time = RollEntityMovementRandom(120) + 240;
        timer.duration = 60;
        timer.repeat = 0;
        timer.unused = 0;
        self->dog->method_0809BB64(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
        DogEntity_SetAnimationState(self, DogEntity_GetAnimationState(self), self->facing);
        self->dog->SubtractAffection(10);
        func_08032384(self, 2, 0);
        AEntity_PlayAnimationSound(self, 170);
    }
}

EC void HorseEntity_Destroy(HorseEntity * self, u32 flags) ENTITY_CALLBACK(0802173C);
EC void HorseEntity_Destroy(HorseEntity * self, u32 flags)
{
    reinterpret_cast<void const **>(self)[5] = vtable_unk_080E6428;
    if (self->override_state)
    {
        self->x_q16 = self->saved_x << 16;
        self->y_q16 = self->saved_y << 16;
    }
    self->horse->SetLocation(self->GetLocation());
    self->AEntity::~AEntity();
    if (flags & 1)
        delete reinterpret_cast<u8 *>(self);
}

EC void HorseEntity_SetIdleTime(HorseEntity * self, u16 time) ENTITY_CALLBACK(080217A8);
EC void HorseEntity_SetIdleTime(HorseEntity * self, u16 time)
{
    AnimalBehaviorTimer timer;
    timer.time = time;
    timer.active = 0;
    self->horse->method_0809BC24(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
    HorseEntity_SetAnimationState(self, HorseEntity_GetAnimationState(self), self->facing);
}

EC void HorseEntity_TickSliding(HorseEntity * self, u32 argument) ENTITY_CALLBACK(08021EA8);
EC void HorseEntity_TickSliding(HorseEntity * self, u32 argument)
{
    if (self->suppress_effect)
    {
        GameObject * game = self->game_object;
        AEntity * farmer = (*reinterpret_cast<EntityLookupGameVTable const **>(game))->get_entity(game, 0);
        if (reinterpret_cast<FarmerQueryVTable const **>(farmer)[5]->is_riding_horse(farmer))
            return;
    }
    AdvanceSideEntitySlide(self, argument);
}

EC void HorseEntity_StopFollowing(HorseEntity * self) ENTITY_CALLBACK(08022100);
EC void HorseEntity_StopFollowing(HorseEntity * self)
{
    Horse * horse = self->horse;
    if (horse->unk_20 == 2)
    {
        AnimalBehaviorTimer timer;
        timer.time = 180;
        timer.active = 0;
        horse->method_0809BC24(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
        if (!self->override_state)
            HorseEntity_SetAnimationState(self, HorseEntity_GetAnimationState(self), self->facing);
    }
}

EC bool HorseEntity_CanBeBrushed(HorseEntity * self) ENTITY_CALLBACK(08022154);
EC bool HorseEntity_CanBeBrushed(HorseEntity * self)
{
    return !self->horse->HasBeenBrushedToday();
}

EC void HorseEntity_Brush(HorseEntity * self) ENTITY_CALLBACK(08022164);
EC void HorseEntity_Brush(HorseEntity * self)
{
    if (!self->horse->HasBeenBrushedToday())
    {
        self->horse->AddAffection(1);
        self->horse->SetBrushed();
    }
    func_08032384(self, 1, 0);
    AEntity_PlayAnimationSound(self, 167);
}

EC void HorseEntity_Call(HorseEntity * self, u32 facing, u32 distance) ENTITY_CALLBACK(0802219C);
EC void HorseEntity_Call(HorseEntity * self, u32 facing, u32 distance)
{
    if (distance > 59)
    {
        if (self->facing != facing)
            self->SetAnimFacing(facing);
        AnimalBehaviorTimer timer;
        timer.time = 60;
        Horse_SetCallTimer(self->horse, &timer);
        if (!self->override_state)
            HorseEntity_SetAnimationState(self, HorseEntity_GetAnimationState(self), self->facing);
    }
}

EC void AnimalSideSprite_Draw(AnimalSideSprite * self, void const * context) ENTITY_CALLBACK(080222F4);
EC void AnimalSideSprite_Draw(AnimalSideSprite * self, void const * context)
{
    AEntity const * entity = self->entity;
    self->farm_region = ClassifySideEntityFarmRegion(entity->location_map, entity->x_q16 >> 16, entity->y_q16 >> 16);
    DrawSpriteWorkerLayers(reinterpret_cast<UnknownEntityThing *>(self), context);
}

EC void ChickenEntity_Destroy(ChickenEntity * self, u32 flags) ENTITY_CALLBACK(080223F0);
EC void ChickenEntity_Destroy(ChickenEntity * self, u32 flags)
{
    reinterpret_cast<void const **>(self)[5] = vtable_unk_080E639C;
    self->chicken->SetLocation(self->GetLocation());
    self->AEntity::~AEntity();
    if (flags & 1)
        delete reinterpret_cast<u8 *>(self);
}

EC void ChickenEntity_SetIdleTime(ChickenEntity * self, u16 time) ENTITY_CALLBACK(08022444);
EC void ChickenEntity_SetIdleTime(ChickenEntity * self, u16 time)
{
    AnimalBehaviorTimer timer;
    timer.time = time;
    timer.active = 0;
    self->chicken->method_0809BD20(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
    ChickenEntity_SetAnimationState(self, ChickenEntity_GetAnimationState(self), self->facing);
}

EC void ChickenEntity_Tick(ChickenEntity * self, void const * context) ENTITY_CALLBACK(08022488);
EC void ChickenEntity_Tick(ChickenEntity * self, void const * context)
{
    ChickenEntity_Update(self, context);
    self->sprite_dirty = 0;
    TickAnimationCounter(self);
}

EC void ChickenEntity_TickSliding(ChickenEntity * self, u32 argument) ENTITY_CALLBACK(080224BC);
EC void ChickenEntity_TickSliding(ChickenEntity * self, u32 argument)
{
    if (func_08032370(*self))
        ChickenEntity_Update(self, reinterpret_cast<void const *>(argument));
    AdvanceSideEntitySlide(self, argument);
}

EC bool ChickenEntity_CanBeCarried(ChickenEntity * self) ENTITY_CALLBACK(080229B8);
EC bool ChickenEntity_CanBeCarried(ChickenEntity * self)
{
    return true;
}

EC bool ChickenEntity_IsSick(ChickenEntity * self) ENTITY_CALLBACK(080229BC);
EC bool ChickenEntity_IsSick(ChickenEntity * self)
{
    return self->chicken->IsSick();
}

EC bool ChickenEntity_CanLayEgg(ChickenEntity * self) ENTITY_CALLBACK(080229C8);
EC bool ChickenEntity_CanLayEgg(ChickenEntity * self)
{
    bool result = false;
    if (self->location_map == 2 && !self->chicken->IsSick() && !self->chicken->IsUnhappy())
        result = true;
    return result;
}

static inline void StartleChicken(ChickenEntity * self, AnimalReactionTimer const & timer)
{
    self->chicken->method_0809BD2C(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
    ChickenEntity_SetAnimationState(self, ChickenEntity_GetAnimationState(self), self->facing);
    self->chicken->SubtractAffection(10);
    self->chicken->SetUnhappy();
    func_08032384(self, 2, 0);
    AEntity_PlayAnimationSound(self, self->chicken->GetGrowthStage() == 1 ? 166 : 165);
}

EC void ChickenEntity_Startle(ChickenEntity * self) ENTITY_CALLBACK(080229F8);
EC void ChickenEntity_Startle(ChickenEntity * self)
{
    AnimalReactionTimer timer;
    timer.time = RollEntityMovementRandom(120) + 240;
    timer.duration = 60;
    timer.repeat = false;
    timer.unused = 0;
    StartleChicken(self, timer);
}

EC void ChickenEntity_Cure(ChickenEntity * self) ENTITY_CALLBACK(08022A88);
EC void ChickenEntity_Cure(ChickenEntity * self)
{
    self->chicken->ResetSick();
    if (self->chicken->IsUnhappy())
        self->chicken->ResetUnhappy();
}

EC void ChickenEntity_StartleRepeating(ChickenEntity * self) ENTITY_CALLBACK(08022AAC);
EC void ChickenEntity_StartleRepeating(ChickenEntity * self)
{
    AnimalReactionTimer timer;
    timer.time = RollEntityMovementRandom(120) + 240;
    timer.duration = 60;
    timer.repeat = true;
    timer.unused = 0;
    StartleChicken(self, timer);
}

EC Box ChickenEntity_GetCollisionBox(ChickenEntity const * self) ENTITY_CALLBACK(08022B38);
EC Box ChickenEntity_GetCollisionBox(ChickenEntity const * self)
{
    i32 const x = self->x_q16 >> 16;
    i32 const y = self->y_q16 >> 16;
    return Box(x, y, 14, 9);
}

struct CowEntity : AActorEntity
{
    CowEntity();
    u32 sound_flags;
    Cow * animal;
    u8 state;
};

EC u32 CowEntity_GetAnimationState(CowEntity * self);
EC void CowEntity_SetAnimationState(CowEntity * self, u32 state, u32 facing);

EC bool CowEntity_CanBeCarried(CowEntity * self) ENTITY_CALLBACK(08023544);
EC bool CowEntity_CanBeCarried(CowEntity * self)
{
    return true;
}

EC bool CowEntity_CanBeMadePregnant(CowEntity * self) ENTITY_CALLBACK(08023548);
EC bool CowEntity_CanBeMadePregnant(CowEntity * self)
{
    bool result = false;
    if (!self->animal->IsPregnant())
        result = -(i32)self->animal->CanBeMadePregnant() < 0;
    return result;
}

EC bool CowEntity_CanBeBrushed(CowEntity * self) ENTITY_CALLBACK(08023570);
EC bool CowEntity_CanBeBrushed(CowEntity * self)
{
    return !self->animal->HasBeenBrushedToday();
}

EC bool CowEntity_CanBeMilked(CowEntity * self) ENTITY_CALLBACK(08023580);
EC bool CowEntity_CanBeMilked(CowEntity * self)
{
    return self->animal->CanBeMilked();
}

EC bool CowEntity_IsSick(CowEntity * self) ENTITY_CALLBACK(0802358C);
EC bool CowEntity_IsSick(CowEntity * self)
{
    return self->animal->IsSick();
}

EC bool CowEntity_IsHealthyOutdoors(CowEntity * self) ENTITY_CALLBACK(08023598);
EC bool CowEntity_IsHealthyOutdoors(CowEntity * self)
{
    bool result = false;
    if (self->location_map == 2 && !self->animal->IsSick() && !self->animal->IsUnhappy())
        result = true;
    return result;
}

EC void CowEntity_Startle(CowEntity * self) ENTITY_CALLBACK(080235C8);
EC void CowEntity_Startle(CowEntity * self)
{
    if (!self->animal->IsPregnant())
    {
        AnimalReactionTimer timer;
        timer.time = RollEntityMovementRandom(120) + 240;
        timer.duration = 60;
        timer.repeat = false;
        timer.unused = 0;
        self->animal->method_0809B94C(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
        CowEntity_SetAnimationState(self, CowEntity_GetAnimationState(self), self->facing);
    }
    self->animal->SubtractAffection(10);
    self->animal->SetUnhappy();
    func_08032384(self, 0, 0);
    AEntity_PlayAnimationSound(self, 162);
}

EC void CowEntity_StartPregnancy(CowEntity * self) ENTITY_CALLBACK(08023658);
EC void CowEntity_StartPregnancy(CowEntity * self)
{
    self->animal->StartPregnancy();
}

EC void CowEntity_Brush(CowEntity * self) ENTITY_CALLBACK(08023664);
EC void CowEntity_Brush(CowEntity * self)
{
    if (!self->animal->HasBeenBrushedToday())
    {
        self->animal->AddAffection(1);
        self->animal->SetBrushed();
    }
    if (self->animal->IsUnhappy() && RollEntityMovementRandom(100) < 30)
        self->animal->ResetUnhappy();
    if (!self->animal->IsSick())
    {
        func_08032384(self, 1, 0);
        AEntity_PlayAnimationSound(self, 161);
    }
}

EC Livestock::ProductRank CowEntity_CollectProduct(CowEntity * self) ENTITY_CALLBACK(080236C4);
EC Livestock::ProductRank CowEntity_CollectProduct(CowEntity * self)
{
    func_08032384(self, 1, 0);
    AEntity_PlayAnimationSound(self, 161);
    return self->animal->ConsumeProduct();
}

EC void CowEntity_Cure(CowEntity * self) ENTITY_CALLBACK(080236E4);
EC void CowEntity_Cure(CowEntity * self)
{
    self->animal->ResetSick();
    if (self->animal->IsUnhappy())
        self->animal->ResetUnhappy();
}

struct SheepEntity : AActorEntity
{
    SheepEntity();
    u32 sound_flags;
    Sheep * animal;
    u8 state;
};

EC u32 SheepEntity_GetAnimationState(SheepEntity * self);
EC void SheepEntity_SetAnimationState(SheepEntity * self, u32 state, u32 facing);
EC u32 SheepEntity_GetStateAnimation(SheepEntity * self, u32 state);

EC bool SheepEntity_CanBeCarried(SheepEntity * self) ENTITY_CALLBACK(080241F8);
EC bool SheepEntity_CanBeCarried(SheepEntity * self)
{
    return true;
}

EC bool SheepEntity_CanBeMadePregnant(SheepEntity * self) ENTITY_CALLBACK(080241FC);
EC bool SheepEntity_CanBeMadePregnant(SheepEntity * self)
{
    bool result = false;
    if (!self->animal->IsPregnant())
        result = -(i32)self->animal->CanBeMadePregnant() < 0;
    return result;
}

EC bool SheepEntity_CanBeBrushed(SheepEntity * self) ENTITY_CALLBACK(08024224);
EC bool SheepEntity_CanBeBrushed(SheepEntity * self)
{
    return !self->animal->HasBeenBrushedToday();
}

EC bool SheepEntity_CanBeSheared(SheepEntity * self) ENTITY_CALLBACK(08024234);
EC bool SheepEntity_CanBeSheared(SheepEntity * self)
{
    return self->animal->CanBeSheared();
}

EC bool SheepEntity_IsSick(SheepEntity * self) ENTITY_CALLBACK(08024240);
EC bool SheepEntity_IsSick(SheepEntity * self)
{
    return self->animal->IsSick();
}

EC bool SheepEntity_IsHealthyOutdoors(SheepEntity * self) ENTITY_CALLBACK(0802424C);
EC bool SheepEntity_IsHealthyOutdoors(SheepEntity * self)
{
    bool result = false;
    if (self->location_map == 2 && !self->animal->IsSick() && !self->animal->IsUnhappy())
        result = true;
    return result;
}

EC void SheepEntity_Startle(SheepEntity * self) ENTITY_CALLBACK(0802427C);
EC void SheepEntity_Startle(SheepEntity * self)
{
    if (!self->animal->IsPregnant())
    {
        AnimalReactionTimer timer;
        timer.time = RollEntityMovementRandom(120) + 240;
        timer.duration = 60;
        timer.repeat = false;
        timer.unused = 0;
        self->animal->method_0809B94C(reinterpret_cast<UnkBarnAnimal2C const *>(&timer));
        SheepEntity_SetAnimationState(self, SheepEntity_GetAnimationState(self), self->facing);
    }
    self->animal->SubtractAffection(10);
    self->animal->SetUnhappy();
    func_08032384(self, 0, 0);
    AEntity_PlayAnimationSound(self, 164);
}

EC void SheepEntity_StartPregnancy(SheepEntity * self) ENTITY_CALLBACK(0802430C);
EC void SheepEntity_StartPregnancy(SheepEntity * self)
{
    self->animal->StartPregnancy();
}

EC void SheepEntity_Brush(SheepEntity * self) ENTITY_CALLBACK(08024318);
EC void SheepEntity_Brush(SheepEntity * self)
{
    if (!self->animal->HasBeenBrushedToday())
    {
        self->animal->AddAffection(1);
        self->animal->SetBrushed();
    }
    if (self->animal->IsUnhappy() && RollEntityMovementRandom(100) < 30)
        self->animal->ResetUnhappy();
    if (!self->animal->IsSick())
    {
        func_08032384(self, 1, 0);
        AEntity_PlayAnimationSound(self, 163);
    }
}

EC Livestock::ProductRank SheepEntity_CollectProduct(SheepEntity * self) ENTITY_CALLBACK(08024378);
EC Livestock::ProductRank SheepEntity_CollectProduct(SheepEntity * self)
{
    func_08032384(self, 1, 0);
    AEntity_PlayAnimationSound(self, 163);
    Livestock::ProductRank const rank = self->animal->ConsumeProduct();
    u32 const anim = SheepEntity_GetStateAnimation(self, self->state);
    if (self->anim_id != anim)
        self->SetAnim(anim);
    return rank;
}

EC void SheepEntity_Cure(SheepEntity * self) ENTITY_CALLBACK(080243B8);
EC void SheepEntity_Cure(SheepEntity * self)
{
    self->animal->ResetSick();
    if (self->animal->IsUnhappy())
        self->animal->ResetUnhappy();
}
