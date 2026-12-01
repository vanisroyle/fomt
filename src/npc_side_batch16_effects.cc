#include "g1_map_resources.hh"
#include "placeholder.hh"

#define NPC_EXTRA_CODE(address) SECTION(".text.npc_extra." #address)

enum { INTERACTION_ICON_STACK_ARGUMENT_BYTES = 3 * sizeof(u32) };

struct InteractionIconServices;
struct InteractionIconServicesMethods
{
    STRUCT_PAD(0x00, 0x78);
    SpriteAnimationSource const * (*get_icons)(InteractionIconServices *);
};
struct InteractionIconServices { InteractionIconServicesMethods * methods; };

struct InteractionIcon;
struct InteractionIconMethods
{
    STRUCT_PAD(0x00, 0x08);
    void (*destroy)(InteractionIcon *, u32);
};

EC void CopyInteractionIconResource(G1MapSpriteResource *, G1MapSpriteResource const *) asm("func_080DC840");
EC void DestroyInteractionIconResource(G1MapSpriteResource *, u32) asm("DestroyMapSpriteResource");
EC void const * const vtable_unk_080E681C[];

struct InteractionIconRenderer : G1MapSpriteResource
{
    InteractionIconRenderer(InteractionIconRenderer const & source)
    {
        register G1MapSpriteResource * output asm("r0") = this;
        asm("" : "+l"(output));
        register G1MapSpriteResource const * input asm("r1");
        asm("add %0, sp, %1" : "=l"(input)
            : "I"(INTERACTION_ICON_STACK_ARGUMENT_BYTES));
        CopyInteractionIconResource(output, input);
        vtable = vtable_unk_080E681C;
    }
};

struct InteractionIconAnimatorStorage { u32 words[sizeof(SpriteAnimator) / sizeof(u32)]; };

struct InteractionIcon
{
    InteractionIconRenderer renderer;
    InteractionIconAnimatorStorage animator;
    u8 refresh_frame;
    bool mode;
    bool dirty;
    u8 frame_latch;

    InteractionIcon(InteractionIcon const & source)
        : renderer(source.renderer)
    {
        struct AnimatorHeader { u32 words[3]; };
        register AnimatorHeader * output asm("r1") = reinterpret_cast<AnimatorHeader *>(&animator);
        asm("" : "+l"(output));
        register AnimatorHeader const * input asm("r0");
        asm("add %0, sp, %1" : "=l"(input)
            : "I"(INTERACTION_ICON_STACK_ARGUMENT_BYTES + sizeof(InteractionIconRenderer)));
        *output = *input;
        // Capture the cursors advanced by the Thumb block move.
        asm("" : "=l"(output), "=l"(input));
        asm volatile("ldmia %0!, {r3, r7}\n\tstmia %1!, {r3, r7}"
            : "+l"(input), "+l"(output)
            :
            : "r3", "r7", "memory");
        refresh_frame = source.refresh_frame;
        mode = source.mode;
        dirty = source.dirty;
        frame_latch = source.frame_latch;
    }
    ~InteractionIcon() { DestroyInteractionIconResource(&renderer, 2); }
};

inline void * operator new(size_t, InteractionIcon * icon) throw() { return icon; }

struct InteractionIconCollection
{
    u32 count;
    u8 storage[5 * sizeof(InteractionIcon)];
    bool hidden[5];

    InteractionIcon * Begin() { return reinterpret_cast<InteractionIcon *>(storage); }
    void Append(InteractionIcon const & icon)
    {
        if (count < 5)
        {
            register u32 offset asm("r0") = count * sizeof(InteractionIcon) + sizeof(count);
            asm("" : "+l"(offset));
            register InteractionIcon * destination asm("r4") = reinterpret_cast<InteractionIcon *>(reinterpret_cast<u8 *>(this) + offset);
            asm("" : "+l"(destination));
            new (destination) InteractionIcon(icon);
            ++count;
        }
    }

    ~InteractionIconCollection()
    {
        register InteractionIconCollection * collection asm("r6") = this;
        asm("" : "+l"(collection));
        register u32 size asm("r0") = collection->count * sizeof(InteractionIcon) + sizeof(count);
        asm("" : "+l"(size));
        register InteractionIcon * end asm("r5") = reinterpret_cast<InteractionIcon *>(reinterpret_cast<u8 *>(collection) + size);
        asm("" : "+l"(end));
        register InteractionIcon * icon asm("r4") = collection->Begin();
        asm("" : "+l"(icon));
        for (; icon != end; ++icon)
        {
            InteractionIconMethods const * methods = static_cast<InteractionIconMethods const *>(icon->renderer.vtable);
            methods->destroy(icon, 2);
        }
    }
};

struct InteractionIconOwner { InteractionIconServices * services; };
struct InteractionIconController
{
    InteractionIconOwner * owner;
    STRUCT_PAD(0x04, 0x10);
    InteractionIconCollection * icons;
};

struct InteractionIconCallFrame
{
    u32 layer;
    u32 palette;
    bool mirrored;
    STRUCT_PAD(0x09, 0x0C);
    Placeholder<InteractionIcon> temporary;
};

EC void InitializeInteractionIconWithStackArguments(InteractionIcon *, SpriteAnimationSource const *, u32, InteractionIconServices *) asm("InitializeAnimatedMapSpriteSinglePalette");

inline void ClearInteractionIconMirror(bool * mirrored)
{
    register u32 zero asm("r0") = 0;
    asm("" : "+l"(zero));
    register u8 * output asm("r2") = reinterpret_cast<u8 *>(mirrored);
    asm("" : "+l"(output));
    *output = zero;
}

