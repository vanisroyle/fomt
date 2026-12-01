#include "g1_map_resources.hh"
#include "placeholder.hh"

#define NPC_EXTRA_CODE(address) SECTION(".text.npc_extra." #address)

struct JumpingNpcDrawServices;
struct JumpingNpcDrawServiceMethods
{
    STRUCT_PAD(0x00, 0x58);
    void * (*get_shadow)(JumpingNpcDrawServices *);
};
struct JumpingNpcDrawServices { JumpingNpcDrawServiceMethods * methods; };

struct JumpingNpcDrawActor
{
    JumpingNpcDrawServices * services;
    u16 map, reserved;
    u16 x_fraction;
    i16 x;
    u16 y_fraction;
    i16 y;
    STRUCT_PAD(0x10, 0x26);
    u8 airborne;
};

struct JumpingNpcDrawSprite
{
    JumpingNpcDrawActor * actor;
    void const * methods;
    G1AnimatedMapSpriteResource renderer;
};

struct JumpingNpcDrawContext
{
    void * tiles;
    u32 reserved;
    void * sprites;
    i16 camera_x, camera_y;
};

struct JumpingNpcDrawQueues
{
    void * tiles;
    void * sprites;
    JumpingNpcDrawQueues() {}
    JumpingNpcDrawQueues(JumpingNpcDrawContext const * input)
    {
        register JumpingNpcDrawQueues * output asm("r0") = this;
        asm("" : "+l"(output));
        register JumpingNpcDrawContext const * context asm("r2") = input;
        asm("" : : "l"(context));
        register void * tile_queue asm("r1") = context->tiles;
        asm("" : "+l"(tile_queue));
        register void * sprite_queue asm("r2") = context->sprites;
        asm("" : "+l"(sprite_queue));
        tiles = tile_queue;
        output->sprites = sprite_queue;
    }
};

struct JumpingNpcDrawFrame { u8 bytes[32]; };
struct JumpingNpcDrawSource;
struct JumpingNpcDrawSourceMethods
{
    STRUCT_PAD(0x00, 0x10);
    void (*get_frame)(JumpingNpcDrawFrame *, JumpingNpcDrawSource *, u32);
};
struct JumpingNpcDrawSource { JumpingNpcDrawSourceMethods * methods; };

struct JumpingNpcDrawStackArguments
{
    i32 depth;
    JumpingNpcDrawFrame const * frame;
    G1MapGraphics * graphics;
    u32 tile;
    u32 const * palette_count;
};

struct JumpingNpcDrawLocal
{
    // Outgoing stack arguments for the IWRAM frame queue.
    JumpingNpcDrawStackArguments arguments;
    JumpingNpcDrawFrame frame;
    JumpingNpcDrawQueues queues;
    i32 x;
    i32 volatile y;
    u32 volatile airborne;
    i32 volatile draw_y;
    JumpingNpcDrawQueues * volatile saved_queues;
};

inline void * operator new(size_t, JumpingNpcDrawQueues * queues) { return queues; }

inline i32 GetJumpingNpcDrawHeight(JumpingNpcDrawActor * actor)
{
    register i32 value asm("r0") = reinterpret_cast<i32>(actor);
    asm volatile("bl GetSideSpriteHeight" : "+l"(value) : : "r1", "r2", "r3", "r12", "lr", "cc", "memory");
    return value;
}
inline void UploadJumpingNpcDrawTiles(G1MapSpriteResource * resource, void * queue, void const * source)
{
    register void * tiles asm("r1") = queue;
    register void const * data asm("r2") = source;
    register G1MapSpriteResource * target asm("r0") = resource;
    asm volatile("bl func_080A480C" : "+l"(target), "+l"(tiles), "+l"(data) : : "r3", "r12", "lr", "cc", "memory");
}
inline void UploadJumpingNpcDrawPalettes(G1MapSpriteResource * resource, void const * source, u32 flag)
{
    register void const * data asm("r1") = source;
    register G1MapSpriteResource * target asm("r0") = resource;
    register u32 mode asm("r2") = flag;
    asm volatile("bl LoadMapSpriteResourcePalettes" : "+l"(target), "+l"(data), "+l"(mode) : : "r3", "r12", "lr", "cc", "memory");
}
inline void DrawJumpingNpcDrawShadow(void * resource, void * queue, i32 const volatile & x, i32 const volatile & y, u32 airborne)
{
    register void * shadow asm("r0") = resource;
    register void * sprites asm("r1") = queue;
    register u32 state asm("r5") = airborne;
    asm volatile("str %0, [sp]" : : "l"(state) : "memory");
    register i32 screen_x asm("r2") = x;
    register i32 screen_y asm("r3") = y;
    asm volatile("bl DrawFixedSpriteOverlay"
        : "+l"(shadow), "+l"(sprites), "+l"(screen_x), "+l"(screen_y)
        : : "r12", "lr", "cc", "memory");
}
EC u32 QueueJumpingNpcFrameWithStackArguments(void *, i32, i32, u32) asm("func_030004DC");

