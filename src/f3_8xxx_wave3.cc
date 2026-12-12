#include "prelude.h"
#include "sprite_animation.hh"
#include "sprite_rendering.hh"

struct F3IconSpriteData;

template <typename T>
struct F3IconFrameSlice
{
    T const * data;
    u16 length;
};

struct F3IconFrame
{
    F3IconFrameSlice<SpriteFrameObject> objects;
    F3IconFrameSlice<u8> tiles;
    F3IconFrameSlice<u16> palettes;
    F3IconFrameSlice<SpriteFrameExtra> extras;
};

struct F3IconSpriteDataVTable
{
    u32 prefix[4];
    void (*read_frame)(F3IconFrame *, F3IconSpriteData const *, u32);
};

EC SpriteAnimationData * InitSpriteAnimationData(SpriteAnimationData *, void const *);
EC F3IconSpriteDataVTable const vtable_unk_080E5A28;
EC void * CopyIconFrame(void *, void const *, size_t) asm("memcpy");

struct F3IconSpriteData
{
    F3IconSpriteDataVTable const * vtable;
    u32 state[11];
};

struct F3IconAnimator
{
    F3IconSpriteData const * source;
    struct Clip
    {
        SpriteKeyframe const * keyframes;
        u16 length;
    } clip;
    u16 keyframe;
    u16 remaining_q8;
    i16 speed_q8;
    bool refresh_frame;

    void Init(F3IconSpriteData const * data, u32 clip_id, int speed)
    {
        InitSpriteAnimator(reinterpret_cast<SpriteAnimator *>(this),
            reinterpret_cast<SpriteAnimationSource const *>(data), clip_id, speed);
    }
};

// A sprite built from packed animation data, with its current frame cached.
struct F3IconSprite
{
    F3IconSpriteData data;
    u16 position[2];
    F3IconAnimator animator;
    SpriteFrameDrawOptions draw;
    u8 active;
    F3IconFrame frame;
};

struct F3IconEntry
{
    u16 kind;
    u32 value;
    u8 const * tiles;
    u16 const * palettes;
};

struct F3IconList
{
    enum { CAPACITY = 40 };

    u32 count;
    F3IconEntry entries[CAPACITY];
};

struct F3IconMenu
{
    u8 pad00[0x20];
    F3IconList icons;
};

// Everything func_08082264 keeps on its stack, in frame order.
struct F3IconWork
{
    F3IconEntry entry;
    F3IconSprite sprite;
    F3IconFrame current;
};

// The work block is the only local, so it starts at sp; this loads a member's address opaquely.
#define F3_ICON_WORK_ADDRESS(pointer, member) \
    asm ("add %0, sp, %1" : "=l" (pointer) : "I" (offsetof(F3IconWork, member)))

typedef char F3IconLayoutCheck[
    sizeof(F3IconSpriteData) == 0x30 &&
    sizeof(F3IconAnimator) == sizeof(SpriteAnimator) &&
    sizeof(F3IconFrame) == sizeof(SpriteFrameView) &&
    offsetof(F3IconSprite, animator) == 0x34 &&
    offsetof(F3IconSprite, frame) == 0x68 &&
    sizeof(F3IconSprite) == 0x88 ? 1 : -1];

// Appends an icon whose graphics are the first frame of clip `clip_id` in `sprite_data`.
EC SECTION(".text.f3_08082264") void func_08082264(
    F3IconMenu * self, u32 clip_id, u32 value, u32 kind, void const * sprite_data) // 0x08082264
{
    F3IconWork work;

    work.entry.value = value;
    work.entry.kind = kind;

    register F3IconSpriteData * data asm("r5");
    F3_ICON_WORK_ADDRESS(data, sprite.data);
    InitSpriteAnimationData(reinterpret_cast<SpriteAnimationData *>(data), sprite_data);
    u16 * position = work.sprite.position;
    position[0] = 0;
    position[1] = 0;
    work.sprite.animator.Init(data, 0, 0x100);

    SpriteFrameDrawOptions * options = &work.sprite.draw;
    options->offset_x = 0;
    options->offset_y = 0;
    options->palette_base = 0;
    options->tile_base = 0;
    options->priority = 0;
    options->object_mode = 0;
    options->flip = 0;
    options->affine_index = 0;
    options->affine_mode = 0;
    options->mosaic = 0;
    work.sprite.active = 0;

    F3IconFrame * frame = &work.sprite.frame;
    frame->objects.data = nullptr;
    frame->objects.length = 0;
    F3IconFrameSlice<u8> * tiles = &work.sprite.frame.tiles;
    tiles->data = nullptr;
    tiles->length = 0;
    F3IconFrameSlice<u16> * palettes = &work.sprite.frame.palettes;
    palettes->data = nullptr;
    palettes->length = 0;
    F3IconFrameSlice<SpriteFrameExtra> * extras = &work.sprite.frame.extras;
    extras->data = nullptr;
    extras->length = 0;

    F3IconAnimator * animator;
    F3_ICON_WORK_ADDRESS(animator, sprite.animator);
    SetSpriteAnimatorClip(reinterpret_cast<SpriteAnimator *>(animator), clip_id);
    F3IconSpriteData const * source = work.sprite.animator.source;
    F3IconSpriteDataVTable const * vtable = source->vtable;
    u32 offset = animator->keyframe * sizeof(SpriteKeyframe);
    SpriteKeyframe const * keyframes = work.sprite.animator.clip.keyframes;
    u32 frame_id = reinterpret_cast<SpriteKeyframe const *>(reinterpret_cast<u8 const *>(keyframes) + offset)->frame;
    vtable->read_frame(&work.current, source, frame_id);

    F3IconFrame * copied;
    F3_ICON_WORK_ADDRESS(copied, current);
    CopyIconFrame(copied, copied, sizeof(F3IconFrame));
    *frame = *copied;

    work.entry.tiles = tiles->data;
    work.entry.palettes = palettes->data;
    F3IconList * icons = &self->icons;
    if (icons->count < F3IconList::CAPACITY)
    {
        F3IconEntry * slot = &icons->entries[icons->count];
        if (slot != nullptr)
            *slot = work.entry;
        icons->count++;
    }
    work.sprite.data.vtable = &vtable_unk_080E5A28;
}
