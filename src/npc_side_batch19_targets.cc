#include "entity_actor.hh"
#include "farm.hh"
#include "harvest_sprite.hh"

#define NPC_SIDE_CODE(address) SECTION(".text.npc_side." #address)

struct PACKED ALIGN(4) WorkerSearchTarget
{
    u8 kind : 4;
    u8 flags : 4;
    u8 index, row, padding;
    u32 extra;
    WorkerSearchTarget() {}
};

struct ALIGN(4) WorkerSearchCandidate
{
    u8 data[8];
    WorkerSearchCandidate() {}
};
struct WorkerSearchProducts
{
    u8 bytes[2];
    WorkerSearchProducts() {}
};

// Outgoing stack arguments for SelectNearestSpriteWorkerAnimalTask.
struct WorkerSearchArguments
{
    i32 x, y;
    void * reservations;
};

enum WorkerSearchMap
{
    WORKER_SEARCH_FARM = 2,
    WORKER_SEARCH_COOP = 17,
    WORKER_SEARCH_BARN = 37,
};

EC bool IsWorkerSearchTargetReserved(void *, WorkerSearchTarget const *) asm("HasNpcEventSlot");
EC void HarvestWorkerSearchPlot(RucksackItem *, FieldPlot *) asm("method_0800A4A4__9FieldPlot");
EC void ReadWorkerSearchFood(Food *, RucksackItem const *) asm("GetFood__C12RucksackItem");
EC void MakeWorkerSearchFoodProduct(Product *, u32) asm("__7ProductG4Food");
EC void MakeWorkerSearchArticleProduct(Product *, Article) asm("__7ProductG7Article");
EC void ReadWorkerFarmBarnEntrance(Vec2 *) asm("smethod_08009ADC__4Farm");
EC void ReadWorkerFarmCoopEntrance(Vec2 *) asm("smethod_08009AE8__4Farm");
EC void ReadWorkerBarnEntrance(Vec2 *) asm("method_0800CE58__4Barn");
EC void ReadWorkerCoopEntrance(Vec2 *) asm("method_0800C554__4Coop");

inline void CopyHarvestSearchTarget(WorkerSearchTarget const & input)
{
    register WorkerSearchTarget * destination asm("r1");
    asm("add %0, sp, %1" : "=l"(destination) : "I"(sizeof(WorkerSearchArguments)));
    register WorkerSearchTarget const * source asm("r0") = &input;
    asm volatile("ldmia %1!, {r2, r4}\n\tstmia %0!, {r2, r4}"
        : "+l"(destination), "+l"(source) : : "r2", "r4", "memory");
}
inline void CopyWaterSearchTarget(WorkerSearchTarget const & input)
{
    register WorkerSearchTarget * destination asm("r1");
    asm("add %0, sp, %1" : "=l"(destination) : "I"(sizeof(WorkerSearchArguments)));
    register WorkerSearchTarget const * source asm("r0") = &input;
    asm volatile("ldmia %1!, {r3, r4}\n\tstmia %0!, {r3, r4}"
        : "+l"(destination), "+l"(source) : : "r3", "r4", "memory");
}
#define SetWorkerSearchTargetKind(target,kind) \
    asm volatile("ldrb r1, [%0]\n\tmov r0, #16\n\tneg r0, r0\n\tand r0, r1\n\tmov r1, %1\n\torr r0, r1\n\tstrb r0, [%0]" \
        : : "l"(target), "I"(kind) : "r0", "r1", "cc", "memory")

struct WorkerSearchFrame
{
    WorkerSearchTarget result;
    WorkerSearchCandidate candidate_storage;
    Placeholder<FieldPlot> saved_plot;
    WorkerSearchProducts products;
    Vec2 farm_barn_result, farm_barn_point;
    Vec2 farm_coop_result, farm_coop_point;
    Vec2 barn_result, barn;
    Vec2 coop_result, coop_point;
    WorkerSearchTarget * saved_output;
    i32 origin_x;
    u32 harvest_distance;
    FieldPlot * field;
    Product * food_product;
    u32 water_distance;
    Vec2 * barn_entrance;
    u32 next_row, double_row, saved_distance;
};

