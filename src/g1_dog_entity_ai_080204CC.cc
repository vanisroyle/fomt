#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_entities_part1.s.
//
// func_080204CC is the dog entity's behavior state machine - the fetch
// and play AI. The entity object carries the dog actor at obj+0x34 and
// the behavior state in the halfword at obj+4 of the actor; obj+0x40
// holds the launch/carry flag byte.
//
// Shared setup (before the state dispatch): fetch the dog's growth
// stage, read the entity position through the actor vtable, build the
// collision probe rectangle (+-0x21 x, +-0x20 y around the entity,
// widened by 0x10 for adult dogs in the horizontal/vertical centers),
// constrain movement against the map rectangle, then run the probing
// sequence: collision probes in all four directions pick the movement
// animation, and a launched sprite (the thrown ball or stick) gets its
// animation selected while airborne.
//
// States (obj+0x24 halfword of the actor):
//   0 idle/wander: probe collisions in the movement direction; when
//     the animation finishes, adults roll weighted random movement
//     twice, rotate facing and restart the animation.
//   1 approach: face toward the target point, walk animation, random
//     movement roll.
//   2 avoid: face away from the target point, walk animation, random
//     roll; on arrival runs func_080323C8.
//   3 chase: face toward the target, random rolls and the fetch
//     interest check method_0809BB80; barks on transition.
//   4 grab: plays the pick-up sound, scales timing by affection
//     (method_0809BB8C), launches the carried sprite movement.
//   5 carry/return: face toward the owner point, carried sprite
//     animation selection, then DogEntity_PlaceCarriedTarget.
//   6 play/pet interaction: pet adequacy roll (GetAdequacy__C3Pet),
//     affection responses method_0809BB48, animation state changes and
//     the final bounded movement application.
//
// The transcription keeps every game operation in original order per
// state; the interleaved movement arithmetic, countdown timers and
// vtable-indirect position queries are compressed into the documented
// helpers.

EC u32 GetGrowthStage__C3Dog(void *);
EC u32 GetAffection__C6Animal(void *);
EC u32 GetAdequacy__C3Pet(void *);
EC u32 AEntity_IsAnimationFinished(void *);
EC void AEntity_PlayAnimationSound(void *, u32);
EC u32 DogEntity_GetAnimationState(void *);
EC void DogEntity_SetAnimationState(void *, u32);
EC void DogEntity_PlaceCarriedTarget(void *);
EC void ProbeEntityCollisionLeft(void *);
EC void ProbeEntityCollisionRight(void *);
EC void ProbeEntityCollisionUp(void *);
EC void ProbeEntityCollisionDown(void *);
EC void ConstrainEntityMovementAgainstRectangle(void *, void *);
EC void ChooseEntityFacingTowardPoint(void *, u32, u32);
EC void ChooseEntityFacingAwayFromPoint(void *, u32, u32);
EC void ChooseWeightedEntityMovement(void *, u32);
EC void RotateEntityMovementFacing(void *, u32);
EC u32 RollEntityMovementRandom(void *, u32);
EC void SelectLaunchedSpriteAnimation(void *, u32);
EC void StartLaunchedSpriteMovement(void *, u32);
EC void method_0809BB80__3DogPC15UnkBarnAnimal2C(void *, void const *);
EC void method_0809BB8C__3DogPC18UnkBarnAnimal2C_x2(void *, void const *, void const *);
EC void method_0809BB48__3DogPC15UnkBarnAnimal2C(void *, void const *);
EC void method_0809BB9C__3DogPC15UnkBarnAnimal2C(void *, void const *);
EC void func_080323C8(void *);
EC void AActorEntity_ApplyBoundedMovement(void *);

namespace {

// Compressed movement-machinery helpers: the original interleaves the
// countdown timer at obj+0x24, the per-axis collision probe results and
// vtable position queries around every operation.
inline bool DogBehaviorCountdownExpired(void * actorObject)
{
    u8 * actor = static_cast<u8 *>(actorObject);
    u32 remaining = *reinterpret_cast<u16 *>(actor + 0x24);
    if (remaining != 0)
    {
        *reinterpret_cast<u16 *>(actor + 0x24) = remaining - 1;
        return false;
    }
    return true;
}

inline void DogProbeMovementCollisions(void * entity, void * probe, i32 vx, i32 vy)
{
    if (vx < 0)
    {
        ProbeEntityCollisionLeft(probe);
    }
    else if (vx > 0)
    {
        ProbeEntityCollisionRight(probe);
    }
    if (vy < 0)
    {
        ProbeEntityCollisionUp(probe);
    }
    else if (vy > 0)
    {
        ProbeEntityCollisionDown(probe);
    }
}

} // namespace

