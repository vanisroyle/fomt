#include <stddef.h>
extern "C" {
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
enum WorkerState
{
    WORKER_INACTIVE, WORKER_ENTERING, WORKER_WANDERING,
    WORKER_WORKING, WORKER_WAITING, WORKER_LEAVING,
};
enum WorkerMapId
{
    WORKER_FARM = 2, WORKER_COOP = 17, WORKER_BARN = 37,
    WORKER_NO_ROUTE = 0x234,
};
typedef struct WorkerEntity WorkerEntity;
typedef struct WorkerServices WorkerServices;
typedef struct WorkerEffect WorkerEffect;
typedef struct WorkerRecord WorkerRecord;
typedef struct WorkerPoint { s16 x,y; } WorkerPoint;
typedef struct WorkerBounds { s16 left,top,right,bottom; } WorkerBounds;
typedef struct WorkerMap { u16 header[4]; u32 data; } WorkerMap;
typedef struct WorkerProbe {
    s32 down,up,left,right;
    u8 down_clear,up_clear,left_clear,right_clear;
    WorkerMap map;
    WorkerBounds bounds;
    s32 step,horizontal_lookahead,vertical_lookahead;
} WorkerProbe;
typedef struct WorkerActorLocation { u8 bytes[8]; } WorkerActorLocation;
typedef union WorkerProbeWorkspace {
    WorkerProbe default_probe;
    struct { u8 gap[12]; WorkerProbe probe; } custom;
    WorkerActorLocation home;
} WorkerProbeWorkspace;
typedef struct WorkerClock { u32 day; u8 reserved04[6]; u16 time; } WorkerClock;
typedef struct WorkerTarget { u8 kind,index,row,reserved; u32 extra; } WorkerTarget;
typedef struct WorkerMovement { u16 timer; u8 movement,retry; } WorkerMovement;
struct WorkerRecord { u8 reserved00[28]; u32 state; WorkerMovement movement; };
typedef struct WorkerEffectMethods { u8 reserved00[12]; void (*tick)(WorkerEffect *); } WorkerEffectMethods;
struct WorkerEffect { u32 reserved00; WorkerEffectMethods * methods; };
typedef struct WorkerMethods { u8 reserved00[12]; void (*get_bounds)(WorkerBounds *,WorkerEntity *); } WorkerMethods;
typedef struct WorkerServicesMethods {
    u8 reserved00[52];
    void (*get_map)(WorkerMap *,WorkerServices *,u32);
    u8 reserved38[268];
    WorkerClock * (*get_clock)(WorkerServices *);
} WorkerServicesMethods;
struct WorkerServices { WorkerServicesMethods * methods; };
typedef union WorkerPosition { s32 q16; struct { u16 fraction; s16 pixel; } parts; } WorkerPosition;
struct WorkerEntity {
    WorkerServices * services;
    u16 map; u8 enabled,reserved07;
    WorkerPosition x,y;
    WorkerEffect * effect;
    WorkerMethods * methods;
    s32 x_speed,y_speed;
    u8 facing,flags21;
    u16 animation,animation_timer,animation_period;
    u32 reserved28,reserved2C;
    u8 sprite,reserved31[3];
    WorkerRecord * record;
    WorkerTarget * targets;
    void * farm;
    u8 work_animation,reserved41,refresh_animation,reserved43;
};
typedef struct WorkerUpdate { u32 reserved00; u8 enabled; } WorkerUpdate;
typedef struct WorkerWanderChoice { u8 weight,minimum,range,padding; } WorkerWanderChoice;
void UpdateSpriteWorkerState(WorkerEntity * self,WorkerUpdate * update) __attribute__((section(".text.npc_side.08033B94")));
u32 ChooseEntityFacingTowardPoint(s32,s32,s32,s32,WorkerProbe *,u32);
void ChooseSpriteWorkerNextTask(WorkerEntity *);
u32 ChooseWeightedEntityMovement(WorkerWanderChoice const *,u32);
s32 ComputeSpriteWorkSpeed(u32);
u32 GetWorkerCurrentTask(WorkerRecord const *) asm("GetCurrentTask__C13HarvestSprite");
void GetHarvestSpriteHomeLocation(WorkerActorLocation *,u32);
u32 GetSpriteTaskAnimation(WorkerEntity *,u32);
void GetSpriteWorkTargetCoordinates(WorkerPoint *,WorkerTarget const *,void *,WorkerServices *);
u32 GetSpriteWorkTargetMap(WorkerTarget const *,void *,WorkerServices *);
u32 GetWorkerTaskExperience(WorkerRecord const *,u32) asm("GetTaskExp__C13HarvestSpriteQ213HarvestSprite4Task");
u32 GetWorkerWorkDaysLeft(WorkerRecord const *) asm("GetWorkDaysLeft__C13HarvestSprite");
void InitializeEntityCollisionProbe(WorkerProbe *);
u32 RollEntityMovementRandom(u32);
void SetWorkerActorAnimation(WorkerEntity *,u32) asm("SetAnim__12AActorEntityUi");
void SetWorkerActorLocation(WorkerEntity *,WorkerActorLocation const *) asm("SetLocation__12AActorEntityRC13ActorLocation");
void SetWorkerWorldPosition(WorkerEntity *,u32,s32,s32) asm("SetLocation__7AEntityUiii");
void SetSpriteWorkerMovementState(WorkerEntity *,u32,u32,s32);
void FinishWorkerDay(WorkerRecord *) asm("TaskDayUpdate__13HarvestSprite");
u8 TryAssignSpriteWorkerTask(WorkerEntity *);
u8 TryReturnSpriteWorkerHome(WorkerEntity *);
u8 CanSpriteWorkerCompleteTarget(WorkerTarget const *,void *,WorkerServices *);
u8 CompleteSpriteWorkerTarget(WorkerEntity *);
void GetWorkerCoopEntrance(WorkerPoint *) asm("method_0800C554__4Coop");
void GetWorkerBarnEntrance(WorkerPoint *) asm("method_0800CE58__4Barn");
void MarkWorkerTargetWait(WorkerRecord *,WorkerMovement const *) asm("method_0809E7F0__13HarvestSpritePC15UnkBarnAnimal2C");
void GetWorkerFarmBarnEntrance(WorkerPoint *) asm("smethod_08009ADC__4Farm");
void GetWorkerFarmCoopEntrance(WorkerPoint *) asm("smethod_08009AE8__4Farm");

struct WorkerStateFrame
{
    WorkerProbeWorkspace probes;
    WorkerMovement entering;
    WorkerPoint wander_point;
    WorkerBounds bounds_result;
    WorkerPoint destination;
    WorkerPoint coordinates_result;
    WorkerPoint farm_barn_result;
    WorkerPoint farm_coop_result;
    WorkerPoint barn_result;
    WorkerPoint coop_result;
    WorkerMovement task_wait;
    WorkerPoint warp_point;
    WorkerPoint warp_barn_result;
    WorkerPoint warp_coop_result;
    WorkerPoint warp_farm_barn_result;
    WorkerPoint warp_farm_coop_result;
    u32 maximum_wait;
    u32 travel_wait;
    WorkerMovement leaving;
    WorkerMovement *movement;
    u16 *wait;
    s32 origin_x;
    s32 origin_y;
    WorkerBounds bounds;
};
typedef char WorkerStateFrameSize[sizeof(WorkerStateFrame) == 0xA4 ? 1 : -1];

inline WorkerClock * ReadWorkerClock(WorkerServices * services)
{
    register WorkerClock * (*method)(WorkerServices *) asm("r1");
    register WorkerServices * world asm("r10") = services;
    asm("mov r2, %1\n\t"
        "ldr r0, [r2]\n\t"
        "mov r3, #162\n\t"
        "lsl r3, r3, #1\n\t"
        "add r0, r0, r3\n\t"
        "ldr %0, [r0]"
        : "=l"(method) : "h"(world) : "r0", "r2", "r3", "cc", "memory");
    register WorkerServices * receiver asm("r0") = world;
    return method(receiver);
}

}
struct WorkerStateStack
{
    u32 outgoing[2];
    WorkerStateFrame frame;
};
typedef char WorkerStateStackSize[sizeof(WorkerStateStack) == 0xAC ? 1 : -1];