inline u32 GetWorkerSearchFoodArgument(WorkerSearchCandidate const & storage)
{
    register u8 const * bytes asm("r0");
    asm("add %0, sp, %1" : "=l"(bytes)
        : "I"(offsetof(WorkerSearchFrame, candidate_storage) + sizeof(RucksackItem) + sizeof(WorkerSearchArguments)), "m"(*reinterpret_cast<u32 const *>(storage.data + sizeof(RucksackItem))));
    register u32 first asm("r1") = *bytes;
    ++bytes;
    asm("" : "+l"(bytes));
    register u32 low asm("r0") = *bytes;
    low = (low << 8) | first;
    register u32 high asm("r1");
    asm("mov %0, sp\n\tadd %0, %2" : "=l"(high)
        : "l"(low), "I"(offsetof(WorkerSearchFrame, candidate_storage) + sizeof(RucksackItem) + 2 + sizeof(WorkerSearchArguments)));
    high = *reinterpret_cast<u8 const *>(high);
    high <<= 16;
    asm("orr %0, %1" : "+l"(high) : "l"(low) : "cc", "memory");
    return high;
}

inline u32 ReadWorkerHarvestLimit(u32 const & value)
{
    register u32 result asm("r4");
    asm("ldr %0, %1" : "=l"(result) : "m"(value));
    return result;
}
inline u32 ReadWorkerHarvestPlot(FieldPlot * const & field, u32 input_row, u32 input_column)
{
    register u32 row asm("r9") = input_row;
    register u32 column asm("r7") = input_column;
    register u32 result asm("r1");
    asm volatile("mov r0, %4\n\tmov %0, %1\n\tmul %0, r0\n\tadd r0, %0, #0\n\tadd r0, %2, r0\n\tlsl r0, r0, #2\n\tldr r2, %3\n\tadd r0, r2, r0\n\tldr %0, [r0]"
        : "=l"(result) : "h"(row), "l"(column), "m"(field), "I"(Farm::FIELD_WIDTH)
        : "r0", "r2", "cc", "memory");
    return result;
}
inline u32 WorkerHarvestDistance(u32 const & double_row, i32 y, i32 x_distance)
{
    register i32 dy asm("r0");
    asm("ldr %0, %1\n\tadd %0, %3\n\tlsl %0, %0, #3\n\tmov r2, %2\n\tsub %0, %0, r2"
        : "=l"(dy) : "m"(double_row), "h"(y), "I"(184 / 8) : "r2", "cc");
    register i32 dx asm("r6") = x_distance;
    register u32 result asm("r8");
    asm("add r1, %2, #0\n\tmul r1, %2\n\tadd r3, %1, #0\n\tmul r3, %1\n\tadd %1, r3, #0\n\tadd r1, r1, %1\n\tmov %0, r1"
        : "=h"(result), "+l"(dy) : "l"(dx) : "r1", "r3", "cc");
    return result;
}

EC u32 IsWorkerSearchTargetReservedRaw(void *, WorkerSearchTarget const *) asm("HasNpcEventSlot");
inline u32 ReadWorkerWaterLimit(u32 const & value)
{
    register u32 result asm("r3");
    asm("ldr %0, %1" : "=l"(result) : "m"(value));
    return result;
}
inline u32 ReserveWorkerWaterCandidate(u32 & saved_distance, void * reservations, WorkerSearchTarget const * candidate, u32 distance)
{
    register void * owner asm("r0") = reservations;
    register WorkerSearchTarget const * target asm("r1") = candidate;
    register u32 saved asm("r2") = distance;
    asm("str %2, %0" : "=m"(saved_distance) : "l"(owner), "l"(saved), "l"(target));
    return IsWorkerSearchTargetReservedRaw(owner, target);
}