EC void InitializeNpcInteractionEffects(InteractionIconController *) NPC_EXTRA_CODE(08038EE0);
inline void * AllocateInteractionIcons() { return ::operator new(sizeof(InteractionIconCollection)); }
inline u32 GetInteractionIconHiddenOffset() { return offsetof(InteractionIconCollection, hidden); }
inline u32 GetInteractionIconDestinationOffset() { return offsetof(InteractionIconController, icons); }
inline void DestroyTemporaryInteractionIcon(InteractionIcon * icon) { icon->~InteractionIcon(); }
#define DestroyInteractionIcons(icons) (icons)->~InteractionIconCollection()
#define DeleteInteractionIcons(icons) ::operator delete(icons)

void InitializeNpcInteractionEffects(InteractionIconController *input_self)
{
    register InteractionIconController *self asm("r9") = input_self;
    InteractionIconController *controller;
    asm("" : : "h"(self));
    InteractionIconCallFrame storage;
    asm("" : "+m"(storage.layer));
    register InteractionIconCallFrame *frame asm("sp");
    asm("" : "=h"(frame));
    void *allocation = AllocateInteractionIcons();
    controller = self;
    register InteractionIconController *owner_source asm("r2") = controller;
    register InteractionIconOwner *owner asm("r1") = owner_source->owner;
    asm("" : "+l"(owner));
    register InteractionIconCollection *initial_icons asm("r5") = (InteractionIconCollection *) allocation;
    asm("" : "+l"(initial_icons));
    InteractionIconCollection *icons = initial_icons;
    register InteractionIconServices *services asm("r6") = owner->services;
    asm("" : "+l"(owner_source));
    asm("" : "+l"(services));
    icons->count = 0;
    u32 index = 0;
    register u8 *hidden asm("r0");
    register u32 clear_value asm("r1");
    register u32 step asm("r2");
    register bool *mirrored asm("r8");
    asm("add %0, sp, %1" : "=l"(mirrored) : "I"(offsetof(InteractionIconCallFrame, mirrored)));
    do
    {
        register const SpriteAnimationSource *bank asm("r1");
        register InteractionIcon *temporary asm("r0");
        u32 animation;
        switch (index)
        {
            case 0:
                bank = services->methods->get_icons(services);
                asm("" : "+l"(bank));
                frame->layer = 4;
                frame->palette = 28;
                ClearInteractionIconMirror(mirrored);
                asm("" : : "m"(frame->layer), "m"(frame->palette));
                temporary = (InteractionIcon *) (&frame->temporary);
                asm("" : "+l"(temporary));
                animation = 2;
                goto append_first;

            case 1:

            case 2:
                bank = services->methods->get_icons(services);
                asm("" : "+l"(bank));
                frame->layer = 4;
                frame->palette = 28;
                ClearInteractionIconMirror(mirrored);
                asm("" : : "m"(frame->layer), "m"(frame->palette));
                temporary = (InteractionIcon *) (&frame->temporary);
                asm("" : "+l"(temporary));
                animation = 1;
            append_first:
                InitializeInteractionIconWithStackArguments(temporary, bank, animation, services);

                asm("" : "+h"(frame));
                icons->Append(*((InteractionIcon *) (&frame->temporary)));
                asm("" : "+h"(frame));
                DestroyTemporaryInteractionIcon((InteractionIcon *) (&frame->temporary));
                break;

            case 3:

            case 4:
                bank = services->methods->get_icons(services);
                asm("" : "+l"(bank));
                frame->layer = 4;
                frame->palette = 28;
                ClearInteractionIconMirror(mirrored);
                asm("" : : "m"(frame->layer), "m"(frame->palette));
                InitializeInteractionIconWithStackArguments((InteractionIcon *) (&frame->temporary), bank, 0, services);
                asm("" : "+h"(frame));
                icons->Append(*((InteractionIcon *) (&frame->temporary)));
                asm("" : "+h"(frame));
                DestroyTemporaryInteractionIcon((InteractionIcon *) (&frame->temporary));
                break;

        }

        register u32 hidden_offset asm("r1") = GetInteractionIconHiddenOffset();
        asm("" : "+l"(hidden_offset));
        hidden = ((u8 *) icons) + hidden_offset;
        asm("" : "+l"(hidden));
        hidden += index;
        asm("" : "+l"(hidden));
        clear_value = 0;
        *hidden = clear_value;
        step = 1;
        asm("" : : "l"(step));
        index += step;

    }
    while (index <= 4);
    asm("" : : "l"(hidden), "l"(clear_value), "l"(step));
    register u32 destination_offset asm("r7") = GetInteractionIconDestinationOffset();
    asm("" : "+l"(destination_offset));
    register InteractionIconCollection **destination asm("r7") = (InteractionIconCollection **) (((u8 *) controller) + destination_offset);
    asm("" : "+l"(destination));
    register InteractionIconCollection **saved_destination asm("r8") = destination;
    asm("" : "+h"(saved_destination));
    register InteractionIconCollection *result asm("r7") = icons;
    asm("" : "+l"(result));
    register InteractionIconController *read_self asm("r0") = controller;
    asm("" : "+l"(read_self));
    register InteractionIconCollection *previous asm("r6") = read_self->icons;
    asm("" : "+l"(previous));
    if ((result != previous) && (previous != 0))
    {
        DestroyInteractionIcons(previous);
        DeleteInteractionIcons(previous);
    }
    register InteractionIconCollection **output asm("r1") = saved_destination;
    asm("" : "+l"(output));
    *output = result;
}
