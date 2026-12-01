#include "farm.hh"

#define NPC_SIDE_CODE(address) SECTION(".text.npc_side." #address)

struct ALIGN(4) WorkerFeedTarget
{
    u32 kind : 4;
    u32 flags : 4;
    u8 index;
    u8 row;
    u8 reserved;
    u32 extra;
};
struct WorkerFeedActor;
struct WorkerFeedActorMethods
{
    STRUCT_PAD(0x00, 0x50);
    bool (*needs_brushing)(WorkerFeedActor *);
    bool (*needs_milking)(WorkerFeedActor *);
    bool (*needs_shearing)(WorkerFeedActor *);
};
struct WorkerFeedActor
{
    void * services;
    u16 map;
    u16 reserved;
    u16 x_fraction;
    i16 x;
    u16 y_fraction;
    i16 y;
    void * renderer;
    WorkerFeedActorMethods * methods;
};
struct WorkerFeedServices;
struct WorkerFeedMethods
{
    STRUCT_PAD(0x00, 0x44);
    WorkerFeedActor * (*get_actor)(WorkerFeedServices *, u32);
};
struct WorkerFeedServices
{
    WorkerFeedMethods * methods;
};
struct ALIGN(4) WorkerFeedPoint
{
    i16 x, y;
};
struct WorkerFeedSelectionFrame
{
    WorkerFeedTarget best;
    WorkerFeedTarget candidate;
    WorkerFeedPoint pregnancy_result, pregnancy_point;
    WorkerFeedPoint barn_result, barn_point;
    WorkerFeedPoint coop_result, coop_point;
    WorkerFeedTarget * output;
    Farm * farm;
    i32 map;
    u32 distance;
    u32 pregnancy_supplied;
    u32 barn_capacity;
    u32 coop_capacity;
    WorkerFeedPoint const * volatile point;
};
typedef char WorkerFeedSelectionFrameSize[sizeof(WorkerFeedSelectionFrame) == 0x48 ? 1 : -1];

EC bool HasReservedFeedTarget(WorkerFeedTarget const *, WorkerFeedTarget const *) asm("HasNpcEventSlot");
EC void ReadPregnancyFeedPoint(WorkerFeedPoint *, Barn const *, u32) asm("method_0800D0C0__C4BarnUi");
EC void ReadBarnFeedPoint(WorkerFeedPoint *, Barn const *, u32) asm("method_0800D074__C4BarnUi");
EC void ReadCoopFeedPoint(WorkerFeedPoint *, Coop const *, u32) asm("method_0800C6F0__C4CoopUi");