inline u32 WorkerFarmBarnDistance(Vec2 const * input, i32 const & x, i32 input_y)
{
    register Vec2 const * point asm("r8") = input;
    register i32 origin_y asm("r10") = input_y;
    register i32 coordinate asm("r0");
    asm volatile("mov r1, %1\n\tmov r2, #0\n\tldrsh %0, [r1, r2]" : "=l"(coordinate) : "h"(point) : "r1", "r2", "cc", "memory");
    register i32 origin_x asm("r1");
    asm("ldr %0, %1" : "=l"(origin_x) : "m"(x));
    register i32 dx asm("r3") = coordinate - origin_x;
    asm("" : "+l"(dx));
    asm volatile("mov r2, %1\n\tmov r1, #2\n\tldrsh %0, [r2, r1]" : "=l"(coordinate) : "h"(point) : "r1", "r2", "cc", "memory");
    register i32 y asm("r2");
    asm("mov %0, %1" : "=l"(y) : "h"(origin_y));
    register i32 dy asm("r1") = coordinate - y;
    asm("" : "+l"(dy));
    register u32 distance asm("r2");
    asm("add %0, %1, #0\n\tmul %0, %1\n\tadd r0, %2, #0\n\tmul r0, %2\n\tadd %0, %0, r0"
        : "=l"(distance) : "l"(dx), "l"(dy) : "r0", "cc");
    return distance;
}
inline u32 WorkerFarmCoopDistance(Vec2 const * input, i32 const & x, i32 input_y)
{
    register Vec2 const * point asm("r6") = input;
    register i32 origin_y asm("r10") = input_y;
    register i32 coordinate asm("r0");
    asm volatile("mov r3, #0\n\tldrsh %0, [%1, r3]" : "=l"(coordinate) : "l"(point) : "r3", "cc", "memory");
    register i32 origin_x asm("r1");
    asm("ldr %0, %1" : "=l"(origin_x) : "m"(x));
    register i32 dx asm("r3") = coordinate - origin_x;
    asm("" : "+l"(dx));
    asm volatile("mov r1, #2\n\tldrsh %0, [%1, r1]" : "=l"(coordinate) : "l"(point) : "r1", "cc", "memory");
    register i32 y asm("r6");
    asm("mov %0, %1" : "=l"(y) : "h"(origin_y));
    register i32 dy asm("r1") = coordinate - y;
    asm("" : "+l"(dy));
    register u32 distance asm("r0");
    asm("add %0, %1, #0\n\tmul %0, %1\n\tadd r3, %2, #0\n\tmul r3, %2\n\tadd %2, r3, #0\n\tadd %0, %0, %2"
        : "=l"(distance), "+l"(dx), "+l"(dy) : : "r3", "cc");
    return distance;
}
inline void CopyWorkerSearchOutput(WorkerSearchTarget & output)
{
    register WorkerSearchTarget * destination asm("r1") = &output;
    register WorkerSearchTarget const * source asm("r0");
    asm("add %0, sp, %1" : "=l"(source) : "I"(sizeof(WorkerSearchArguments)));
    asm volatile("ldmia %1!, {r4, r6}\n\tstmia %0!, {r4, r6}"
        : "+l"(destination), "+l"(source) : : "r4", "r6", "memory");
}

