#include "farm.hh"
#include "harvest_sprite.hh"
#include <string.h>
#define NPC_SIDE_CODE(address) SECTION(".text.npc_side." #address)

struct PACKED ALIGN(4) SpriteWorkerActionTarget
{
    u8 kind : 4;
    u8 flags : 4;
    u8 index;
    u8 row;
    u8 reserved;
    u32 extra;
};
struct SpriteWorkerActionAnimal;
struct SpriteWorkerActionAnimalMethods
{
    STRUCT_PAD(0x00, 0x50);
    bool (*needs_brushing)(SpriteWorkerActionAnimal *);
    u32 (*needs_milking)(SpriteWorkerActionAnimal *);
    bool (*needs_shearing)(SpriteWorkerActionAnimal *);
    STRUCT_PAD(0x5C, 0x70);
    void (*brush)(SpriteWorkerActionAnimal *);
    u32 (*milk)(SpriteWorkerActionAnimal *);
    u32 (*shear)(SpriteWorkerActionAnimal *);
    STRUCT_PAD(0x7C, 0x88);
    void (*set_task_cooldown)(SpriteWorkerActionAnimal *, u32);
};
struct SpriteWorkerActionAnimal
{
    STRUCT_PAD(0x00, 0x14);
    SpriteWorkerActionAnimalMethods * methods;
};
struct SpriteWorkerActionServices;
typedef SpriteWorkerActionAnimal * (*SpriteWorkerGetActor)(SpriteWorkerActionServices *, u32);
typedef void (*SpriteWorkerWaterPlot)(SpriteWorkerActionServices *, Location const *);
typedef void (*SpriteWorkerHarvestPlot)(SpriteWorkerActionServices *, Location const *, RucksackItem *);
typedef void (*SpriteWorkerShipProduct)(SpriteWorkerActionServices *, Product const *);
typedef void (*SpriteWorkerRefreshFeed)(SpriteWorkerActionServices *, u32);
struct SpriteWorkerActionServicesMethods
{
    STRUCT_PAD(0x00, 0x3C);
    void (*remove_actor)(SpriteWorkerActionServices *, u32);
    SpriteWorkerActionAnimal * (*get_actor)(SpriteWorkerActionServices *, u32);
    STRUCT_PAD(0x44, 0x9C);
    SpriteWorkerRefreshFeed refresh_barn_feed;
    SpriteWorkerRefreshFeed refresh_coop_feed;
    STRUCT_PAD(0xA4, 0xD8);
    void (*water_plot)(SpriteWorkerActionServices *, Location const *);
    STRUCT_PAD(0xDC, 0xE0);
    void (*harvest_plot)(SpriteWorkerActionServices *, Location const *, RucksackItem *);
    STRUCT_PAD(0xE4, 0x15C);
    SpriteWorkerShipProduct ship_product;
};
struct SpriteWorkerActionServices { SpriteWorkerActionServicesMethods * methods; };
struct SpriteWorkerActionSlots { SpriteWorkerActionTarget targets[7]; };
struct SpriteWorkerActionEntity
{
    SpriteWorkerActionServices * services;
    STRUCT_PAD(0x04, 0x0A);
    i16 x;
    u16 y_fraction;
    i16 y;
    void * effects;
    STRUCT_PAD(0x14, 0x30);
    u8 sprite;
    STRUCT_PAD(0x31, 0x34);
    HarvestSprite * record;
    SpriteWorkerActionSlots * slots;
    Farm * farm;
};
struct SpriteWorkerActionScratch
{
    SpriteWorkerActionTarget target;
    u32 work[2];
    u32 location[2];
    Vec2 coordinates;
    u8 products[6];
    SpriteWorkerActionEntity * owner;
    SpriteWorkerActionServices * services;
};
inline void * operator new(size_t, Vec2 * point) { return point; }
EC void ReadSpriteWorkerHarvestFood(Food *, RucksackItem const *) asm("GetFood__C12RucksackItem");
inline void * operator new(size_t, RucksackItem * item) { return item; }
inline void * operator new(size_t, Food * food) { return food; }
inline void * operator new(size_t, Article * article) { return article; }
inline void * operator new(size_t, Product * product) { return product; }
inline void * operator new(size_t, Location * location) { return location; }
struct PACKED ALIGN(2) SpriteWorkerActionLocationMap
{
    SpriteWorkerActionLocationMap(u32 map)
        : map(map)
    {
    }
    u16 map : 10;
    i16 x : 16;
    i16 y : 16;
};
inline void * operator new(size_t, SpriteWorkerActionLocationMap * location) { return location; }
EC void ClearNpcEventSlot(SpriteWorkerActionSlots *, u32);
EC bool CanSpriteWorkerCompleteTarget(SpriteWorkerActionTarget const *, Farm *, SpriteWorkerActionServices *);
EC void ReadSpriteWorkerTargetCoordinates(Vec2 *, SpriteWorkerActionTarget const *, Farm const *, SpriteWorkerActionServices *) asm("GetSpriteWorkTargetCoordinates");
EC Vec2 GetSpriteWorkTargetCoordinates(SpriteWorkerActionTarget const *, Farm *, SpriteWorkerActionServices *);
EC void StartSpriteWorkerEffect(void *, u32, i32, i32);
EC u32 RollEntityMovementRandom(u32);
EC u8 const gSpriteWorkerTaskExperienceChances[] asm("gUnk_080F1496");
EC void ConstructSpriteWorkerFoodProduct(Product *, u32) asm("__7ProductG4Food");
inline u32 GetSpriteWorkerHarvestFoodArgument(Food const * food)
{
    register u32 first asm("r1") = reinterpret_cast<u8 const *>(food)[0];
    register u32 low asm("r0");
    asm("mov %0, sp\n\tadd %0, %2" : "=l"(low)
        : "l"(first), "I"(offsetof(SpriteWorkerActionScratch, location) + 1));
    low = *reinterpret_cast<u8 const *>(low);
    low = (low << 8) | first;
    register u32 high asm("r1");
    asm("mov %0, sp\n\tadd %0, %2" : "=l"(high)
        : "l"(low), "I"(offsetof(SpriteWorkerActionScratch, location) + 2));
    high = *reinterpret_cast<u8 const *>(high);
    high = (high << 16) | low;
    return high;
}
inline u32 GetSpriteWorkerWorkFoodArgument(Food const * food)
{
    register u32 first asm("r1") = reinterpret_cast<u8 const *>(food)[0];
    register u32 low asm("r0");
    asm("mov %0, sp\n\tadd %0, %2" : "=l"(low)
        : "l"(first), "I"(offsetof(SpriteWorkerActionScratch, work) + 1));
    low = *reinterpret_cast<u8 const *>(low);
    low = (low << 8) | first;
    register u32 high asm("r1");
    asm("mov %0, sp\n\tadd %0, %2" : "=l"(high)
        : "l"(low), "I"(offsetof(SpriteWorkerActionScratch, work) + 2));
    high = *reinterpret_cast<u8 const *>(high);
    high = (high << 16) | low;
    return high;
}
EC u32 IsSpriteWorkerHarvestEmptyRaw(RucksackItem const *) asm("IsEmpty__C12RucksackItem");
EC bool CompleteSpriteWorkerTarget(SpriteWorkerActionEntity *) NPC_SIDE_CODE(0803436C);
EC bool CompleteSpriteWorkerTarget(SpriteWorkerActionEntity * self)
{
    SpriteWorkerActionScratch scratch;
    scratch.owner = self;
    register SpriteWorkerActionServices * initial_services asm("r0") = self->services;
    asm("" : "+l"(initial_services));
    scratch.services = initial_services;
    asm("" : "+m"(scratch.owner));
    register u8 * sprite_address asm("r3") = &scratch.owner->sprite;
    asm("" : "+l"(sprite_address));
    register u32 sprite asm("r1") = *sprite_address;
    asm("" : "+l"(sprite));
    asm("" : "+m"(scratch.owner));
    register SpriteWorkerActionEntity * owner asm("r2") = scratch.owner;
    asm("" : "+l"(owner));
    register SpriteWorkerActionSlots * slots asm("r0") = owner->slots;
    asm("" : "+l"(slots));
    register u32 target_offset asm("r1") = sprite * sizeof(SpriteWorkerActionTarget);
    asm("" : "+l"(target_offset));
    register SpriteWorkerActionTarget * target_output asm("r2") = &scratch.target;
    asm("" : "+l"(target_output));
    register SpriteWorkerActionTarget const * target_input asm("r1") =
        reinterpret_cast<SpriteWorkerActionTarget const *>(reinterpret_cast<u8 const *>(slots) + target_offset);
    asm("" : "+l"(target_input));
    asm volatile("ldmia %1!, {r4, r5}\n\tstmia %0!, {r4, r5}"
        : "+l"(target_output), "+l"(target_input) : : "r4", "r5", "memory");
    ClearNpcEventSlot(slots, *sprite_address);
    register Farm * target_farm asm("r1") = scratch.owner->farm;
    asm("" : "+l"(target_farm));
    register SpriteWorkerActionTarget const * current_target asm("r0") = &scratch.target;
    asm("" : "+l"(current_target));
    register SpriteWorkerActionServices * current_services asm("r2") = scratch.services;
    asm("" : "+l"(current_services));
    register SpriteWorkerActionEntity * effect_owner asm("r1");
    register void * effects asm("r5");
    if (!CanSpriteWorkerCompleteTarget(current_target, target_farm, current_services))
        goto invalid_target;
    effect_owner = scratch.owner;
    asm("" : "+l"(effect_owner));
    effects = effect_owner->effects;
    asm("" : "+l"(effects));
    if (effects != nullptr)
    {
        register Farm * coordinate_farm asm("r2") = effect_owner->farm;
        asm("" : "+l"(coordinate_farm));
        register Vec2 * coordinates asm("r4") = &scratch.coordinates;
        asm("" : "+l"(coordinates));
        register Vec2 * coordinate_output asm("r0") = coordinates;
        asm("" : "+l"(coordinate_output));
        register SpriteWorkerActionTarget const * coordinate_target asm("r1") = &scratch.target;
        asm("" : "+l"(coordinate_target));
        register SpriteWorkerActionServices * coordinate_services asm("r3") = scratch.services;
        asm("" : "+l"(coordinate_services));
        ReadSpriteWorkerTargetCoordinates(coordinate_output, coordinate_target, coordinate_farm, coordinate_services);
        switch (scratch.target.kind)
        {
        case 3:
            coordinates->y -= 24;
            break;
        case 4:
        {
            register i32 original_y asm("r2") = coordinates->y;
            asm("" : "+l"(original_y));
            register u32 target_index asm("r0") = scratch.target.index;
            asm("" : "+l"(target_index));
            register u32 index_mask asm("r1") = 7;
            asm("" : "+l"(index_mask));
            target_index &= index_mask;
            asm("" : "+l"(target_index));
            register i32 y asm("r1") = original_y;
            asm("" : "+l"(y));
            y += 24;
            if (target_index <= 3)
                y -= 56;
            coordinates->y = y;
            break;
        }
        case 5:
            coordinates->y -= 40;
            break;
        }
        register u32 effect_sprite asm("r1") = scratch.owner->sprite;
        asm("" : "+l"(effect_sprite));
        register i32 effect_x asm("r2") = coordinates->x;
        asm("" : "+l"(effect_x));
        register Vec2 * y_coordinates asm("r0");
        asm("add %0, sp, %1" : "=l"(y_coordinates) : "I"(offsetof(SpriteWorkerActionScratch, coordinates)));
        register u32 y_offset asm("r4") = offsetof(Vec2, y);
        asm("" : "+l"(y_offset));
        register i32 effect_y asm("r3");
        asm("ldrsh %0, [%1, %2]" : "=l"(effect_y) : "l"(y_coordinates), "l"(y_offset) : "memory");
        StartSpriteWorkerEffect(effects, effect_sprite, effect_x, effect_y);
    }
    register HarvestSprite::Task task asm("r6");
    register u8 * task_work asm("r8");
    u32 feed_index;
    SpriteWorkerRefreshFeed refresh_feed;
    register SpriteWorkerActionServices * feed_game asm("r4");
    switch (scratch.target.kind)
    {
    case 0:
        goto invalid_target;
    case 1:
    {
        register SpriteWorkerActionServices * water_services asm("r5") = scratch.services;
        asm("" : "+l"(water_services));
        register SpriteWorkerActionServicesMethods * water_methods asm("r5") = water_services->methods;
        asm("" : "+l"(water_methods));
        register u8 * water_method_address asm("r9") = reinterpret_cast<u8 *>(water_methods);
        asm("" : "+h"(water_method_address));
        register u32 water_method_offset asm("r0") = offsetof(SpriteWorkerActionServicesMethods, water_plot);
        asm("" : "+l"(water_method_offset));
        water_method_address += water_method_offset;
        asm("" : "+h"(water_method_address));
        register i32 plot_x asm("r6");
        register u32 saved_y asm("r8");
        {
            register SpriteWorkerActionEntity * plot_worker asm("r1") = scratch.owner;
            asm("" : "+l"(plot_worker));
            register i32 plot_y asm("r4");
            asm("movs r2, %3\n\tldrsh %0, [%2, r2]\n\tmovs r5, %4\n\tldrsh %1, [%2, r5]"
                : "=l"(plot_x), "=l"(plot_y) : "l"(plot_worker),
                    "I"(offsetof(SpriteWorkerActionEntity, x)), "I"(offsetof(SpriteWorkerActionEntity, y))
                : "r2", "r5");
            saved_y = plot_y;
            asm("" : : "h"(saved_y));
        }
        register Location * location asm("r4");
        asm("add %0, sp, %1" : "=l"(location) : "I"(offsetof(SpriteWorkerActionScratch, work)));
        new (location) Location;
        register u32 map_id asm("r2") = 2;
        asm("" : : "l"(map_id));
        location->map = map_id;
        register u32 partial_byte asm("r2");
        register u32 coordinate_mask asm("r10");
        asm volatile(
            "lsl %0, %0, #16\n\t"
            "lsr r1, %0, #16\n\t"
            "mov r0, %6\n\t"
            "mov %2, r0\n\t"
            "and r1, r0\n\t"
            "lsl r1, r1, #2\n\t"
            "ldrb r5, [%3, %4]\n\t"
            "mov %1, %5\n\t"
            "add r0, %1, #0\n\t"
            "and r0, r5\n\t"
            "orr r0, r1\n\t"
            "strb r0, [%3, %4]"
            : "+l"(plot_x), "=l"(partial_byte), "=h"(coordinate_mask)
            : "l"(location), "I"(1), "I"(3), "I"(63)
            : "r0", "r1", "r5", "cc", "memory");
        register u32 word_mask asm("r3") = ~1023u;
        asm volatile(
            "lsr %0, %0, #22\n\t"
            "ldrh r1, [%1, %3]\n\t"
            "add r0, %2, #0\n\t"
            "and r0, r1\n\t"
            "orr r0, %0\n\t"
            "strh r0, [%1, %3]"
            : "+l"(plot_x)
            : "l"(location), "l"(word_mask), "I"(2)
            : "r0", "r1", "cc", "memory");
        asm volatile(
            "mov r1, %0\n\t"
            "lsl r1, r1, #16\n\t"
            "mov %0, r1\n\t"
            "lsr r0, r1, #16\n\t"
            "mov r5, %3\n\t"
            "and r0, r5\n\t"
            "lsl r0, r0, #2\n\t"
            "ldrb r1, [%2, %4]\n\t"
            "and %1, r1\n\t"
            "orr %1, r0\n\t"
            "strb %1, [%2, %4]"
            : "+h"(saved_y), "+l"(partial_byte)
            : "l"(location), "h"(coordinate_mask), "I"(3)
            : "r0", "r1", "r5", "cc", "memory");
        asm volatile(
            "mov r0, %0\n\t"
            "lsr r0, r0, #22\n\t"
            "mov %0, r0\n\t"
            "ldrh r0, [%2, %3]\n\t"
            "and %1, r0\n\t"
            "mov r1, %0\n\t"
            "orr %1, r1\n\t"
            "strh %1, [%2, %3]"
            : "+h"(saved_y), "+l"(word_mask)
            : "l"(location), "I"(4)
            : "r0", "r1", "cc", "memory");
        register SpriteWorkerWaterPlot * water_slot asm("r5") = reinterpret_cast<SpriteWorkerWaterPlot *>(water_method_address);
        asm("" : : "l"(water_slot));
        register SpriteWorkerWaterPlot water_function asm("r2") = *water_slot;
        asm("" : : "l"(water_function));
        water_function(scratch.services, location);
        task = HarvestSprite::TASK_WATER;
        task_work = reinterpret_cast<u8 *>(location);
        break;
    }
    case 2:
    {
        register RucksackItem * item asm("r9");
        register RucksackItem * item_output asm("r0");
        asm("add %0, sp, %2\n\tmov %1, %0"
            : "=l"(item_output), "=h"(item)
            : "I"(offsetof(SpriteWorkerActionScratch, work)) : "memory");
        new (item_output) RucksackItem;
        register SpriteWorkerActionServices * harvest_services asm("r1") = scratch.services;
        asm("" : "+l"(harvest_services));
        register SpriteWorkerActionServicesMethods * harvest_methods asm("r1") = harvest_services->methods;
        asm("" : "+l"(harvest_methods));
        register u8 * harvest_method_address asm("r8") = reinterpret_cast<u8 *>(harvest_methods);
        asm("" : "+h"(harvest_method_address));
        register u32 harvest_method_offset asm("r2") = offsetof(SpriteWorkerActionServicesMethods, harvest_plot);
        asm("" : "+l"(harvest_method_offset));
        harvest_method_address += harvest_method_offset;
        asm("" : "+h"(harvest_method_address));
        register SpriteWorkerActionEntity * plot_worker asm("r4") = scratch.owner;
        asm("" : "+l"(plot_worker));
        register i32 plot_x asm("r5");
        register i32 plot_y asm("r6");
        asm("movs r0, %3\n\tldrsh %0, [%2, r0]\n\tmovs r1, %4\n\tldrsh %1, [%2, r1]"
            : "=l"(plot_x), "=l"(plot_y) : "l"(plot_worker),
                "I"(offsetof(SpriteWorkerActionEntity, x)), "I"(offsetof(SpriteWorkerActionEntity, y))
            : "r0", "r1");
        Location * location = reinterpret_cast<Location *>(scratch.location);
        new (reinterpret_cast<SpriteWorkerActionLocationMap *>(location)) SpriteWorkerActionLocationMap(2);
        register u32 coordinate_mask asm("r10");
        register u32 partial_byte asm("r2");
        register u32 word_mask asm("r3") = 0xFFFFFC00;
        asm volatile(
            "lsl %0, %0, #16\n\t"
            "lsr r1, %0, #16\n\t"
            "mov %1, %4\n\t"
            "mov %2, %1\n\t"
            "and r1, %1\n\t"
            "lsl r1, r1, #2\n\t"
            "ldrb r4, [%3, %5]\n\t"
            "mov %1, %6\n\t"
            "add r0, %1, #0\n\t"
            "and r0, r4\n\t"
            "orr r0, r1\n\t"
            "strb r0, [%3, %5]"
            : "+l"(plot_x), "=l"(partial_byte), "=h"(coordinate_mask)
            : "l"(location), "I"(63), "I"(1), "I"(3)
            : "r0", "r1", "r4", "cc", "memory");
        asm volatile(
            "lsr %0, %0, #22\n\t"
            "ldrh r1, [%1, %3]\n\t"
            "mov r0, %2\n\t"
            "and r0, r1\n\t"
            "orr r0, %0\n\t"
            "strh r0, [%1, %3]"
            : "+l"(plot_x)
            : "l"(location), "l"(word_mask), "I"(2)
            : "r0", "r1", "cc", "memory");
        asm volatile(
            "lsl %0, %0, #16\n\t"
            "lsr r0, %0, #16\n\t"
            "mov r4, %4\n\t"
            "and r0, r4\n\t"
            "lsl r0, r0, #2\n\t"
            "ldrb r1, [%3, %5]\n\t"
            "and %1, r1\n\t"
            "orr %1, r0\n\t"
            "strb %1, [%3, %5]\n\t"
            "lsr %0, %0, #22\n\t"
            "ldrh r0, [%3, %6]\n\t"
            "and %2, r0\n\t"
            "orr %2, %0\n\t"
            "strh %2, [%3, %6]"
            : "+l"(plot_y), "+l"(partial_byte), "+l"(word_mask)
            : "l"(location), "h"(coordinate_mask), "I"(3), "I"(4)
            : "r0", "r1", "r4", "cc", "memory");
        register SpriteWorkerHarvestPlot * harvest_slot asm("r5") = reinterpret_cast<SpriteWorkerHarvestPlot *>(harvest_method_address);
        asm("" : : "l"(harvest_slot));
        register SpriteWorkerHarvestPlot harvest_function asm("r3") = *harvest_slot;
        asm("" : : "l"(harvest_function));
        harvest_function(scratch.services, location, item);
        register u32 empty asm("r0") = IsSpriteWorkerHarvestEmptyRaw(item);
        register RucksackItem * active_item asm("r8");
        asm("lsl %0, %0, #24\n\tmov %1, %2"
            : "+l"(empty), "=h"(active_item) : "h"(item) : "cc");
        if (empty != 0)
            goto invalid_target;
        switch (active_item->GetKind())
        {
        case RucksackItem::KIND_FOOD:
        {
            register SpriteWorkerActionServices * ship_services asm("r0") = scratch.services;
            register SpriteWorkerActionServicesMethods * ship_methods asm("r4") = ship_services->methods;
            register SpriteWorkerShipProduct * ship asm("r4");
            asm("mov r1, %2\n\tlsl r1, r1, #1\n\tadd %0, %1, r1"
                : "=l"(ship) : "l"(ship_methods), "I"(offsetof(SpriteWorkerActionServicesMethods, ship_product) / 2)
                : "r1", "cc");
            Food * food = reinterpret_cast<Food *>(scratch.location);
            register Product * product asm("r5") = reinterpret_cast<Product *>(&scratch.products[0]);
            asm("" : : "l"(product));
            ReadSpriteWorkerHarvestFood(food, active_item);
            ConstructSpriteWorkerFoodProduct(product, GetSpriteWorkerHarvestFoodArgument(food));
            register SpriteWorkerShipProduct ship_function asm("r2") = *ship;
            ship_function(scratch.services, product);
            break;
        }
        case RucksackItem::KIND_ARTICLE:
        {
            register SpriteWorkerActionServices * ship_services asm("r2") = scratch.services;
            register SpriteWorkerActionServicesMethods * ship_methods asm("r4") = ship_services->methods;
            register SpriteWorkerShipProduct * ship asm("r4");
            asm("mov r5, %2\n\tlsl r5, r5, #1\n\tadd %0, %1, r5"
                : "=l"(ship) : "l"(ship_methods), "I"(offsetof(SpriteWorkerActionServicesMethods, ship_product) / 2)
                : "r5", "cc");
            Product * product = reinterpret_cast<Product *>(&scratch.products[1]);
            new (product) Product(active_item->GetArticle());
            register SpriteWorkerShipProduct ship_function asm("r2") = *ship;
            ship_function(scratch.services, product);
            break;
        }
        default:
            goto invalid_target;
        }
        task = HarvestSprite::TASK_HARVEST;
        task_work = reinterpret_cast<u8 *>(active_item);
        break;
    }
    case 3:
    {
        register SpriteWorkerActionEntity * first_owner asm("r1") = scratch.owner;
        asm("" : "+l"(first_owner));
        first_owner->farm->coop.SubtractStoredBushels(1);
        register SpriteWorkerActionEntity * second_owner asm("r2") = scratch.owner;
        asm("" : "+l"(second_owner));
        second_owner->farm->coop.SetEntBushel(scratch.target.index);
        feed_game = scratch.services;
        asm("" : "+l"(feed_game));
        register SpriteWorkerActionServicesMethods * feed_methods asm("r0") = feed_game->methods;
        asm("" : "+l"(feed_methods));
        register SpriteWorkerRefreshFeed * feed_slot asm("r0") = &feed_methods->refresh_coop_feed;
        asm("" : "+l"(feed_slot));
        feed_index = scratch.target.index;
        refresh_feed = *feed_slot;
        asm("" : : "l"(refresh_feed), "l"(feed_index));
        goto refresh_animal_feed;
    }
    case 4:
    {
        register SpriteWorkerActionEntity * first_owner asm("r1") = scratch.owner;
        asm("" : "+l"(first_owner));
        first_owner->farm->barn.SubtractStoredBushels(1);
        register SpriteWorkerActionEntity * second_owner asm("r2") = scratch.owner;
        asm("" : "+l"(second_owner));
        second_owner->farm->barn.SetBushelForStall(scratch.target.index);
        feed_game = scratch.services;
        asm("" : "+l"(feed_game));
        register SpriteWorkerActionServicesMethods * feed_methods asm("r0") = feed_game->methods;
        asm("" : "+l"(feed_methods));
        register SpriteWorkerRefreshFeed * feed_slot asm("r0") = &feed_methods->refresh_barn_feed;
        asm("" : "+l"(feed_slot));
        feed_index = scratch.target.index;
        refresh_feed = *feed_slot;
        asm("" : : "l"(refresh_feed), "l"(feed_index));
        goto refresh_animal_feed;
    }
    case 5:
    {
        register SpriteWorkerActionEntity * first_owner asm("r1") = scratch.owner;
        asm("" : "+l"(first_owner));
        first_owner->farm->barn.SubtractStoredBushels(1);
        register SpriteWorkerActionEntity * second_owner asm("r2") = scratch.owner;
        asm("" : "+l"(second_owner));
        second_owner->farm->barn.SetBushelForPregnancyStall(scratch.target.index);
        feed_game = scratch.services;
        asm("" : "+l"(feed_game));
        register SpriteWorkerActionServicesMethods * feed_methods asm("r2") = feed_game->methods;
        asm("" : "+l"(feed_methods));
        register SpriteWorkerRefreshFeed * feed_slot asm("r2") = &feed_methods->refresh_barn_feed;
        asm("" : "+l"(feed_slot));
        register u32 loaded_index asm("r1");
        asm("mov r0, sp\n\tldrb %0, [r0, %1]" : "=l"(loaded_index)
            : "I"(offsetof(SpriteWorkerActionTarget, index)) : "r0", "memory");
        feed_index = loaded_index + 16;
        refresh_feed = *feed_slot;
        asm("" : : "l"(refresh_feed), "l"(feed_index));
        goto refresh_animal_feed;
    }
    refresh_animal_feed:
    {
        refresh_feed(feed_game, feed_index);
        task = HarvestSprite::TASK_ANIMALS;
        register u8 * feed_work asm("r5");
        asm("add %0, sp, %1" : "=l"(feed_work) : "I"(offsetof(SpriteWorkerActionScratch, work)));
        task_work = feed_work;
        break;
    }
    case 6:
    {
        register u32 actor_index asm("r1") = scratch.target.index;
        asm("" : "+l"(actor_index));
        actor_index += 54;
        asm("" : "+l"(actor_index));
        register SpriteWorkerActionServices * actor_services asm("r2") = scratch.services;
        asm("" : "+l"(actor_services));
        register SpriteWorkerActionServicesMethods * actor_methods asm("r0") = actor_services->methods;
        asm("" : "+l"(actor_methods));
        register SpriteWorkerGetActor get_actor asm("r2") = actor_methods->get_actor;
        asm("" : "+l"(get_actor));
        SpriteWorkerActionAnimal * animal = get_actor(scratch.services, actor_index);
        if (animal == nullptr)
            goto invalid_target;
        if (animal->methods->needs_brushing(animal))
            animal->methods->brush(animal);
        register u32 needs_milk asm("r0") = animal->methods->needs_milking(animal) << 24;
        register u8 * milk_work asm("r4");
        asm("add %0, sp, %1" : "=l"(milk_work) : "I"(offsetof(SpriteWorkerActionScratch, work)));
        task_work = milk_work;
        if (needs_milk != 0)
        {
            u32 quality = animal->methods->milk(animal);
            u32 food_id = 28;
            switch (quality)
            {
            case 0: food_id = 28; break;
            case 1: food_id = 29; break;
            case 2: food_id = 30; break;
            case 3: food_id = 31; break;
            case 4: food_id = 32; break;
            case 5: food_id = 33; break;
            }
            register SpriteWorkerActionServices * ship_services asm("r5") = scratch.services;
            register SpriteWorkerActionServicesMethods * ship_methods asm("r4") = ship_services->methods;
            register SpriteWorkerShipProduct * ship asm("r4");
            asm("mov r0, %2\n\tlsl r0, r0, #1\n\tadd %0, %1, r0"
                : "=l"(ship) : "l"(ship_methods), "I"(offsetof(SpriteWorkerActionServicesMethods, ship_product) / 2)
                : "r0", "cc");
            Product * product = reinterpret_cast<Product *>(&scratch.products[2]);
            register Food * milk asm("r5");
            asm("add %0, sp, %1" : "=l"(milk) : "I"(offsetof(SpriteWorkerActionScratch, work)));
            new (milk) Food(food_id);
            ConstructSpriteWorkerFoodProduct(product, GetSpriteWorkerWorkFoodArgument(milk));
            register SpriteWorkerShipProduct ship_function asm("r2") = *ship;
            ship_function(scratch.services, product);
            task_work = reinterpret_cast<u8 *>(milk);
        }
        if (animal->methods->needs_shearing(animal))
        {
            u32 quality = animal->methods->shear(animal);
            u32 article_id = 5;
            switch (quality)
            {
            case 0: article_id = 5; break;
            case 1: article_id = 6; break;
            case 2: article_id = 7; break;
            case 3: article_id = 8; break;
            case 4: article_id = 9; break;
            case 5: article_id = 10; break;
            }
            register SpriteWorkerActionServices * ship_services asm("r2") = scratch.services;
            register SpriteWorkerActionServicesMethods * ship_methods asm("r5") = ship_services->methods;
            register SpriteWorkerShipProduct * ship asm("r5");
            asm("mov r4, %2\n\tlsl r4, r4, #1\n\tadd %0, %1, r4"
                : "=l"(ship) : "l"(ship_methods), "I"(offsetof(SpriteWorkerActionServicesMethods, ship_product) / 2)
                : "r4", "cc");
            Product * product = reinterpret_cast<Product *>(&scratch.products[3]);
            Article * wool = reinterpret_cast<Article *>(&scratch.products[4]);
            new (wool) Article(article_id);
            new (product) Product(*wool);
            register SpriteWorkerShipProduct ship_function asm("r2") = *ship;
            ship_function(scratch.services, product);
        }
        animal->methods->set_task_cooldown(animal, 60);
        task = HarvestSprite::TASK_ANIMALS;
        break;
    }
    case 7:
    {
        register u32 actor_index asm("r1") = scratch.target.index;
        asm("" : "+l"(actor_index));
        actor_index += 46;
        asm("" : "+l"(actor_index));
        register SpriteWorkerActionServices * actor_services asm("r5") = scratch.services;
        asm("" : "+l"(actor_services));
        register SpriteWorkerActionServicesMethods * actor_methods asm("r0") = actor_services->methods;
        asm("" : "+l"(actor_methods));
        register SpriteWorkerGetActor get_actor asm("r2") = actor_methods->get_actor;
        asm("" : "+l"(get_actor));
        SpriteWorkerActionAnimal * animal = get_actor(actor_services, actor_index);
        if (animal == nullptr)
            goto invalid_target;
        if (animal->methods->needs_brushing(animal))
            animal->methods->brush(animal);
        animal->methods->set_task_cooldown(animal, 60);
        task = HarvestSprite::TASK_ANIMALS;
        register u8 * chicken_work asm("r0");
        asm("add %0, sp, %1" : "=l"(chicken_work) : "I"(offsetof(SpriteWorkerActionScratch, work)));
        task_work = chicken_work;
        break;
    }
    case 8:
    {
        u32 actor = scratch.target.index + 76;
        register Coop * egg_coop asm("r0");
        asm("ldr r2, [sp, %1]\n\tldr %0, [r2, %2]\n\tmov r5, %3\n\tlsl r5, r5, #2\n\tadd %0, %0, r5"
            : "=l"(egg_coop)
            : "I"(offsetof(SpriteWorkerActionScratch, owner)), "I"(offsetof(SpriteWorkerActionEntity, farm)),
                "I"(offsetof(Farm, coop) / 4), "m"(scratch.owner)
            : "r2", "r5", "cc");
        Coop::Egg const * egg = egg_coop->GetEgg(scratch.target.index);
        if (egg == nullptr)
            goto invalid_target;
        register u32 quality asm("r0");
        asm("ldrb %0, [%1, %2]\n\tlsl %0, %0, #29\n\tlsr %0, %0, #29"
            : "=l"(quality) : "l"(egg), "I"(sizeof(Location)) : "cc");
        u32 food_id = 15;
        switch (quality)
        {
        case 0: food_id = 15; break;
        case 1: food_id = 16; break;
        case 2: food_id = 17; break;
        case 3: food_id = 18; break;
        case 4: food_id = 19; break;
        case 5: food_id = 20; break;
        }
        register SpriteWorkerActionServices * egg_services asm("r0");
        asm("ldr r1, [sp, %1]\n\tldr %0, [r1, %2]" : "=l"(egg_services)
            : "I"(offsetof(SpriteWorkerActionScratch, owner)), "I"(offsetof(SpriteWorkerActionEntity, services)), "m"(scratch.owner)
            : "r1");
        egg_services->methods->remove_actor(egg_services, actor);
        register Coop * empty_coop asm("r0");
        asm("ldr r2, [sp, %1]\n\tldr %0, [r2, %2]\n\tmov r4, %3\n\tlsl r4, r4, #2\n\tadd %0, %0, r4"
            : "=l"(empty_coop)
            : "I"(offsetof(SpriteWorkerActionScratch, owner)), "I"(offsetof(SpriteWorkerActionEntity, farm)),
                "I"(offsetof(Farm, coop) / 4), "m"(scratch.owner)
            : "r2", "r4", "cc");
        empty_coop->method_0800C9B8(scratch.target.index);
        register SpriteWorkerActionServices * ship_services asm("r5") = scratch.services;
        register SpriteWorkerActionServicesMethods * ship_methods asm("r4") = ship_services->methods;
        register SpriteWorkerShipProduct * ship asm("r4");
        asm("mov r0, %2\n\tlsl r0, r0, #1\n\tadd %0, %1, r0"
            : "=l"(ship) : "l"(ship_methods), "I"(offsetof(SpriteWorkerActionServicesMethods, ship_product) / 2)
            : "r0", "cc");
        Product * product = reinterpret_cast<Product *>(&scratch.products[5]);
        Food * food = reinterpret_cast<Food *>(scratch.work);
        new (food) Food(food_id);
        ConstructSpriteWorkerFoodProduct(product, GetSpriteWorkerWorkFoodArgument(food));
        register SpriteWorkerShipProduct ship_function asm("r2") = *ship;
        ship_function(scratch.services, product);
        task = HarvestSprite::TASK_ANIMALS;
        task_work = reinterpret_cast<u8 *>(scratch.work);
        break;
    }
    default:
    invalid_target:
        return false;
    }
    register u8 const * chance_source asm("r1") = gSpriteWorkerTaskExperienceChances;
    asm("" : : "l"(chance_source));
    memcpy(task_work, chance_source, 3);
    if (task != HarvestSprite::TASK_NONE && RollEntityMovementRandom(200) < task_work[task])
    {
        register SpriteWorkerActionEntity * experience_owner asm("r4") = scratch.owner;
        asm("" : : "l"(experience_owner));
        experience_owner->record->AddTaskExp(task, 1);
    }
    return true;
}