inline u32 PregnancyFeedDistance(WorkerFeedPoint const * input_point, i32 x, i32 y)
{
    register WorkerFeedPoint const * point asm("r3") = input_point;
    asm("" : "+l"(point));
    register i32 dx asm("r1");
    asm("mov r0, %2\n\tldrsh %0, [%1, r0]" : "=l"(dx)
        : "l"(point), "I"(offsetof(WorkerFeedPoint, x)), "m"(*point) : "r0");
    register i32 origin_x asm("r2") = x;
    asm("" : "+l"(origin_x));
    dx -= origin_x;
    register i32 dy asm("r0");
    asm("mov r2, %2\n\tldrsh %0, [%1, r2]" : "=l"(dy)
        : "l"(point), "I"(offsetof(WorkerFeedPoint, y)), "m"(*point) : "r2");
    register i32 origin_y asm("r3") = y;
    asm("" : "+l"(origin_y));
    dy -= origin_y;
    register i32 square_x asm("r2") = dx;
    asm("" : "+l"(square_x));
    square_x *= dx;
    asm("" : "+l"(square_x));
    dx = square_x;
    asm("" : "+l"(dx));
    register i32 square_y asm("r3") = dy;
    asm("" : "+l"(square_y));
    square_y *= dy;
    asm("" : "+l"(square_y));
    dy = square_y;
    asm("" : "+l"(dy));
    return dx + dy;
}
inline u32 BarnFeedDistance(WorkerFeedPoint const * input_point, i32 x, i32 y)
{
    register WorkerFeedPoint const * point asm("r3") = input_point;
    asm("" : "+l"(point));
    register i32 dx asm("r1");
    asm("mov r6, %2\n\tldrsh %0, [%1, r6]" : "=l"(dx)
        : "l"(point), "I"(offsetof(WorkerFeedPoint, x)), "m"(*point) : "r6");
    register i32 origin_x asm("r0") = x;
    asm("" : "+l"(origin_x));
    dx -= origin_x;
    register i32 dy asm("r0");
    asm("mov r2, %2\n\tldrsh %0, [%1, r2]" : "=l"(dy)
        : "l"(point), "I"(offsetof(WorkerFeedPoint, y)), "m"(*point) : "r2");
    register i32 origin_y asm("r3") = y;
    asm("" : "+l"(origin_y));
    dy -= origin_y;
    register i32 square_x asm("r6") = dx;
    asm("" : "+l"(square_x));
    square_x *= dx;
    asm("" : "+l"(square_x));
    dx = square_x;
    asm("" : "+l"(dx));
    register i32 square_y asm("r2") = dy;
    asm("" : "+l"(square_y));
    square_y *= dy;
    asm("" : "+l"(square_y));
    dy = square_y;
    asm("" : "+l"(dy));
    return dx + dy;
}
inline u32 CoopFeedDistance(WorkerFeedPoint const * volatile const & input_point, i32 const & x, i32 const & y)
{
    register WorkerFeedPoint const * point asm("r2");
    asm("ldr %0, %1" : "=l"(point) : "m"(input_point));
    register i32 dx asm("r1");
    asm("mov r3, %2\n\tldrsh %0, [%1, r3]" : "=l"(dx)
        : "l"(point), "I"(offsetof(WorkerFeedPoint, x)), "m"(*point) : "r3");
    register i32 origin_x asm("r6");
    asm("ldr %0, %1" : "=l"(origin_x) : "m"(x));
    dx -= origin_x;
    register i32 dy asm("r0");
    asm("mov r3, %2\n\tldrsh %0, [%1, r3]" : "=l"(dy)
        : "l"(point), "I"(offsetof(WorkerFeedPoint, y)), "m"(*point) : "r3");
    register i32 origin_y asm("r6");
    asm("ldr %0, %1" : "=l"(origin_y) : "m"(y));
    dy -= origin_y;
    register i32 square_x asm("r2");
    asm("add %0, %1, #0" : "=l"(square_x) : "l"(dx));
    square_x *= dx;
    asm("add %0, %1, #0" : "=l"(dx) : "l"(square_x));
    register i32 square_y asm("r3");
    asm("add %0, %1, #0" : "=l"(square_y) : "l"(dy));
    square_y *= dy;
    asm("add %0, %1, #0" : "=l"(dy) : "l"(square_y));
    return dx + dy;
}

inline void CopyFeedTarget(WorkerFeedTarget & output, WorkerFeedTarget const & input)
{
    register WorkerFeedTarget * destination asm("r1") = &output;
    register WorkerFeedTarget const * source asm("r0") = &input;
    asm volatile("ldmia %1!, {r2, r3}\n\tstmia %0!, {r2, r3}" : "+l"(destination), "+l"(source) : : "r2", "r3", "memory");
}
inline void CopyFeedSlotTarget(WorkerFeedTarget & output, WorkerFeedTarget const & input)
{
    register WorkerFeedTarget * destination asm("r1") = &output;
    register WorkerFeedTarget const * source asm("r0") = &input;
    asm volatile("ldmia %1!, {r3, r6}\n\tstmia %0!, {r3, r6}" : "+l"(destination), "+l"(source) : : "r3", "r6", "memory");
}
inline void CopyFeedOutput(WorkerFeedTarget & output, WorkerFeedTarget const & input)
{
    register WorkerFeedTarget * destination asm("r1") = &output;
    register WorkerFeedTarget const * source asm("r0") = &input;
    asm volatile("ldmia %1!, {r2, r6}\n\tstmia %0!, {r2, r6}" : "+l"(destination), "+l"(source) : : "r2", "r6", "memory");
}
#define SetPregnancyFeedTargetKind(target, kind) \
    asm volatile("ldrb r1, [%0]\n\tmov r0, %2\n\tneg r0, r0\n\tand r0, r1\n\tmov r1, %1\n\torr r0, r1\n\tstrb r0, [%0]" \
        : : "l"(target), "I"(kind), "I"(16) : "r0", "r1", "cc", "memory")
