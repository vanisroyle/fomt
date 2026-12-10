#include "unknown_types.hh"
#include <stdlib.h>

#if defined(NONMATCHING) && NONMATCHING != 0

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
    GameObject * game;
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

struct SingerActivitySprite : NpcActivitySprite
{
    u32 reserved64;
    i16 destinationX;
    i16 destinationY;
    i32 fixedDestinationX;
    i32 fixedDestinationY;
    STRUCT_PAD(0x74, 0x78);
    i8 currentStop;
    i8 nextStop;
    STRUCT_PAD(0x7A, 0x7C);
    i32 velocityX;
    i32 velocityY;
    i8 verticalOffset;
    u8 reserved85;
    i16 songTimer;
};

typedef char ActivitySpriteSizeCheck[sizeof(NpcActivitySprite) == 0x64 ? 1 : -1];
typedef char SwayingActivitySizeCheck[sizeof(SwayingActivitySprite) == 0x6C ? 1 : -1];
typedef char SingerActivitySizeCheck[sizeof(SingerActivitySprite) == 0x88 ? 1 : -1];

struct SavedActivitySprite
{
    u8 activity;
    u32 facing;
    i16 x;
    i16 y;
    u8 variation;
};

struct ActivitySpriteOwner
{
    GameObject * game;
    STRUCT_PAD(0x04, 0x18);
    SavedActivitySprite * slots;
    u8 restore;
};

struct ActivitySpriteCollection
{
    ActivitySpriteOwner * owner;
    void const * methods;
    u32 count;
    NpcActivitySprite * sprites[3];
};

struct ActivityCollision
{
    i32 down, up, left, right;
    u8 downClear, upClear, leftClear, rightClear;
    UnkMap map;
    Box bounds;
    i32 step;
    i32 horizontalLookahead;
    i32 verticalLookahead;
};

EC u32 RollEntityMovementRandom(u32);
EC i32 GetSideEntitySine(void *, u32);
EC i32 GetSideEntityCosine(void *, u32);
EC void SetActivityAnimation(void *, u32) asm("func_0805E860");
EC u32 GetActivityAnimationFlags(void *) asm("func_0805E8F0");
EC u32 UpdateActivityNpcWandering(NpcActivitySprite *, ActivityMotion *, i32);
EC u32 ChooseEntityFacingAwayFromPoint(i32, i32, i32, i32, ActivityCollision *, u32);
EC i32 SelectActivitySpriteAnimationPair(NpcActivitySprite *, void *, u8);
EC void PlaySideEntitySong(NpcActivitySprite *, u32);
EC NpcActivitySprite * InitializeActivityRenderSprite(void *, GameObject *, u32, u32);
EC void CreateRandomActivitySprites(ActivitySpriteCollection *, GameObject *, i32, u32);
EC u32 ReadCalendarSeason(void const *) asm("func_0800E324");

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
    if (sprite->newAnimation)
        sprite->newAnimation = 0;
    else if (GetActivityAnimationFlags(sprite->animator) & 2)
        sprite->redraw = 1;
}

EC void UpdateSwayingActivitySprite(SwayingActivitySprite *)
    asm("func_080DDC78") SECTION(".text.linkonce.after_npc_wrappers.080DDC78");

EC void UpdateSwayingActivitySprite(SwayingActivitySprite * sprite)
{
    enum { StartMotion, Sway, Rest };
    ActivityMotion & motion = sprite->motion;
    switch (motion.phase)
    {
    case StartMotion:
        motion.phase = ((rand() >> 8) & 1) + 1;
        if (motion.phase == Sway)
        {
            motion.timer = (RollEntityMovementRandom(4) + 1) << 8;
            sprite->angle = ((rand() >> 8) & 1) << 11;
        }
        else
            motion.timer = RollEntityMovementRandom(2) * 60 + 180;
        sprite->angleStep = RollEntityMovementRandom(2) * 4 + 12;
        break;
    case Sway:
    {
        u32 halfCycle = sprite->angle & 0xFF0;
        if (halfCycle == 0)
            SetSpriteAnimation(sprite, 0x205);
        else if (halfCycle == 0x800)
            SetSpriteAnimation(sprite, 0x204);

        u32 angleIndex = sprite->angle >> 4;
        i16 sine = GetSideEntitySine(sprite, angleIndex & 0xFF);
        i16 cosine = GetSideEntityCosine(sprite, (angleIndex * 2) & 0xFF);
        sprite->angle += sprite->angleStep;
        motion.fixedX += sine * 64;
        motion.fixedY += cosine * 64;
        motion.x = motion.fixedX >> 16;
        motion.y = motion.fixedY >> 16;
        if (sprite->height <= 0x7FFFF)
            sprite->height += 0x2000;
        break;
    }
    case Rest:
        if (sprite->height > 0)
            sprite->height -= 0x2000;
        break;
    }
    if (--motion.timer < 0)
        motion.phase = StartMotion;
    UpdateAnimationRedraw(sprite);
}