inline i32 ReadJumpingNpcCameraOffset(JumpingNpcDrawContext * camera, u32 offset)
{
    register i32 value asm("r0");
    register u32 displacement asm("r3") = offset;
    asm("ldrsh %0, [%1, %2]" : "=l"(value) : "l"(camera), "l"(displacement));
    return value;
}

EC void DrawJumpingNpcSprite(JumpingNpcDrawSprite *, JumpingNpcDrawContext *) NPC_EXTRA_CODE(080385B0);
EC void DrawJumpingNpcSprite(JumpingNpcDrawSprite * input_self, JumpingNpcDrawContext * input_context)
{
    JumpingNpcDrawLocal local;
    register JumpingNpcDrawSprite * self asm("r5") = input_self;
    register JumpingNpcDrawContext * context asm("r10") = input_context;
    asm("" : "+l"(self), "+h"(context));
    register JumpingNpcDrawActor * actor asm("r9") = self->actor;
    asm("" : : "h"(actor));
    register i32 actor_x asm("r6") = actor->x;
    register JumpingNpcDrawContext * camera asm("r2") = context;
    asm("" : "+l"(camera));
    local.x = actor_x - ReadJumpingNpcCameraOffset(camera, offsetof(JumpingNpcDrawContext, camera_x));
    register i32 actor_y asm("r4") = actor->y;
    local.y = actor_y - ReadJumpingNpcCameraOffset(camera, offsetof(JumpingNpcDrawContext, camera_y));
    local.airborne = actor->airborne;
    register i32 depth asm("r8") = 0x8000 - actor_y;
    asm("" : "+h"(depth));
    if (local.airborne != 0)
    {
        register i32 step asm("r1") = -1;
        asm("" : "+l"(step));
        depth += step;
    }
    new (&local.queues) JumpingNpcDrawQueues(context);
    register i32 screen_y asm("r3") = local.y;
    asm("" : "+l"(screen_y));
    local.draw_y = screen_y;
    u32 layer = 2;
    asm("" : "+l"(layer));
    if (local.airborne == 0)
    {
        i32 height = GetJumpingNpcDrawHeight(actor);
        local.draw_y = local.y - height;
        if (height > 15)
        {
            register JumpingNpcDrawActor * map_actor asm("r2") = actor;
            asm("" : "+l"(map_actor));
            register i32 map asm("r0") = map_actor->map;
            asm("" : "+l"(map));
            if (map > 8)
                layer = 1;
            else if (map == 2)
            {
                register i32 origin asm("r3") = -272;
                asm("" : "+l"(origin));
                register u32 column asm("r1") = actor_x + origin;
                asm("" : "+l"(column));
                register u32 max_column asm("r0") = 687;
                asm("" : "+l"(max_column));
                if (column <= max_column && actor_y > 175 && actor_y <= i32(max_column) - 96)
                    layer = 1;
            }
        }
    }
    register G1AnimatedMapSpriteResource * renderer asm("r6") = &self->renderer;
    asm("" : "+l"(renderer));
    register JumpingNpcDrawQueues * queues_address asm("r0");
    asm("mov %0, sp\n\tadd %0, %0, %1" : "=l"(queues_address)
        : "I"(offsetof(JumpingNpcDrawLocal, queues)));
    local.saved_queues = queues_address;
    register u32 bits asm("r0") = layer;
    asm("" : "+l"(bits));
    register u32 flags asm("r4") = (bits << 2) | bits;
    asm("" : "+l"(flags));
    register u32 middle asm("r1") = bits << 4;
    asm("" : "+l"(middle));
    flags |= middle;
    asm("" : "+l"(flags));
    bits <<= 6;
    asm("" : "+l"(bits));
    flags |= bits;
    asm("" : "+l"(flags));
    register JumpingNpcDrawSource * source asm("r1") = reinterpret_cast<JumpingNpcDrawSource *>(const_cast<SpriteAnimationSource *>(self->renderer.animator.source));
    register JumpingNpcDrawSourceMethods * methods asm("r3") = source->methods;
    asm("" : "+l"(source), "+l"(methods));
    register u32 frame_index asm("r2") = self->renderer.animator.keyframe;
    asm("" : "+l"(frame_index));
    frame_index *= sizeof(SpriteKeyframe);
    asm("" : "+l"(frame_index));
    register SpriteKeyframe const * keyframes asm("r0") = self->renderer.animator.clip.keyframes;
    asm("" : "+l"(keyframes));
    keyframes = reinterpret_cast<SpriteKeyframe const *>(reinterpret_cast<u8 const *>(keyframes) + frame_index);
    asm("" : "+l"(keyframes));
    frame_index = keyframes->frame;
    asm("" : "+l"(frame_index));
    register JumpingNpcDrawFrame * frame_output asm("r0");
    asm("add %0, sp, %1" : "=l"(frame_output)
        : "I"(offsetof(JumpingNpcDrawLocal, frame)));
    register void (*get_frame)(JumpingNpcDrawFrame *, JumpingNpcDrawSource *, u32) asm("r3") = methods->get_frame;
    asm("" : "+l"(get_frame));
    get_frame(frame_output, source, frame_index);
    JumpingNpcDrawFrame * frame = &local.frame;
    asm("" : "+l"(frame));
    u32 queued;
    register JumpingNpcDrawQueues * queue_reader asm("r1") = local.saved_queues;
    asm("" : "+l"(queue_reader));
    register void * sprite_queue asm("r3") = queue_reader->sprites;
    asm("" : "+l"(sprite_queue));
    register G1MapGraphics * graphics asm("r2") = self->renderer.graphics;
    asm("" : "+l"(graphics));
    i32 handle = self->renderer.tiles.handle;
    if ((-handle | handle) < 0)
    {
        register u32 tile asm("r0") = renderer->tile_index;
        asm("" : "+l"(tile));
        register u32 const * palette_count asm("r1") = &self->renderer.palette_count;
        asm("" : "+l"(palette_count));
        u32 priority = flags;

        JumpingNpcDrawStackArguments * arguments = &local.arguments;
        register i32 queue_depth asm("r5") = depth;
        asm("" : "+l"(queue_depth));
        arguments->depth = queue_depth;
        register JumpingNpcDrawFrame const * queue_frame asm("r5") = frame;
        asm("" : "+l"(queue_frame));
        arguments->frame = queue_frame;
        arguments->graphics = graphics;
        arguments->tile = tile;
        arguments->palette_count = palette_count;
        asm("" : : "m"(arguments->depth), "m"(arguments->frame),
            "m"(arguments->graphics), "m"(arguments->tile), "m"(arguments->palette_count));
        register void * queue_target asm("r0") = sprite_queue;
        asm("" : "+l"(queue_target));
        register i32 queue_x asm("r1") = local.x;
        asm("" : "+l"(queue_x));
        queued = QueueJumpingNpcFrameWithStackArguments(queue_target, queue_x, local.draw_y, priority);
    }
    else
        queued = 0;
    if (queued != 0)
    {
        register u8 * refresh_reader asm("r0") = &renderer->refresh_frame;
        asm("" : "+l"(refresh_reader));
        register u32 pending asm("r1") = *refresh_reader;
        asm("" : "+l"(pending));
        register u8 * refresh asm("r5") = refresh_reader;
        asm("" : "+l"(refresh));
        if (pending != 0)
        {
            UploadJumpingNpcDrawTiles(renderer, local.saved_queues->tiles, frame->bytes + 8);
            if (renderer->mode)
                UploadJumpingNpcDrawPalettes(renderer, frame->bytes + 16, 1);
            else
            {
                register bool * dirty asm("r4") = &renderer->dirty;
                asm("" : "+l"(dirty));
                if (!*dirty)
                {
                    UploadJumpingNpcDrawPalettes(renderer, frame->bytes + 16, 1);
                    *dirty = true;
                }
            }
            *refresh = 0;
        }
    }
    register u32 shadow_visible asm("r1") = local.airborne;
    asm("" : "+l"(shadow_visible));
    if (shadow_visible == 0)
    {
        register JumpingNpcDrawActor * shadow_actor asm("r2") = actor;
        asm("" : "+l"(shadow_actor));
        register JumpingNpcDrawServices * services asm("r0") = shadow_actor->services;
        asm("" : "+l"(services));
        void * shadow = services->methods->get_shadow(services);
        register JumpingNpcDrawContext * shadow_camera asm("r3") = context;
        asm("" : "+l"(shadow_camera));
        register void * shadow_queue asm("r1") = shadow_camera->sprites;
        asm("" : "+l"(shadow_queue));
        DrawJumpingNpcDrawShadow(shadow, shadow_queue, local.x, local.y, local.airborne);
    }
}