#define SetFeedingSlotTargetKind(target, kind, mask) \
    asm volatile("ldrb r1, [%0]\n\tmov r0, %2\n\tand r0, r1\n\tmov r1, %1\n\torr r0, r1\n\tstrb r0, [%0]" \
        : : "l"(target), "I"(kind), "h"(mask) : "r0", "r1", "cc", "memory")
#define SetAnimalFeedTargetKind(target, kind, mask) \
    asm volatile("ldrb r1, [%1]\n\tmov r0, %0\n\tand r0, r1\n\tmov r1, %2\n\torr r0, r1\n\tstrb r0, [%1]" \
        : "+l"(mask) : "l"(target), "I"(kind) : "r0", "r1", "cc", "memory")
inline u32 AnimalCareDistance(WorkerFeedActor const * input, i32 x, i32 y)
{
    register WorkerFeedActor const * actor asm("r4") = input;
    asm("" : "+l"(actor));
    register i32 dx asm("r1");
    asm("mov r3, %2\n\tldrsh %0, [%1, r3]" : "=l"(dx)
        : "l"(actor), "I"(offsetof(WorkerFeedActor, x)), "m"(*actor) : "r3");
    register i32 origin_x asm("r0") = x;
    asm("" : "+l"(origin_x));
    dx -= origin_x;
    register i32 dy asm("r0");
    asm("mov r2, %2\n\tldrsh %0, [%1, r2]" : "=l"(dy)
        : "l"(actor), "I"(offsetof(WorkerFeedActor, y)), "m"(*actor) : "r2");
    register i32 origin_y asm("r3") = y;
    asm("" : "+l"(origin_y));
    dy -= origin_y;
    register i32 square_x asm("r2") = dx;
    asm("" : "+l"(square_x));
    square_x *= dx;
    asm("" : "+l"(square_x));
    dx = square_x;
    asm("" : "+l"(dx));
    register i32 square_y asm("r3") = dy;
    asm("" : "+l"(square_y));
    square_y *= dy;
    asm("" : "+l"(square_y));
    dy = square_y;
    asm("" : "+l"(dy));
    register u32 distance asm("r1") = dx + dy;
    asm("" : "+l"(distance));
    return distance;
}
inline u32 EggCollectionDistance(WorkerFeedActor const * input, i32 x, i32 y)
{
    register WorkerFeedActor const * actor asm("r2") = input;
    asm("" : "+l"(actor));
    register i32 dx asm("r1");
    asm("mov r6, %2\n\tldrsh %0, [%1, r6]" : "=l"(dx)
        : "l"(actor), "I"(offsetof(WorkerFeedActor, x)), "m"(*actor) : "r6");
    register i32 origin_x asm("r0") = x;
    asm("" : "+l"(origin_x));
    dx -= origin_x;
    register i32 dy asm("r0");
    asm("mov r3, %2\n\tldrsh %0, [%1, r3]" : "=l"(dy)
        : "l"(actor), "I"(offsetof(WorkerFeedActor, y)), "m"(*actor) : "r3");
    register i32 origin_y asm("r6") = y;
    asm("" : "+l"(origin_y));
    dy -= origin_y;
    register i32 square_x asm("r2") = dx;
    asm("" : "+l"(square_x));
    square_x *= dx;
    asm("" : "+l"(square_x));
    dx = square_x;
    asm("" : "+l"(dx));
    register i32 square_y asm("r3") = dy;
    asm("" : "+l"(square_y));
    square_y *= dy;
    asm("" : "+l"(square_y));
    dy = square_y;
    asm("" : "+l"(dy));
    register u32 distance asm("r1") = dx + dy;
    asm("" : "+l"(distance));
    return distance;
}
inline u32 ReadFeedWordR1(u32 const & stored)
{
    register u32 value asm("r1");
    asm volatile("ldr %0, %1" : "=l"(value) : "m"(stored));
    return value;
}
inline u32 ReadFeedWordR2(u32 const & stored)
{
    register u32 value asm("r2");
    asm volatile("ldr %0, %1" : "=l"(value) : "m"(stored));
    return value;
}
inline u32 ReadFeedWordR3(u32 const & stored)
{
    register u32 value asm("r3");
    asm volatile("ldr %0, %1" : "=l"(value) : "m"(stored));
    return value;
}
inline u32 ReadFeedWordR6(u32 const & stored)
{
    register u32 value asm("r6");
    asm volatile("ldr %0, %1" : "=l"(value) : "m"(stored));
    return value;
}
inline u32 FeedingStallBit(u32 index)
{
    register u32 bit asm("r0");
    asm("mov r1, #31\n\tand r1, %1\n\tmov %0, #1\n\tlsl %0, r1"
        : "=&l"(bit) : "l"(index) : "r1", "cc");
    return bit;
}
EC WorkerFeedTarget * SelectNearestSpriteWorkerAnimalTask(WorkerFeedTarget *, Farm *, WorkerFeedServices *, i32, i32, i32, WorkerFeedTarget const *) NPC_SIDE_CODE(08032BB4);
EC WorkerFeedTarget * SelectNearestSpriteWorkerAnimalTask(WorkerFeedTarget * output, Farm * farm, WorkerFeedServices * input_services, i32 map, i32 x, i32 y, WorkerFeedTarget const * reservations)
{
    WorkerFeedSelectionFrame frame;
    frame.output = output;
    frame.farm = farm;
    register WorkerFeedServices * services asm("r10") = input_services;
    asm("" : : "h"(services));
    frame.map = map;
    asm("" : "+m"(frame.output), "+m"(frame.farm), "+m"(frame.map));
    register u8 * best_header asm("r2") = reinterpret_cast<u8 *>(&frame.best);
    asm("" : "+l"(best_header));
    register u32 old_header asm("r1") = *best_header;
    asm("" : "+l"(old_header));
    register u32 clear_kind asm("r4") = ~15;
    asm("" : : "l"(clear_kind));
    register u32 header asm("r0") = clear_kind;
    asm("" : "+l"(header));
    header &= old_header;
    asm("" : "+l"(header));
    *best_header = header;
    frame.distance = 0;
    register i32 barn_map asm("r1") = frame.map;
    asm("" : "+l"(barn_map));
    if (barn_map == 37)
    {
        register Farm * barn_farm asm("r2") = frame.farm;
        asm("" : "+l"(barn_farm));
        register u32 barn_offset asm("r3") = offsetof(Farm, barn);
        asm("" : "+l"(barn_offset));
        register Barn const * barn asm("r7") = reinterpret_cast<Barn const *>(reinterpret_cast<u8 *>(barn_farm) + barn_offset);
        asm("" : "+l"(barn));
        if (barn->GetStoredBushelCount() != 0)
        {
            register u32 pregnancy_index asm("r6") = 0;
            frame.pregnancy_supplied = pregnancy_index;
            register u32 pregnancy_capacity asm("r9") = barn->GetPregnancyStallCapacity();
            asm("" : "+h"(pregnancy_capacity));
            if (frame.distance < pregnancy_capacity)
            {
                register WorkerFeedPoint * point_address asm("r1") = &frame.pregnancy_point;
                asm("" : "+l"(point_address));
                register WorkerFeedPoint * point asm("r8") = point_address;
                asm("" : "+h"(point));
                do
                {
                    register u32 occupied asm("r4") = u32(~barn->GetPregnancyStallLinkedStall(pregnancy_index)) >> 31;
                    asm("" : "+l"(occupied));
                    if (barn->HasBushelForPregnancyStall(pregnancy_index))
                    {
                        if (occupied == 0)
                        {
                            register u32 supplied asm("r2") = frame.pregnancy_supplied;
                            asm("" : "+l"(supplied));
                            ++supplied;
                            asm("" : "+l"(supplied));
                            frame.pregnancy_supplied = supplied;
                        }
                    }
                    else if (occupied != 0)
                    {
                        ReadPregnancyFeedPoint(&frame.pregnancy_result, barn, pregnancy_index);
                        frame.pregnancy_point = frame.pregnancy_result;
                        register u32 distance asm("r5") = PregnancyFeedDistance(point, x, y);
                        asm("" : "+l"(distance));
                        if (((u32(*reinterpret_cast<u8 const *>(&frame.best)) << 28) == 0) || distance < frame.distance)
                        {
                            register WorkerFeedTarget * target asm("r4") = &frame.candidate;
                            asm("" : "+l"(target));
                            SetPregnancyFeedTargetKind(target, 5);
                            target->index = pregnancy_index;
                            if (!HasReservedFeedTarget(reservations, target))
                            {
                                CopyFeedTarget(frame.best, *target);
                                frame.distance = distance;
                            }
                        }
                    }
                    ++pregnancy_index;
                } while (pregnancy_index < pregnancy_capacity);
            }
            register u32 count_zero asm("r6") = 0;
            asm("" : "+l"(count_zero));
            register u32 hungry asm("r9") = count_zero;
            asm("" : "+h"(hungry));
            register Farm * capacity_farm asm("r1") = frame.farm;
            asm("" : "+l"(capacity_farm));
            register u32 capacity_offset asm("r2") = offsetof(Farm, barn);
            asm("" : "+l"(capacity_offset));
            Barn const * capacity_barn = reinterpret_cast<Barn const *>(reinterpret_cast<u8 *>(capacity_farm) + capacity_offset);
            register u32 capacity asm("r6") = capacity_barn->GetCapacity();
            asm("" : "+l"(capacity));
            register u32 index asm("r5") = 0;
            if (hungry < capacity)
                do
                {
                    register BarnAnimal const * animal asm("r4") = barn->GetBarnAnimal(index);
                    if (animal != nullptr)
                    {
                        register WorkerFeedServices * lookup_services asm("r3") = services;
                        asm("" : "+l"(lookup_services));
                        register WorkerFeedMethods * lookup_methods asm("r0") = lookup_services->methods;
                        asm("" : : "l"(lookup_methods));
                        WorkerFeedActor * actor = lookup_methods->get_actor(services, index + 54);
                        if (actor != nullptr && actor->map == 37 && !animal->HasBeenFed() && !animal->IsPregnant())
                        {
                            register u32 hungry_increment asm("r0") = 1;
                            asm("" : "+l"(hungry_increment));
                            hungry += hungry_increment;
                        }
                    }
                    ++index;
                } while (index < capacity);
            register u32 hungry_count asm("r1") = hungry;
            asm("" : "+l"(hungry_count));
            if (hungry_count != 0)
            {
                frame.barn_capacity = capacity;
                register u32 mask_zero asm("r2") = 0;
                asm("" : "+l"(mask_zero));
                register u32 available asm("r8") = mask_zero;
                asm("" : "+h"(available));
                register u32 stall asm("r4") = 0;
                if (available < capacity)
                    do
                    {
                        if (barn->HasBushelForStall(stall))
                        {
                            register u32 supplied asm("r3") = frame.pregnancy_supplied;
                            asm("add %0, #1" : "+l"(supplied));
                            frame.pregnancy_supplied = supplied;
                        }
                        else if (stall <= 15)
                        {
                            u32 bit = FeedingStallBit(stall);
                            register u32 bits asm("r6") = available;
                            asm("orr %0, %1" : "+l"(bits) : "l"(bit));
                            available = bits;
                        }
                        ++stall;
                    } while (stall < frame.barn_capacity);
                if (hungry > ReadFeedWordR1(frame.pregnancy_supplied))
                {
                    for (u32 index = 0; index <= 6; ++index)
                    {
                        if (reservations[index].kind == 4)
                        {
                            {
                                register u32 supplied asm("r6") = frame.pregnancy_supplied;
                                asm("add %0, #1" : "+l"(supplied));
                                frame.pregnancy_supplied = supplied;
                            }
                            u32 stall = reservations[index].index;
                            if (stall <= 15)
                                available &= ~(1 << (stall & 31));
                        }
                    }
                    if (hungry > ReadFeedWordR2(frame.pregnancy_supplied))
                    {
                        register u32 index asm("r4") = 0;
                        register u32 slot_capacity asm("r3") = frame.barn_capacity;
                        asm("" : "+l"(slot_capacity));
                        if (index < slot_capacity)
                        {
                            register WorkerFeedPoint * cached_point asm("r6");
                            asm("mov %0, sp\n\tadd %0, %1" : "=l"(cached_point)
                                : "I"(offsetof(WorkerFeedSelectionFrame, barn_point)));
                            frame.point = cached_point;
                            register WorkerFeedTarget * selected asm("r5") = &frame.candidate;
                            asm("" : "+l"(selected));
                            register u32 low_kind_mask asm("r0") = 16;
                            asm("neg %0, %0" : "+l"(low_kind_mask));
                            register u32 kind_mask asm("r9");
                            asm("mov %0, %1" : "=h"(kind_mask) : "l"(low_kind_mask));
                            do
                            {
                                bool free = false;
                                if (index <= 15)
                                {
                                    register u32 bit asm("r1");
                                    asm("mov r0, #31\n\tand r0, %1\n\tmov %0, #1\n\tlsl %0, r0"
                                        : "=&l"(bit) : "l"(index) : "r0", "cc");
                                    register u32 bits asm("r2") = available;
                                    asm("and %0, %1" : "+l"(bit) : "l"(bits));
                                    free = bit != 0;
                                }
                                if (free)
                                {
                                    ReadBarnFeedPoint(&frame.barn_result, barn, index);
                                    frame.barn_point = frame.barn_result;
                                    u32 distance = BarnFeedDistance(frame.point, x, y);
                                    if (((u32(*reinterpret_cast<u8 const *>(&frame.best)) << 28) == 0) || distance < ReadFeedWordR3(frame.distance))
                                    {
                                        SetFeedingSlotTargetKind(selected, 4, kind_mask);
                                        selected->index = index;
                                        CopyFeedSlotTarget(frame.best, *selected);
                                        frame.distance = distance;
                                    }
                                }
                                ++index;
                            } while (index < ReadFeedWordR6(frame.barn_capacity));
                        }
                    }
                }
            }
        }
    }
    if (frame.map == 17)
    {
        register Farm * coop_farm asm("r1") = frame.farm;
        asm("" : "+l"(coop_farm));
        register u32 coop_offset asm("r2") = offsetof(Farm, coop);
        asm("" : "+l"(coop_offset));
        register Coop const * coop asm("r7") = reinterpret_cast<Coop const *>(reinterpret_cast<u8 *>(coop_farm) + coop_offset);
        asm("" : "+l"(coop));
        if (coop->GetStoredBushelCount() != 0)
        {
            register u32 capacity asm("r6") = coop->GetCapacity();
            asm("" : "+l"(capacity));
            register u32 hungry_zero asm("r3") = 0;
            asm("" : "+l"(hungry_zero));
            register u32 hungry asm("r9") = hungry_zero;
            asm("" : "+h"(hungry));
            register u32 index asm("r5") = 0;
            if (hungry < capacity)
                do
                {
                    register Chicken const * chicken asm("r4") = coop->GetChicken(index);
                    if (chicken != nullptr)
                    {
                        register WorkerFeedServices * lookup_services asm("r1") = services;
                        asm("" : "+l"(lookup_services));
                        register WorkerFeedMethods * lookup_methods asm("r0") = lookup_services->methods;
                        asm("" : : "l"(lookup_methods));
                        WorkerFeedActor * actor = lookup_methods->get_actor(services, index + 46);
                        if (actor != nullptr && actor->map == 17 && !chicken->HasBeenFed())
                        {
                            register u32 hungry_increment asm("r2") = 1;
                            asm("" : "+l"(hungry_increment));
                            hungry += hungry_increment;
                        }
                    }
                    ++index;
                } while (index < capacity);
            register u32 hungry_count asm("r3") = hungry;
            asm("" : "+l"(hungry_count));
            if (hungry_count != 0)
            {
                frame.coop_capacity = capacity;
                register u32 supplied asm("r5") = 0;
                register u32 available asm("r8");
                asm("mov %0, %1" : "=h"(available) : "l"(supplied));
                register u32 stall asm("r4") = 0;
                if (available < capacity)
                    do
                    {
                        if (coop->HasBushelForEnt(stall))
                            ++supplied;
                        else if (stall <= 7)
                        {
                            u32 bit = FeedingStallBit(stall);
                            register u32 bits asm("r6") = available;
                            asm("orr %0, %1" : "+l"(bits) : "l"(bit));
                            available = bits;
                        }
                        ++stall;
                    } while (stall < frame.coop_capacity);
                if (hungry > supplied)
                {
                    for (u32 index = 0; index <= 6; ++index)
                    {
                        if (reservations[index].kind == 3)
                        {
                            ++supplied;
                            u32 bushel = reservations[index].index;
                            if (bushel <= 7)
                                available &= ~(1 << (bushel & 31));
                        }
                    }
                    if (hungry > supplied)
                    {
                        register u32 index asm("r4") = 0;
                        u32 slot_capacity = ReadFeedWordR2(frame.coop_capacity);
                        if (index < slot_capacity)
                        {
                            register WorkerFeedPoint * cached_point asm("r3");
                            asm("mov %0, sp\n\tadd %0, %1" : "=l"(cached_point)
                                : "I"(offsetof(WorkerFeedSelectionFrame, coop_point)));
                            frame.point = cached_point;
                            register WorkerFeedTarget * selected asm("r5");
                            asm("add %0, sp, %1" : "=l"(selected)
                                : "I"(offsetof(WorkerFeedSelectionFrame, candidate)));
                            register u32 low_kind_mask asm("r6") = 16;
                            asm("neg %0, %0" : "+l"(low_kind_mask));
                            register u32 kind_mask asm("r9");
                            asm("mov %0, %1" : "=h"(kind_mask) : "l"(low_kind_mask));
                            do
                            {
                                bool free = false;
                                if (index <= 7)
                                    free = (available & (1 << (index & 31))) != 0;
                                if (free)
                                {
                                    ReadCoopFeedPoint(&frame.coop_result, coop, index);
                                    frame.coop_point = frame.coop_result;
                                    u32 distance = CoopFeedDistance(frame.point, x, y);
                                    if (((u32(*reinterpret_cast<u8 const *>(&frame.best)) << 28) == 0) || distance < ReadFeedWordR6(frame.distance))
                                    {
                                        SetFeedingSlotTargetKind(selected, 3, kind_mask);
                                        selected->index = index;
                                        CopyFeedSlotTarget(frame.best, *selected);
                                        frame.distance = distance;
                                    }
                                }
                                ++index;
                            } while (index < frame.coop_capacity);
                        }
                    }
                }
            }
        }
    }
    {
        register u32 actor_id asm("r6") = 54;
        u32 kind_mask = ~15;
        asm("" : "+l"(kind_mask));
        do
        {
            register WorkerFeedServices * lookup_services asm("r1") = services;
            asm("" : "+l"(lookup_services));
            register WorkerFeedMethods * lookup_methods asm("r0") = lookup_services->methods;
            asm("" : : "l"(lookup_methods));
            WorkerFeedActor * actor = lookup_methods->get_actor(services, actor_id);
            if (actor != nullptr)
            {
                register u32 actor_map asm("r0");
                asm volatile("ldrh %0, %1" : "=l"(actor_map) : "m"(actor->map));
                u32 selected_map = ReadFeedWordR2(*reinterpret_cast<u32 *>(&frame.map));
                if (actor_map == selected_map
                    && (actor->methods->needs_brushing(actor) || actor->methods->needs_milking(actor) || actor->methods->needs_shearing(actor)))
                {
                    register u32 distance asm("r1") = AnimalCareDistance(actor, x, y);
                    asm("" : "+l"(distance));
                    register u32 saved_distance asm("r5") = distance;
                    asm("" : "+l"(saved_distance));
                    if (((u32(*reinterpret_cast<u8 const *>(&frame.best)) << 28) == 0) || distance < frame.distance)
                    {
                        register WorkerFeedTarget * target asm("r4") = &frame.candidate;
                        asm("" : "+l"(target));
                        SetAnimalFeedTargetKind(target, 6, kind_mask);
                        target->index = actor_id - 54;
                        if (!HasReservedFeedTarget(reservations, target))
                        {
                            CopyFeedTarget(frame.best, *target);
                            frame.distance = saved_distance;
                        }
                    }
                }
            }
            ++actor_id;
        } while (actor_id <= 69);
    }
    {
        register u32 actor_id asm("r4") = 46;
        do
        {
            register WorkerFeedServices * lookup_services asm("r6") = services;
            asm("" : "+l"(lookup_services));
            register WorkerFeedMethods * lookup_methods asm("r0") = lookup_services->methods;
            asm("" : : "l"(lookup_methods));
            lookup_methods->get_actor(services, actor_id);
            ++actor_id;
        } while (actor_id <= 53);
    }
    {
        register u32 actor_id asm("r5") = 76;
        u32 kind_mask = ~15;
        asm("" : "+l"(kind_mask));
        do
        {
            register WorkerFeedServices * lookup_services asm("r1") = services;
            asm("" : "+l"(lookup_services));
            register WorkerFeedMethods * lookup_methods asm("r0") = lookup_services->methods;
            asm("" : : "l"(lookup_methods));
            WorkerFeedActor * actor = lookup_methods->get_actor(services, actor_id);
            if (actor != nullptr)
            {
                register u32 actor_map asm("r0");
                asm volatile("ldrh %0, %1" : "=l"(actor_map) : "m"(actor->map));
                u32 selected_map = ReadFeedWordR3(*reinterpret_cast<u32 *>(&frame.map));
                if (actor_map == selected_map)
                {
                    register u32 distance asm("r1") = EggCollectionDistance(actor, x, y);
                    asm("" : "+l"(distance));
                    register u32 saved_distance asm("r6") = distance;
                    asm("" : "+l"(saved_distance));
                    if (((u32(*reinterpret_cast<u8 const *>(&frame.best)) << 28) == 0) || distance < frame.distance)
                    {
                        register WorkerFeedTarget * target asm("r4") = &frame.candidate;
                        asm("" : "+l"(target));
                        SetAnimalFeedTargetKind(target, 8, kind_mask);
                        target->index = actor_id - 76;
                        if (!HasReservedFeedTarget(reservations, target))
                        {
                            CopyFeedTarget(frame.best, *target);
                            frame.distance = saved_distance;
                        }
                    }
                }
            }
            ++actor_id;
        } while (actor_id <= 83);
    }
    CopyFeedOutput(*frame.output, frame.best);
    return frame.output;
}