#define WORKER_SEARCH_REGISTER_0 "r0"
#define WORKER_SEARCH_REGISTER_1 "r1"
#define WORKER_SEARCH_REGISTER_2 "r2"
#define WORKER_SEARCH_REGISTER_3 "r3"
#define WORKER_SEARCH_REGISTER_4 "r4"
#define WORKER_SEARCH_REGISTER_5 "r5"
#define WORKER_SEARCH_REGISTER_6 "r6"
#define WORKER_SEARCH_REGISTER_7 "r7"
#define SetWorkerSearchArgument(Member, Register, Value) \
    do { \
        register __typeof__(stack.outgoing.Member) argument asm(WORKER_SEARCH_REGISTER_##Register) = (Value); \
        asm volatile("str %1, %0" : "=m"(stack.outgoing.Member) : "l"(argument)); \
    } while (0)
#define SetWorkerSearchPoint(PointerRegister, XRegister, YRegister, Value) \
    do { \
        register Vec2 const * position asm(WORKER_SEARCH_REGISTER_##PointerRegister) = (Value); \
        asm volatile("mov r" #XRegister ", #0\n\tldrsh r0, [%2, r" #XRegister "]\n\tstr r0, %0\n\tmov r" #YRegister ", #2\n\tldrsh r0, [%2, r" #YRegister "]\n\tstr r0, %1" \
            : "=m"(stack.outgoing.x), "=m"(stack.outgoing.y) : "l"(position) \
            : "r0", WORKER_SEARCH_REGISTER_##XRegister, WORKER_SEARCH_REGISTER_##YRegister, "cc", "memory"); \
    } while (0)
#define PrepareWorkerSearchCall(Map) \
    asm("add %0, %4, #0\n\tadd %1, %5, #0\n\tadd %2, %6, #0\n\tmov %3, %7" \
        : "=l"(call_target), "=l"(call_farm), "=l"(call_services), "=l"(call_map) \
        : "l"(candidate), "l"(farm), "l"(services), "I"(Map) : "cc")
#define CallWorkerAnimalSearch() \
    asm volatile("bl SelectNearestSpriteWorkerAnimalTask" \
        : "+l"(call_target), "+l"(call_farm), "+l"(call_services), "+l"(call_map) \
        : : "r12", "lr", "cc", "memory")
#define CopyWorkerAnimalSearch(First, Second) \
    do { \
        register WorkerSearchTarget * destination asm("r1"); \
        asm("add %0, sp, %1" : "=l"(destination) : "I"(sizeof(WorkerSearchArguments))); \
        register WorkerSearchTarget const * source asm("r0") = candidate; \
        asm volatile("ldmia %1!, {r" #First ", r" #Second "}\n\tstmia %0!, {r" #First ", r" #Second "}" \
            : "+l"(destination), "+l"(source) : : WORKER_SEARCH_REGISTER_##First, WORKER_SEARCH_REGISTER_##Second, "memory"); \
    } while (0)

struct WorkerSearchStack
{
    WorkerSearchArguments outgoing;
    WorkerSearchFrame frame;
};
typedef char WorkerSearchStackSize[sizeof(WorkerSearchStack) == 0x6C ? 1 : -1];

inline u32 ReadWorkerSearchResultKind()
{
    register u32 kind asm("r0");
    asm volatile("add %0, sp, %1\n\tldrb %0, [%0]\n\tlsl %0, %0, #28"
        : "=l"(kind) : "I"(sizeof(WorkerSearchArguments)) : "cc", "memory");
    return kind;
}

EC WorkerSearchTarget * FindSpriteWorkerWorkTarget(WorkerSearchTarget *, Farm *, void *, Location const *, i32, void *) NPC_SIDE_CODE(080330F4);
EC WorkerSearchTarget * FindSpriteWorkerWorkTarget(WorkerSearchTarget * output, Farm * input_farm, void * input_services, Location const * input_location, i32 input_task, void * reservations)
{
    WorkerSearchStack stack;
    stack.frame.saved_output = output;
    register Farm * farm asm("r5") = input_farm;
    register void * services asm("r7") = input_services;
    register Location const * location asm("r4") = input_location;
    register i32 task asm("r3") = input_task;
    asm("" : "+l"(farm), "+l"(services), "+l"(location), "+l"(task));
    {
        register WorkerSearchTarget * result_pointer asm("r2") = &stack.frame.result;
        register u32 flags asm("r1") = *reinterpret_cast<u8 *>(result_pointer);
        register i32 kind_mask asm("r6") = -16;
        asm("" : "+l"(kind_mask) : "l"(result_pointer), "l"(flags));
        register u32 cleared asm("r0") = kind_mask;
        cleared &= flags;
        *reinterpret_cast<u8 *>(result_pointer) = cleared;
    }
    stack.frame.origin_x = location->x;
    register i32 origin_y asm("r10") = location->y;
    switch (task)
    {
    case HarvestSprite::TASK_HARVEST:
    {
        stack.frame.harvest_distance = 0;
        register u32 row asm("r9") = 0;
        register u32 row_limit asm("r4");
        register u32 field_offset asm("r1") = offsetof(Farm, field);
        asm("" : "+l"(field_offset));
        register FieldPlot * plots asm("r1") = reinterpret_cast<FieldPlot *>(reinterpret_cast<u8 *>(farm) + field_offset);
        asm("" : "+l"(plots));
        stack.frame.field = plots;
        register Product * food_product asm("r2");
        asm("mov %0, sp\n\tadd %0, %1" : "=l"(food_product)
            : "I"(offsetof(WorkerSearchFrame, products) + sizeof(WorkerSearchArguments)));
        stack.frame.food_product = food_product;
        do
        {
            register u32 column asm("r7") = 0;
            register u32 doubled asm("r3");
            asm("mov %0, %1\n\tlsl %0, %0, #1" : "=l"(doubled) : "h"(row) : "cc");
            stack.frame.double_row = doubled;
            register u32 next asm("r4");
            asm("mov %0, %1\n\tadd %0, #1" : "=l"(next) : "h"(row) : "cc");
            stack.frame.next_row = next;
            register i32 dx asm("r6") = stack.frame.origin_x;
            asm("neg r0, %0\n\tmov r1, #140\n\tlsl r1, r1, #1\n\tadd %0, r0, r1"
                : "+l"(dx) : : "r0", "r1", "cc");
            do
            {
                register u32 distance asm("r8") = WorkerHarvestDistance(stack.frame.double_row, origin_y, dx);
                if (((ReadWorkerSearchResultKind()) == 0) || distance < ReadWorkerHarvestLimit(stack.frame.harvest_distance))
                {
                    register u32 plot_word asm("r1") = ReadWorkerHarvestPlot(stack.frame.field, row, column);
                    register u32 available asm("r1");
                    if (((plot_word << 20) >> 28) == 5)
                    {
                        *reinterpret_cast<u32 *>(&stack.frame.saved_plot) = plot_word;
                        {
                            register RucksackItem * output asm("r0");
                            asm("add %0, sp, %1" : "=l"(output)
                                : "I"(offsetof(WorkerSearchFrame, candidate_storage) + sizeof(WorkerSearchArguments)));
                            HarvestWorkerSearchPlot(output, reinterpret_cast<FieldPlot *>(&stack.frame.saved_plot));
                        }
                        register RucksackItem * item asm("r5");
                        asm("add %0, sp, %1" : "=l"(item)
                            : "I"(offsetof(WorkerSearchFrame, candidate_storage) + sizeof(WorkerSearchArguments)));
                        if (!item->IsEmpty())
                        {
                            Product const * valuable_product;
                            switch (item->GetKind())
                            {
                            default:
                            unharvestable:
                                available = 0;
                                goto test_harvest_candidate;
                            case RucksackItem::KIND_FOOD:
                            {
                                {
                                    register Food * food asm("r0");
                                    asm("add %0, sp, %1" : "=l"(food)
                                        : "I"(offsetof(WorkerSearchFrame, candidate_storage) + sizeof(RucksackItem) + sizeof(WorkerSearchArguments)));
                                    ReadWorkerSearchFood(food, item);
                                }
                                register u32 food_value asm("r1") = GetWorkerSearchFoodArgument(stack.frame.candidate_storage);
                                register Product * food_product asm("r0");
                                asm("ldr %0, %2" : "=l"(food_product) : "l"(food_value), "m"(stack.frame.food_product));
                                MakeWorkerSearchFoodProduct(food_product, food_value);
                                valuable_product = stack.frame.food_product;
                                break;
                            }
                            case RucksackItem::KIND_ARTICLE:
                            {
                                register Product * product asm("r4");
                                asm("mov %0, sp\n\tadd %0, %1" : "=l"(product)
                                    : "I"(offsetof(WorkerSearchFrame, products) + 1 + sizeof(WorkerSearchArguments)));
                                MakeWorkerSearchArticleProduct(product, item->GetArticle());
                                valuable_product = product;
                                break;
                            }
                            }
                            register u32 price asm("r0") = valuable_product->GetPrice();
                            asm("neg %0, %1\n\torr %0, %1\n\tlsr %0, %0, #31"
                                : "=l"(available) : "l"(price) : "cc");
                        }
                        else
                        {
                            goto unharvestable;
                        }
                    }
                    else
                    {
                        goto unharvestable;
                    }
                test_harvest_candidate:
                    asm("" : "+l"(available));
                    if (available != 0)
                    {
                        register WorkerSearchTarget * candidate asm("r4") = reinterpret_cast<WorkerSearchTarget *>(stack.frame.candidate_storage.data);
                        SetWorkerSearchTargetKind(candidate, 2);
                        candidate->index = column;
                        register u32 target_row asm("r3") = row;
                        asm("" : "+l"(target_row));
                        candidate->row = target_row;
                        if (!IsWorkerSearchTargetReserved(reservations, candidate))
                        {
                            CopyHarvestSearchTarget(*candidate);
                            asm("mov r3, %1\n\tstr r3, %0" : "=m"(stack.frame.harvest_distance) : "h"(distance) : "r3");
                        }
                    }
                }
                dx += 16;
                ++column;
            } while (column <= 42);
            row_limit = stack.frame.next_row;
            asm("mov %0, %1" : "=h"(row) : "l"(row_limit));
        } while (row_limit <= 24);
        break;
    }
    case HarvestSprite::TASK_WATER:
    {
        stack.frame.water_distance = 0;
        u32 row = 0;
        register u32 field_offset asm("r1") = offsetof(Farm, field);
        asm("" : "+l"(field_offset));
        register FieldPlot * field asm("r1") = reinterpret_cast<FieldPlot *>(field_offset);
        asm("add %0, %0, %1" : "+l"(field) : "l"(farm));
        register FieldPlot * plots asm("r9") = field;
        do
        {
            register u32 column asm("r6") = 0;
            register u32 next_value asm("r2") = row + 1;
            asm("" : "+l"(next_value));
            register u32 next asm("r8") = next_value;
            register i32 origin_x asm("r3") = stack.frame.origin_x;
            register i32 dx asm("r5");
            asm("neg r0, %1\n\tmov r4, #140\n\tlsl r4, r4, #1\n\tadd %0, r0, r4"
                : "=l"(dx) : "l"(origin_x) : "r0", "r4", "cc");
            do
            {
                register FieldPlot const * plot asm("r0");
                asm("mov %0, %3\n\tmul %0, %1\n\tadd %0, %2, %0\n\tlsl %0, %0, #2\n\tadd %0, %4"
                    : "=&l"(plot) : "l"(row), "l"(column), "I"(Farm::FIELD_WIDTH), "h"(plots) : "cc");
                register u32 word asm("r1") = *reinterpret_cast<u32 const *>(plot);
                register u32 kind asm("r2");
                asm("lsl r0, %1, #20\n\tlsr %0, r0, #28" : "=l"(kind) : "l"(word) : "r0", "cc");
                register u32 available asm("r3") = 0;
                asm("" : "+l"(available));
                if (((word << 30) >> 30) == 1)
                {
                    register u32 state asm("r0") = kind - 1;
                    asm("" : "+l"(state));
                    if (state <= 3)
                        asm("lsl r0, %1, #24\n\tlsr r0, r0, #26\n\tmov %1, #20\n\teor r0, %1\n\tneg r0, r0\n\tlsr %0, r0, #31"
                            : "=l"(available), "+l"(word) : : "r0", "cc");
                }
                asm("" : "+l"(available));
                if (available != 0)
                {
                    register u32 comparison_distance asm("r1");
                    register u32 distance asm("r2");
                    asm("lsl r0, %2, #4\n\tadd r0, #184\n\tmov r1, %3\n\tsub r0, r0, r1\n\tadd r1, %4, #0\n\tmul r1, %4\n\tadd r2, r0, #0\n\tmul r2, r0\n\tadd r0, r2, #0\n\tadd r1, r1, r0\n\tadd r2, r1, #0"
                        : "=l"(comparison_distance), "=l"(distance) : "l"(row), "h"(origin_y), "l"(dx) : "r0", "cc");
                    if (((ReadWorkerSearchResultKind()) == 0) || comparison_distance < ReadWorkerWaterLimit(stack.frame.water_distance))
                    {
                        register WorkerSearchTarget * candidate asm("r4") = reinterpret_cast<WorkerSearchTarget *>(stack.frame.candidate_storage.data);
                        SetWorkerSearchTargetKind(candidate, 1);
                        candidate->index = column;
                        candidate->row = row;
                        register u32 reserved asm("r0") = ReserveWorkerWaterCandidate(stack.frame.saved_distance, reservations, candidate, distance) << 24;
                        register u32 saved asm("r2");
                        asm("ldr %0, %2" : "=l"(saved) : "l"(reserved), "m"(stack.frame.saved_distance));
                        if (reserved == 0)
                        {
                            CopyWaterSearchTarget(*candidate);
                            stack.frame.water_distance = saved;
                        }
                    }
                }
                dx += 16;
                ++column;
            } while (column <= 42);
            row = next;
        } while (row <= 24);
        break;
    }
    case HarvestSprite::TASK_ANIMALS:
    {
        ReadWorkerFarmBarnEntrance(&stack.frame.farm_barn_result);
        stack.frame.farm_barn_point = stack.frame.farm_barn_result;
        register Vec2 * farm_barn_base asm("r6") = &stack.frame.farm_barn_point;
        asm("" : "+l"(farm_barn_base));
        register Vec2 * farm_barn asm("r8") = farm_barn_base;
        ReadWorkerFarmCoopEntrance(&stack.frame.farm_coop_result);
        stack.frame.farm_coop_point = stack.frame.farm_coop_result;
        register Vec2 * farm_coop asm("r6") = &stack.frame.farm_coop_point;
        ReadWorkerBarnEntrance(&stack.frame.barn_result);
        stack.frame.barn = stack.frame.barn_result;
        register Vec2 * barn_base asm("r0");
        asm("mov %0, sp\n\tadd %0, %1" : "=l"(barn_base) : "I"(offsetof(WorkerSearchFrame, barn) + sizeof(WorkerSearchArguments)));
        stack.frame.barn_entrance = barn_base;
        ReadWorkerCoopEntrance(&stack.frame.coop_result);
        stack.frame.coop_point = stack.frame.coop_result;
        register Vec2 * coop_base asm("r1");
        asm("add %0, sp, %1" : "=l"(coop_base) : "I"(offsetof(WorkerSearchFrame, coop_point) + sizeof(WorkerSearchArguments)));
        register Vec2 * coop asm("r9") = coop_base;
        register WorkerSearchTarget * candidate asm("r4");
        register WorkerSearchTarget * call_target asm("r0");
        register Farm * call_farm asm("r1");
        register void * call_services asm("r2");
        register u32 call_map asm("r3");
        switch (location->map)
        {
        case WORKER_SEARCH_FARM:
        {
            SetWorkerSearchArgument(x, 2, stack.frame.origin_x);
            SetWorkerSearchArgument(y, 3, origin_y);
            SetWorkerSearchArgument(reservations, 4, reservations);
            candidate = reinterpret_cast<WorkerSearchTarget *>(stack.frame.candidate_storage.data);
            PrepareWorkerSearchCall(WORKER_SEARCH_FARM);
            CallWorkerAnimalSearch();
            CopyWorkerAnimalSearch(2, 3);
            if ((ReadWorkerSearchResultKind()) != 0)
                break;
            u32 barn_distance = WorkerFarmBarnDistance(farm_barn, stack.frame.origin_x, origin_y);
            u32 coop_distance = WorkerFarmCoopDistance(farm_coop, stack.frame.origin_x, origin_y);
            if (barn_distance <= coop_distance)
            {
                SetWorkerSearchPoint(6, 1, 2, stack.frame.barn_entrance);
                SetWorkerSearchArgument(reservations, 3, reservations);
                PrepareWorkerSearchCall(WORKER_SEARCH_BARN);
                goto search_then_coop;
            }
            SetWorkerSearchPoint(6, 1, 2, coop);
            SetWorkerSearchArgument(reservations, 3, reservations);
            PrepareWorkerSearchCall(WORKER_SEARCH_COOP);
            CallWorkerAnimalSearch();
            CopyWorkerAnimalSearch(2, 6);
            if ((ReadWorkerSearchResultKind()) != 0)
                break;
            SetWorkerSearchPoint(3, 6, 1, stack.frame.barn_entrance);
            SetWorkerSearchArgument(reservations, 2, reservations);
            PrepareWorkerSearchCall(WORKER_SEARCH_BARN);
            goto search_last;
        }
        case WORKER_SEARCH_BARN:
            SetWorkerSearchArgument(x, 6, stack.frame.origin_x);
            SetWorkerSearchArgument(y, 0, origin_y);
            SetWorkerSearchArgument(reservations, 1, reservations);
            candidate = reinterpret_cast<WorkerSearchTarget *>(stack.frame.candidate_storage.data);
            PrepareWorkerSearchCall(WORKER_SEARCH_BARN);
            CallWorkerAnimalSearch();
            CopyWorkerAnimalSearch(2, 3);
            if ((ReadWorkerSearchResultKind()) != 0)
                break;
            SetWorkerSearchPoint(6, 1, 2, farm_barn);
            SetWorkerSearchArgument(reservations, 3, reservations);
            PrepareWorkerSearchCall(WORKER_SEARCH_FARM);
        search_then_coop:
            CallWorkerAnimalSearch();
            CopyWorkerAnimalSearch(2, 6);
            if ((ReadWorkerSearchResultKind()) != 0)
                break;
            SetWorkerSearchPoint(3, 6, 1, coop);
            SetWorkerSearchArgument(reservations, 2, reservations);
            PrepareWorkerSearchCall(WORKER_SEARCH_COOP);
        search_last:
            CallWorkerAnimalSearch();
            CopyWorkerAnimalSearch(3, 4);
            break;
        case WORKER_SEARCH_COOP:
            SetWorkerSearchArgument(x, 0, stack.frame.origin_x);
            SetWorkerSearchArgument(y, 1, origin_y);
            SetWorkerSearchArgument(reservations, 2, reservations);
            candidate = reinterpret_cast<WorkerSearchTarget *>(stack.frame.candidate_storage.data);
            PrepareWorkerSearchCall(WORKER_SEARCH_COOP);
            CallWorkerAnimalSearch();
            CopyWorkerAnimalSearch(2, 3);
            if ((ReadWorkerSearchResultKind()) != 0)
                break;
            SetWorkerSearchPoint(6, 3, 1, farm_coop);
            SetWorkerSearchArgument(reservations, 2, reservations);
            PrepareWorkerSearchCall(WORKER_SEARCH_FARM);
            CallWorkerAnimalSearch();
            CopyWorkerAnimalSearch(3, 6);
            if ((ReadWorkerSearchResultKind()) != 0)
                break;
            SetWorkerSearchPoint(1, 2, 3, stack.frame.barn_entrance);
            SetWorkerSearchArgument(reservations, 6, reservations);
            PrepareWorkerSearchCall(WORKER_SEARCH_BARN);
            CallWorkerAnimalSearch();
            CopyWorkerAnimalSearch(2, 3);
            break;
        }
        break;
    }
    }
    CopyWorkerSearchOutput(*stack.frame.saved_output);
    return stack.frame.saved_output;
}