EC void const * const vtable_unk_080E759C[], * const vtable_unk_080E75B4[], * const vtable_unk_080E75CC[];
EC void const * const vtable_unk_080E75E4[], * const vtable_unk_080E75FC[], * const vtable_unk_080E7614[];
EC void const * const vtable_unk_080E762C[], * const vtable_unk_080E7644[], * const vtable_unk_080E765C[];
EC void const * const vtable_unk_080E7674[], * const vtable_unk_080E768C[], * const vtable_unk_080E76A4[];
EC void const * const vtable_unk_080E76D4[];

struct ActivitySpriteVariant
{
    void const * methods;
    u16 baseAnimation;
    u8 size;
    bool addFacing;
    bool useSpriteOverlay;
};

static ActivitySpriteVariant const activityVariants[] SECTION(".text.linkonce.after_npc_wrappers.nonmatching_activity_data") = {
    {vtable_unk_080E76A4, 0x9B6, sizeof(NpcActivitySprite), true, true},
    {vtable_unk_080E768C, 0x010, sizeof(NpcActivitySprite), true, true},
    {vtable_unk_080E7674, 0x3DB, sizeof(NpcActivitySprite), true, true},
    {vtable_unk_080E765C, 0x806, sizeof(NpcActivitySprite), true, true},
    {vtable_unk_080E7644, 0x202, sizeof(SwayingActivitySprite), true, true},
    {vtable_unk_080E762C, 0x2A3, sizeof(SingerActivitySprite), true, true},
    {vtable_unk_080E7614, 0x87B, sizeof(NpcActivitySprite), true, true},
    {vtable_unk_080E75FC, 0x65C, sizeof(NpcActivitySprite), true, true},
    {vtable_unk_080E75E4, 0x8F9, sizeof(NpcActivitySprite), true, true},
    {vtable_unk_080E75CC, 0x9A9, sizeof(NpcActivitySprite), true, true},
    {vtable_unk_080E75B4, 0x8FD, sizeof(NpcActivitySprite), false, true},
    {vtable_unk_080E759C, 0x015, sizeof(NpcActivitySprite), false, false},
};

EC ActivitySpriteCollection * RestoreNpcActivitySpriteCollection(ActivitySpriteOwner *)
    asm("func_080DCFE0") SECTION(".text.linkonce.after_npc_wrappers.080DCFE0");

EC ActivitySpriteCollection * RestoreNpcActivitySpriteCollection(ActivitySpriteOwner * owner)
{
    ActivitySpriteCollection * collection = new ActivitySpriteCollection;
    collection->owner = owner;
    collection->methods = vtable_unk_080E76D4;
    collection->count = 0;
    GameObject * game = owner->game;
    if (!owner->restore)
    {
        typedef u8 * (*GetFarm)(GameObject *);
        GetFarm const * methods = *reinterpret_cast<GetFarm const * const *>(game);
        GetFarm getFarm = methods[0x144 / sizeof(GetFarm)];
        u32 dateCode = getFarm(game)[0xA] & 31;
        bool alternate = dateCode - 6 > 11;
        CreateRandomActivitySprites(collection, game, ReadCalendarSeason(getFarm(game) + 8), alternate);
        return collection;
    }

    for (u32 index = 0; index < 3; ++index)
    {
        SavedActivitySprite & slot = owner->slots[index];
        u32 activity = slot.activity & 15;
        if (activity > 0 && activity <= ARRAY_COUNT(activityVariants))
        {
            ActivitySpriteVariant const & variant = activityVariants[activity - 1];
            u32 animation = variant.baseAnimation + (variant.addFacing ? slot.facing : 0);
            NpcActivitySprite * sprite = InitializeActivityRenderSprite(::operator new(variant.size), game, animation, variant.useSpriteOverlay);
            sprite->methods = variant.methods;
            ActivityMotion & motion = sprite->motion;
            motion.facing = slot.facing;
            if (activity == 6)
            {
                SingerActivitySprite * singer = static_cast<SingerActivitySprite *>(sprite);
                singer->nextStop = -1;
                singer->currentStop = SelectActivitySpriteAnimationPair(singer, &motion, static_cast<i8>(slot.variation << 4) >> 4);
                singer->verticalOffset = -8;
            }
            else
            {
                motion.x = slot.x;
                motion.y = slot.y;
                if (activity == 5)
                    static_cast<SwayingActivitySprite *>(sprite)->height = 0;
            }
            motion.timer = 0;
            motion.phase = 0;
            motion.fixedX = i32(motion.x) * 65536;
            motion.fixedY = i32(motion.y) * 65536;
            collection->sprites[collection->count++] = sprite;
        }
        slot.activity &= 0xF0;
    }
    return collection;
}

#endif