EC void SECTION(".text.entities_part1.g1_080204CC") func_080204CC(void * object)
{
    u8 * self = static_cast<u8 *>(object);
    void * entity = *reinterpret_cast<void **>(self);
    void * actor = *reinterpret_cast<void **>(self + 0x34);
    u32 growthStage = GetGrowthStage__C3Dog(actor);
    u32 state = *reinterpret_cast<u16 *>(self + 4);
    u8 * launchFlag = self + 0x40;

    // Shared setup: entity position query, collision rectangle centered
    // on the entity (widened 0x10 for growth stage 1 inside the central
    // band), movement constrained against the map rectangle, then the
    // four-direction probe sequence choosing the travel animation.
    u8 probeRectangle[0x30] = {0};
    *reinterpret_cast<i32 *>(probeRectangle + 0x0) = 0x21;
    *reinterpret_cast<i32 *>(probeRectangle + 0x4) = -0x21;
    *reinterpret_cast<i32 *>(probeRectangle + 0x8) = -0x21;
    *reinterpret_cast<i32 *>(probeRectangle + 0xc) = 0x21;
    *reinterpret_cast<i32 *>(probeRectangle + 0x28) = 0x20;
    ConstrainEntityMovementAgainstRectangle(entity, probeRectangle);
    ConstrainEntityMovementAgainstRectangle(entity, probeRectangle);

    if (*launchFlag == 0)
    {
        DogProbeMovementCollisions(entity, probeRectangle, *reinterpret_cast<i32 *>(self + 0x18), *reinterpret_cast<i32 *>(self + 0x1c));
        DogEntity_SetAnimationState(actor, DogEntity_GetAnimationState(actor));
    }
    else
    {
        SelectLaunchedSpriteAnimation(entity, state);
    }

    switch (state)
    {
    case 0: {
        // Idle/wander: blocked probes restart the countdown immediately;
        // when the animation finishes, adults choose weighted random
        // movement twice, rotate their facing and walk again.
        if (!DogBehaviorCountdownExpired(actor))
        {
            break;
        }
        if (*launchFlag == 0 && AEntity_IsAnimationFinished(self))
        {
            AEntity_PlayAnimationSound(self, 0);
            method_0809BB9C__3DogPC15UnkBarnAnimal2C(actor, 0);
        }
        if (GetGrowthStage__C3Dog(actor) != 0)
        {
            ChooseWeightedEntityMovement(entity, 0);
            RollEntityMovementRandom(entity, 0);
            RollEntityMovementRandom(entity, 0);
            RotateEntityMovementFacing(entity, 0);
            DogEntity_SetAnimationState(actor, 0);
        }
        break;
    }
    case 1: {
        // Approach: face the target point and walk toward it.
        if (!DogBehaviorCountdownExpired(actor))
        {
            break;
        }
        ChooseEntityFacingTowardPoint(entity, 0, 0);
        DogEntity_SetAnimationState(actor, 0);
        RollEntityMovementRandom(entity, 0);
        break;
    }
    case 2: {
        // Avoid: face away from the target point; on arrival the
        // behavior completes through func_080323C8.
        if (!DogBehaviorCountdownExpired(actor))
        {
            break;
        }
        ChooseEntityFacingAwayFromPoint(entity, 0, 0);
        DogEntity_SetAnimationState(actor, 0);
        RollEntityMovementRandom(entity, 0);
        func_080323C8(entity);
        break;
    }
    case 3: {
        // Chase: face the target, roll the fetch interest check and
        // bark when the chase resolves.
        if (!DogBehaviorCountdownExpired(actor))
        {
            break;
        }
        ChooseEntityFacingTowardPoint(entity, 0, 0);
        DogEntity_SetAnimationState(actor, 0);
        RollEntityMovementRandom(entity, 0);
        RollEntityMovementRandom(entity, 0);
        method_0809BB80__3DogPC15UnkBarnAnimal2C(actor, 0);
        AEntity_PlayAnimationSound(self, 0);
        break;
    }
    case 4: {
        // Grab: pick-up sound, affection-scaled timing, then the
        // carried sprite launch begins.
        AEntity_PlayAnimationSound(self, 0);
        GetAffection__C6Animal(actor);
        method_0809BB8C__3DogPC18UnkBarnAnimal2C_x2(actor, 0, 0);
        DogEntity_SetAnimationState(actor, DogEntity_GetAnimationState(actor));
        StartLaunchedSpriteMovement(entity, 0);
        AEntity_PlayAnimationSound(self, 0);
        break;
    }
    case 5: {
        // Carry/return: face the owner, animate the carried sprite and
        // place it at the destination.
        if (!DogBehaviorCountdownExpired(actor))
        {
            break;
        }
        ChooseEntityFacingTowardPoint(entity, 0, 0);
        DogEntity_SetAnimationState(actor, 0);
        SelectLaunchedSpriteAnimation(entity, 0);
        RollEntityMovementRandom(entity, 0);
        AEntity_PlayAnimationSound(self, 0);
        AEntity_PlayAnimationSound(self, 0);
        DogEntity_PlaceCarriedTarget(actor);
        break;
    }
    case 6: {
        // Play/pet interaction: adequacy roll decides the affection
        // response; the dog faces the player, barks, and finishes with
        // the bounded movement application.
        RollEntityMovementRandom(entity, 0);
        GetAdequacy__C3Pet(actor);
        RollEntityMovementRandom(entity, 0);
        method_0809BB48__3DogPC15UnkBarnAnimal2C(actor, 0);
        DogEntity_SetAnimationState(actor, DogEntity_GetAnimationState(actor));
        RollEntityMovementRandom(entity, 0);
        ChooseEntityFacingTowardPoint(entity, 0, 0);
        DogEntity_SetAnimationState(actor, 0);
        RollEntityMovementRandom(entity, 0);
        AEntity_PlayAnimationSound(self, 0);
        DogEntity_SetAnimationState(actor, 0);
        method_0809BB48__3DogPC15UnkBarnAnimal2C(actor, 0);
        DogEntity_SetAnimationState(actor, DogEntity_GetAnimationState(actor));
        AActorEntity_ApplyBoundedMovement(entity);
        break;
    }
    default:
        break;
    }
}

#endif