void UpdateSpriteWorkerState(WorkerEntity *input_self, WorkerUpdate *input_update)
{
    WorkerEntity * self = input_self;
    WorkerUpdate * update = input_update;
    register WorkerRecord * worker asm("r8");
    register WorkerServices * services asm("r10");
    register WorkerRecord * countdown_record asm("r6");
    register u8 * sprite asm("r4");
    register WorkerMovement * retry_movement asm("r5");
    WorkerStateStack storage;
    register WorkerStateStack * stack asm("sp");
    asm("" : "=r"(stack));
    WorkerClock *clock;
    WorkerEffect *effect;

    register WorkerTarget *target_task asm("r9");
    register s32 exit_x asm("r1");
    s32 vertical_speed;
    s32 horizontal_speed;
    s32 exit_speed;
    register s32 work_speed asm("r6");
    register s32 target_x_distance asm("r0");
    register s32 target_y_distance asm("r0");
    WorkerPoint warp_result;
    s32 left_of_exit;
    register u32 idle_timer asm("r0");
    u16 animation_timer;
    u32 wander_timer;
    u16 task_timer;
    register s32 current_map asm("r5");
    register u32 next_animation_timer asm("r0");
    u32 next_animation;
    u32 state;
    u32 travel_distance;
    u32 exit_facing;
    u32 destination_map;
    register u32 target_map asm("r6");
    u8 retries;
    u32 remaining_retries;
    register u32 returning_home asm("r1");
    register u32 previous_facing asm("r4");
    register u32 wander_facing asm("r8");

    register WorkerRecord * raw_record asm("r0") = self->record;
    asm("mov %0, %1" : "=h"(worker) : "l"(raw_record));
    register WorkerServices * raw_services asm("r1") = self->services;
    asm("mov %0, %1" : "=h"(services) : "l"(raw_services));
    state = raw_record->state;
    switch (state)
    {
    case WORKER_INACTIVE:
    default:
        if (update->enabled == 0)
        {

        }
        else if (GetWorkerCurrentTask(worker) == 3)
        {

        }
        else if (GetWorkerWorkDaysLeft(worker) == 0)
        {

        }
        else
        {
            clock = ReadWorkerClock(services);
            if ((0x1F & *reinterpret_cast<u8 const *>(&clock->time)) != 6)
            {

            }
            else if (((u32) (clock->time << 0x15) >> 0x1A) != (self->sprite + 1))
            {

            }
            else if ((u32) (clock->day - 3) > 1U)
            {
                SetWorkerWorldPosition(self, WORKER_FARM, 0x168, -8);
                asm volatile("add r1, sp, %1\n\tmov r0, %0\n\tbl method_0809E7D0__13HarvestSprite"
                    : : "h"(worker), "I"(8 + offsetof(WorkerStateFrame, entering))
                    : "r0", "r1", "r2", "r3", "r12", "lr", "cc", "memory");
                SetSpriteWorkerMovementState(self, 1U, 0U, 0x8000);
            }
            else
            {
                FinishWorkerDay(worker);
            }
        }
        break;
    case WORKER_ENTERING:
        if (self->map != WORKER_FARM)
        {
            SetWorkerWorldPosition(self, WORKER_FARM, 0x168, -8);
            SetSpriteWorkerMovementState(self, 1U, 0U, 0x8000);
        }
        {
            register s32 position asm("r0");
            asm("mov r4, #14\n\tldrsh %0, [%1, r4]" : "=l"(position) : "l"(self) : "r4", "cc");
            if (position <= 119)
            goto animate_worker;
            goto choose_task;
        }
    case WORKER_WANDERING:
        {
            register u32 timer asm("r0");
            asm volatile("mov %0, %4\n\t"
                "add %0, #32\n\t"
                "str %0, %3\n\t"
                "mov %1, %4\n\t"
                "ldrh %2, [%1, #32]"
                : "=&l"(retry_movement), "=&l"(countdown_record), "=l"(timer), "=m"(stack->frame.movement)
                : "h"(worker) : "cc", "memory");
            wander_timer = timer;
        }
        if (wander_timer != 0)
        goto wander_countdown;
        if ((TryReturnSpriteWorkerHome(self) << 0x18) != 0)
        {

        }
        else
        {
            retries = retry_movement->retry;
            if (((retries == 0) || (remaining_retries = retries - 1, retry_movement->retry = remaining_retries, ((remaining_retries << 0x18) == 0))) && ((TryAssignSpriteWorkerTask(self) << 0x18) != 0))
            {

            }
            else
            {
                register WorkerWanderChoice const * choices asm("r5") = reinterpret_cast<WorkerWanderChoice const *>(0x080F143C);
                asm("" : "+l"(choices));
                register u32 selected asm("r0") = ChooseWeightedEntityMovement(choices, 5);
                register WorkerWanderChoice const * choice asm("r4");
                asm("lsl %0, %1, #2\n\tadd %0, %0, %2" : "=l"(choice) : "l"(selected), "l"(choices) : "cc");
                register u32 point_zero asm("r6") = 0;
                asm("" : "+l"(point_zero));
                {
                    register WorkerMovement * movement asm("r1");
                    asm("ldr %0, %1" : "=l"(movement) : "m"(stack->frame.movement));
                    movement->movement = selected;
                }
                register u32 ticks asm("r5") = 60;
                asm("" : "+l"(ticks));
                u32 random_wait = RollEntityMovementRandom(choice->range * ticks);
                {
                    register u32 duration asm("r1") = choice->minimum * ticks + random_wait;
                    asm("" : "+l"(duration));
                    register WorkerMovement * movement asm("r2");
                    asm("ldr %0, %1" : "=l"(movement) : "m"(stack->frame.movement));
                    movement->timer = duration;
                }
                register s32 map asm("r4") = self->map;
                asm("" : "+l"(map));
                register WorkerPoint * point asm("r9");
                {
                    register WorkerPoint * initial asm("r0") = &stack->frame.wander_point;
                    initial->x = point_zero;
                    initial->y = point_zero;
                    asm("mov %0, %1" : "=h"(point) : "l"(initial));
                }
                switch (map)
                {
                case WORKER_FARM:
                    {
                        register u32 coordinate asm("r0") = RollEntityMovementRandom(72) + 128;
                        asm volatile("mov r3, %1\n\tstrh %0, [r3]" : : "l"(coordinate), "h"(point) : "r3", "memory");
                    }
                    {
                        register u32 coordinate asm("r0") = RollEntityMovementRandom(72);
                        register u32 offset asm("r5") = 296;
                        asm("" : "+l"(offset));
                        coordinate += offset;
                        asm volatile("mov r6, %1\n\tstrh %0, [r6, #2]" : : "l"(coordinate), "h"(point) : "r6", "memory");
                    }
                    break;
                case WORKER_BARN:
                    {
                        register u32 coordinate asm("r0") = RollEntityMovementRandom(104) + 72;
                        asm volatile("mov r1, %1\n\tstrh %0, [r1]" : : "l"(coordinate), "h"(point) : "r1", "memory");
                    }
                    {
                        register u32 coordinate asm("r0") = RollEntityMovementRandom(48);
                        coordinate += 96;
                        asm volatile("mov r2, %1\n\tstrh %0, [r2, #2]" : : "l"(coordinate), "h"(point) : "r2", "memory");
                    }
                    break;
                case WORKER_COOP:
                    {
                        register u32 coordinate asm("r0") = RollEntityMovementRandom(64) + 144;
                        asm volatile("mov r3, %1\n\tstrh %0, [r3]" : : "l"(coordinate), "h"(point) : "r3", "memory");
                    }
                    {
                        register u32 coordinate asm("r0") = RollEntityMovementRandom(48);
                        coordinate += 112;
                        asm volatile("mov r5, %1\n\tstrh %0, [r5, #2]" : : "l"(coordinate), "h"(point) : "r5", "memory");
                    }
                    break;
                }
                wander_facing = self->facing;
                asm("" : "+h"(wander_facing));
                register WorkerServices * map_services asm("r6") = services;
                asm("" : "+l"(map_services));
                register WorkerServicesMethods * methods asm("r1") = map_services->methods;
                register WorkerMap * output asm("r0") = reinterpret_cast<WorkerMap *>(&storage.frame.probes);
                asm volatile("" : "+l"(output) : "l"(methods) : "memory");
                register void (*method)(WorkerMap *, WorkerServices *, u32) asm("r3") = methods->get_map;
                method(output, services, map);
                self->methods->get_bounds(&stack->frame.bounds_result, self);
                asm volatile("ldr r0, %2\n\t"
                    "ldr r1, %3\n\t"
                    "str r0, %0\n\t"
                    "str r1, %1"
                    : "=m"(reinterpret_cast<u32 *>(&stack->frame.bounds)[0]), "=m"(reinterpret_cast<u32 *>(&stack->frame.bounds)[1])
                    : "m"(reinterpret_cast<u32 *>(&stack->frame.bounds_result)[0]), "m"(reinterpret_cast<u32 *>(&stack->frame.bounds_result)[1])
                    : "r0", "r1", "memory");
                register WorkerProbe * probe asm("r4") = &stack->frame.probes.custom.probe;
                asm("" : "+l"(probe));
                register u32 initial_step asm("r1") = 32;
                asm("" : "+l"(initial_step));
                register u32 probe_step asm("r10");
                asm("mov %0, %1" : "=h"(probe_step) : "l"(initial_step));
                register u32 zero asm("r5") = 0;
                asm("" : "+l"(zero));
                register s32 down asm("r1") = 33;
                asm("" : "+l"(down));
                stack->frame.probes.custom.probe.down = down;
                register s32 opposite asm("r0");
                asm("mov %0, %1\n\tneg %0, %0" : "=l"(opposite) : "I"(33) : "cc");
                probe->up = opposite;
                probe->left = opposite;
                probe->right = down;
                stack->frame.probes.custom.probe.map = *reinterpret_cast<WorkerMap *>(&stack->frame.probes);
                asm volatile("ldr r0, %2\n\t"
                    "ldr r1, %3\n\t"
                    "str r0, %0\n\t"
                    "str r1, %1"
                    : "=m"(reinterpret_cast<u32 *>(&stack->frame.probes.custom.probe.bounds)[0]), "=m"(reinterpret_cast<u32 *>(&stack->frame.probes.custom.probe.bounds)[1])
                    : "m"(reinterpret_cast<u32 *>(&stack->frame.bounds)[0]), "m"(reinterpret_cast<u32 *>(&stack->frame.bounds)[1])
                    : "r0", "r1", "memory");
                register u32 final_step asm("r1") = probe_step;
                asm("" : "+l"(final_step));
                probe->step = final_step;
                probe->horizontal_lookahead = zero;
                probe->vertical_lookahead = zero;
                register u32 next_facing asm("r2");
                asm volatile("mov r2, #10\n\t"
                    "ldrsh r0, [%1, r2]\n\t"
                    "mov r3, #14\n\t"
                    "ldrsh r1, [%1, r3]\n\t"
                    "mov r5, %2\n\t"
                    "mov r6, #0\n\t"
                    "ldrsh r2, [r5, r6]\n\t"
                    "add r3, sp, %5\n\t"
                    "mov r5, #2\n\t"
                    "ldrsh r3, [r3, r5]\n\t"
                    "str %3, [sp]\n\t"
                    "mov r6, %4\n\t"
                    "str r6, [sp, #4]\n\t"
                    "bl ChooseEntityFacingTowardPoint\n\t"
                    "add %0, r0, #0"
                    : "=l"(next_facing)
                    : "l"(self), "h"(point), "l"(probe), "h"(wander_facing), "I"(8 + offsetof(WorkerStateFrame, wander_point))
                    : "r0", "r1", "r3", "r5", "r6", "r12", "lr", "cc", "memory");

                SetSpriteWorkerMovementState(self, stack->frame.movement->movement, next_facing, 0x8000);
            }
        }
        goto animate_worker;
    wander_countdown:
        {
            register u32 timer asm("r0") = wander_timer;
            asm volatile("sub %0, #1\n\tmov r1, %1\n\tstrh %0, [r1, #32]" : "+l"(timer) : "h"(worker) : "r1", "cc", "memory");
        }
        goto animate_worker;
    case WORKER_WORKING:
        {
            register u16 * wait_pointer asm("r2") = &worker->movement.timer;
            asm("str %1, %0" : "=m"(stack->frame.wait) : "l"(wait_pointer));
        }
        sprite = reinterpret_cast<u8 *>(self) + offsetof(WorkerEntity, sprite);
        asm("" : "+l"(sprite));
        asm("ldrb r0, [%1]\n\t"
            "ldr r1, [%2, #56]\n\t"
            "lsl r0, r0, #3\n\t"
            "add r1, r1, r0\n\t"
            "mov %0, r1"
            : "=h"(target_task) : "l"(sprite), "l"(self) : "r0", "r1", "cc", "memory");
        target_map = GetSpriteWorkTargetMap(target_task, self->farm, services);
        asm("" : "+l"(target_map));
        asm volatile("ldrh %0, [%1, #4]\n\t"
            "mov r0, #10\n\t"
            "ldrsh r3, [%1, r0]\n\t"
            "str r3, [sp, %2]\n\t"
            "mov r2, #14\n\t"
            "ldrsh r1, [%1, r2]\n\t"
            "str r1, [sp, %3]\n\t"
            "add r0, sp, %4\n\t"
            "strh r3, [r0]\n\t"
            "strh r1, [r0, #2]"
            : "=l"(current_map)
            : "l"(self), "I"(8 + offsetof(WorkerStateFrame, origin_x)), "I"(8 + offsetof(WorkerStateFrame, origin_y)), "I"(8 + offsetof(WorkerStateFrame, destination))
            : "r0", "r1", "r2", "r3", "cc", "memory");
        if (target_map == current_map)
        {
            register __typeof__(self->farm) farm asm("r2");
            asm("ldr %0, [%1, #60]" : "=l"(farm) : "l"(self) : "memory");
            GetSpriteWorkTargetCoordinates(&stack->frame.coordinates_result, target_task, farm, services);
            asm volatile("ldr r0, %0\n\tstr r0, [sp, %1]" : :
                "m"(*reinterpret_cast<u32 *>(&stack->frame.coordinates_result)),
                "I"(8 + offsetof(WorkerStateFrame, destination)) : "r0", "memory");
        }
        else
        {
            switch (current_map)
            {
            case WORKER_FARM:
                if (target_map != 0x11)
                {
                    if (target_map == 0x25)
                    {
                        GetWorkerFarmBarnEntrance(&stack->frame.farm_barn_result);
                        asm volatile("ldr r0, %0\n\tstr r0, [sp, %1]" : :
                            "m"(*reinterpret_cast<u32 *>(&stack->frame.farm_barn_result)),
                            "I"(8 + offsetof(WorkerStateFrame, destination)) : "r0", "memory");
                    }
                    else
                    {
                        goto unavailable_target;
                    }
                }
                else
                {
                    GetWorkerFarmCoopEntrance(&stack->frame.farm_coop_result);
                    asm volatile("ldr r0, %0\n\tstr r0, [sp, %1]" : :
                        "m"(*reinterpret_cast<u32 *>(&stack->frame.farm_coop_result)),
                        "I"(8 + offsetof(WorkerStateFrame, destination)) : "r0", "memory");
                }
                break;
            case WORKER_BARN:
                GetWorkerBarnEntrance(&stack->frame.barn_result);
                asm volatile("ldr r0, %0\n\tstr r0, [sp, %1]" : :
                    "m"(*reinterpret_cast<u32 *>(&stack->frame.barn_result)),
                    "I"(8 + offsetof(WorkerStateFrame, destination)) : "r0", "memory");
                break;
            case WORKER_COOP:
                GetWorkerCoopEntrance(&stack->frame.coop_result);
                asm volatile("ldr r0, %0\n\tstr r0, [sp, %1]" : :
                    "m"(*reinterpret_cast<u32 *>(&stack->frame.coop_result)),
                    "I"(8 + offsetof(WorkerStateFrame, destination)) : "r0", "memory");
                break;
            default:
            unavailable_target:
                target_map = WORKER_NO_ROUTE;
            }
        }
        if (target_map != WORKER_NO_ROUTE)
        {
            asm("add r3, sp, %2\n\t"
                "mov r2, #0\n\t"
                "ldrsh %0, [r3, r2]\n\t"
                "ldr r1, %1\n\t"
                "sub %0, %0, r1"
                : "=l"(target_x_distance) : "m"(stack->frame.origin_x), "I"(8 + offsetof(WorkerStateFrame, destination))
                : "r1", "r2", "r3", "cc", "memory");
            if (target_x_distance < 0)
            {
                target_x_distance = 0 - target_x_distance;
            }
            if (target_x_distance <= 7)
            {
                asm("mov r3, %2\n\t"
                    "add r3, sp\n\t"
                    "mov r2, #0\n\t"
                    "ldrsh %0, [r3, r2]\n\t"
                    "ldr r1, %1\n\t"
                    "sub %0, %0, r1"
                    : "=l"(target_y_distance) : "m"(stack->frame.origin_y), "I"(10 + offsetof(WorkerStateFrame, destination))
                    : "r1", "r2", "r3", "cc", "memory");
                if (target_y_distance < 0)
                {
                    target_y_distance = 0 - target_y_distance;
                }
                if (target_y_distance <= 7)
                {
                    returning_home = TryReturnSpriteWorkerHome(self);
                    asm("" : "+l"(returning_home));
                    if (returning_home != 0)
                    {

                    }
                    else if (target_map == current_map)
                    {
                        if ((CompleteSpriteWorkerTarget(self) << 0x18) == 0)
                        {
                            goto choose_task;
                        }
                        register u32 mask asm("r1") = 0xFFFF0000;
                        asm("" : "+l"(mask));
                        asm volatile("ldr r0, %2\n\t"
                            "and r0, %0\n\t"
                            "mov %0, #60\n\t"
                            "orr r0, %0\n\t"
                            "str r0, %1"
                            : "+l"(mask), "=m"(*reinterpret_cast<u32 *>(&stack->frame.task_wait))
                            : "m"(*reinterpret_cast<u32 *>(&stack->frame.task_wait)) : "r0", "cc", "memory");
                        MarkWorkerTargetWait(worker, &stack->frame.task_wait);
                        SetSpriteWorkerMovementState(self, 4, self->facing, 0);
                    }
                    else
                    {
                        destination_map = 2;
                        register WorkerPoint * warp asm("r8");
                        {
                            register WorkerPoint * initial asm("r0") = &stack->frame.warp_point;
                            asm volatile("strh %2, [%1]\n\tstrh %2, [%1, #2]\n\tmov %0, %1"
                                : "=h"(warp) : "l"(initial), "l"(returning_home) : "memory");
                        }
                        switch (current_map)
                        {
                        case WORKER_FARM:
                            if (target_map != 0x11)
                            {
                                if (target_map == 0x25)
                                {
                                    destination_map = 0x25;
                                    GetWorkerBarnEntrance(&stack->frame.warp_barn_result);
                                    warp_result = stack->frame.warp_barn_result;
                                    goto copy_warp_point;
                                }
                            }
                            else
                            {
                                destination_map = 0x11;
                                GetWorkerCoopEntrance(&stack->frame.warp_coop_result);
                                warp_result = stack->frame.warp_coop_result;
                                goto copy_warp_point;
                            }
                            break;
                        case WORKER_BARN:
                            GetWorkerFarmBarnEntrance(&stack->frame.warp_farm_barn_result);
                            warp_result = stack->frame.warp_farm_barn_result;
                            goto copy_warp_point;
                        case WORKER_COOP:
                            GetWorkerFarmCoopEntrance(&stack->frame.warp_farm_coop_result);
                            warp_result = stack->frame.warp_farm_coop_result;
                            goto copy_warp_point;
                        }
                        goto warp_location;
                    copy_warp_point:
                        stack->frame.warp_point = warp_result;
                    warp_location:
                        register s32 warp_x asm("r2");
                        register s32 warp_y asm("r3");
                        asm("mov r3, %2\n\t"
                            "mov r5, #0\n\t"
                            "ldrsh %0, [r3, r5]\n\t"
                            "add r0, sp, %3\n\t"
                            "mov r6, #2\n\t"
                            "ldrsh %1, [r0, r6]"
                            : "=l"(warp_x), "=l"(warp_y) : "h"(warp), "I"(8 + offsetof(WorkerStateFrame, warp_point))
                            : "r0", "r5", "r6", "memory");
                        SetWorkerWorldPosition(self, destination_map, warp_x, warp_y);
                        SetSpriteWorkerMovementState(self, 0U, (u32) self->facing, 0);
                        asm volatile("mov r0, #0\n\tldr r1, %0\n\tstrh r0, [r1]" : : "m"(stack->frame.wait) : "r0", "r1", "memory");
                    }
                }
                else
                {
                    goto travel_to_target;
                }
            }
            else
            {
                goto travel_to_target;
            }
        }
        else
        {
        travel_to_target:
            register u16 * waiting asm("r2");
            asm("ldr %0, %1" : "=l"(waiting) : "m"(stack->frame.wait));
            task_timer = *waiting;
            if (task_timer == 0)
            {
                if ((TryReturnSpriteWorkerHome(self) << 0x18) != 0)
                {

                }
                else
                {
                    register __typeof__(target_task) target asm("r0");
                    register __typeof__(self->farm) farm asm("r1");
                    asm("ldrb r1, [%2]\n\t"
                        "ldr %0, [%3, #56]\n\t"
                        "lsl r1, r1, #3\n\t"
                        "add %0, %0, r1\n\t"
                        "ldr %1, [%3, #60]"
                        : "=l"(target), "=l"(farm) : "l"(sprite), "l"(self) : "cc", "memory");
                    if ((CanSpriteWorkerCompleteTarget(target, farm, services) << 0x18) != 0)
                    {
                        work_speed = ComputeSpriteWorkSpeed(GetWorkerTaskExperience(worker, GetWorkerCurrentTask(worker)));
                        register s32 delta_y asm("r0");
                        register s32 delta_x asm("r1");
                        register WorkerPoint * destination asm("r5");
                        asm("add r4, sp, %5\n\t"
                            "mov r3, #0\n\t"
                            "ldrsh %1, [r4, r3]\n\t"
                            "add %2, r4, #0\n\t"
                            "mov r2, #2\n\t"
                            "ldrsh %0, [%2, r2]\n\t"
                            "ldr r3, %3\n\t"
                            "sub %0, %0, r3\n\t"
                            "ldr r4, %4\n\t"
                            "sub %1, %1, r4"
                            : "=l"(delta_y), "=l"(delta_x), "=l"(destination)
                            : "m"(stack->frame.origin_y), "m"(stack->frame.origin_x), "I"(8 + offsetof(WorkerStateFrame, destination))
                            : "r2", "r3", "r4", "cc", "memory");
                        if (delta_x < 0)
                        {
                            delta_x = 0 - delta_x;
                        }
                        if (delta_y < 0)
                        {
                            delta_y = 0 - delta_y;
                        }
                        travel_distance = delta_x + delta_y;
                        u32 quotient = (u32) ((s32) (((s32) (travel_distance + (travel_distance >> 0x1F)) >> 1) << 0x10) / work_speed);
                        register u32 * duration asm("r3") = &stack->frame.travel_wait;
                        asm("" : "+l"(duration));
                        *duration = quotient;
                        register u32 cap asm("r2") = 180;
                        asm("" : "+l"(cap));
                        register u32 * chosen asm("r0") = &stack->frame.maximum_wait;
                        *chosen = cap;
                        register u32 candidate asm("r1") = *duration;
                        asm("" : "+l"(candidate));
                        if (cap > candidate)
                        chosen = duration;
                        *stack->frame.wait = RollEntityMovementRandom(*chosen);
                        previous_facing = self->facing;
                        InitializeEntityCollisionProbe(&stack->frame.probes.default_probe);
                        register s32 target_x asm("r2");
                        register s32 target_y asm("r3");
                        asm volatile("add r0, sp, %4\n\t"
                            "mov r3, #0\n\t"
                            "ldrsh %0, [r0, r3]\n\t"
                            "mov r1, #2\n\t"
                            "ldrsh %1, [%2, r1]\n\t"
                            "add %2, sp, #8\n\t"
                            "str %2, [sp]\n\t"
                            "str %3, [sp, #4]"
                            : "=l"(target_x), "=l"(target_y), "+l"(destination)
                            : "l"(previous_facing), "I"(8 + offsetof(WorkerStateFrame, destination))
                            : "r0", "r1", "cc", "memory");
                        asm volatile("ldr r0, %2\n\t"
                            "ldr r1, %3\n\t"
                            "bl ChooseEntityFacingTowardPoint\n\t"
                            "add %0, r0, #0"
                            : "+l"(target_x), "+l"(target_y)
                            : "m"(stack->frame.origin_x), "m"(stack->frame.origin_y)
                            : "r0", "r1", "r12", "lr", "cc", "memory");
                        SetSpriteWorkerMovementState(self, 1, target_x, work_speed);
                    }
                    else
                    {
                        goto choose_task;
                    }
                }
            }
            else
            {
                register u32 timer asm("r0") = task_timer;
                asm volatile("sub %0, #1\n\tldr r6, %1\n\tstrh %0, [r6]" : "+l"(timer) : "m"(stack->frame.wait) : "r6", "cc", "memory");
            }
        }
        break;
    case WORKER_WAITING:
        asm("mov r1, %1\n\tldrh %0, [r1, #32]" : "=l"(idle_timer) : "h"(worker) : "r1", "memory");
        if (idle_timer == 0)
        {
            if ((TryReturnSpriteWorkerHome(self) << 0x18) == 0)
            {
            choose_task:
                ChooseSpriteWorkerNextTask(self);
            }
        }
        else
        {
            {
                register u32 timer asm("r0") = idle_timer;
                asm volatile("sub %0, #1\n\tmov r2, %1\n\tstrh %0, [r2, #32]" : "+l"(timer) : "h"(worker) : "r2", "cc", "memory");
            }
        }
        break;
    case WORKER_LEAVING:
        asm("mov r3, #10\n\tldrsh %0, [%1, r3]" : "=l"(exit_x) : "l"(self) : "r3", "memory");
        if (exit_x == 0x168)
        {
            if ((s32) self->y_speed >= 0)
            {
                SetSpriteWorkerMovementState(self, 1U, 1U, 0x8000);
            }
            else
            {
                register s32 y asm("r1");
                asm("mov r4, #14\n\tldrsh %0, [%1, r4]" : "=l"(y) : "l"(self) : "r4", "memory");
                if (y <= -8)
                {
                    FinishWorkerDay(worker);
                    asm volatile("add r1, sp, %1\n\tmov r0, %0\n\tbl method_0809E7C8__13HarvestSprite"
                        : : "h"(worker), "I"(8 + offsetof(WorkerStateFrame, leaving))
                        : "r0", "r1", "r2", "r3", "r12", "lr", "cc", "memory");
                    register u32 home_sprite asm("r1");
                    asm("add r0, %1, #0\n\tadd r0, #48\n\tldrb %0, [r0]" : "=l"(home_sprite) : "l"(self) : "r0", "cc", "memory");
                    GetHarvestSpriteHomeLocation(&stack->frame.probes.home, home_sprite);
                    register WorkerEntity * receiver asm("r0");
                    register __typeof__(stack->frame.probes.home) * home asm("r1");
                    asm("add %0, %2, #0\n\tadd %1, sp, #8" : "=l"(receiver), "=l"(home) : "l"(self) : "cc");
                    SetWorkerActorLocation(receiver, home);
                    SetSpriteWorkerMovementState(self, 0, self->facing, 0);
                }
            }
        }
        else
        {
            exit_speed = self->x_speed;
            left_of_exit = 0;
            if ((s32) exit_x <= 0x167)
            {
                left_of_exit = 1;
            }
            register u32 left asm("r0") = left_of_exit;
            asm("" : "+l"(left));
            if (left != 0)
            {
                if (exit_speed > 0)
                {

                }
                else
                {
                    goto update_exit_direction;
                }
            }
            else if (exit_speed >= 0)
            {
            update_exit_direction:
                exit_facing = 2;
                if (left != 0)
                {
                    exit_facing = 3;
                }
                SetSpriteWorkerMovementState(self, 1U, exit_facing, 0x8000);
            }
        }
        break;
    }
animate_worker:
    if (self->refresh_animation != 0)
    {
        next_animation = GetSpriteTaskAnimation(self, (u32) self->work_animation);
        if (self->animation != next_animation)
        {
            SetWorkerActorAnimation(self, next_animation);
        }
        self->refresh_animation = 0;
    }
    vertical_speed = self->y_speed;
    if (vertical_speed != 0)
    {
        self->y.q16 += vertical_speed;
    }
    horizontal_speed = self->x_speed;
    if (horizontal_speed != 0)
    {
        self->x.q16 += horizontal_speed;
    }
    animation_timer = self->animation_timer;
    if (animation_timer != 0)
    {
        next_animation_timer = animation_timer - 1;
    }
    else
    {
        next_animation_timer = self->animation_period;
    }
    self->animation_timer = next_animation_timer;
    effect = self->effect;
    if (effect != 0)
    {
        effect->methods->tick(effect);
    }
}
