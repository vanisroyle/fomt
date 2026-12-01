#include <stddef.h>

extern "C" {
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct ScheduleNpcEntity ScheduleNpcEntity;
typedef struct ScheduleServices ScheduleServices;
typedef struct ScheduleClock { u32 day; u8 reserved[6]; u16 time; } ScheduleClock;
typedef struct ScheduleBounds { s16 left, top, right, bottom; } ScheduleBounds;
typedef struct ScheduleMethods {
    u8 reserved00[12];
    void (*get_bounds)(ScheduleBounds *, ScheduleNpcEntity *);
    u8 reserved10[44];
    void (*refresh_path)(ScheduleNpcEntity *, s32);
} ScheduleMethods;
typedef struct ScheduleServicesMethods {
    u8 reserved00[20];
    s32 (*get_map)(ScheduleServices *);
    u8 reserved18[40];
    ScheduleNpcEntity * (*get_actor)(ScheduleServices *, u32);
    u8 reserved44[256];
    ScheduleClock * (*get_clock)(ScheduleServices *);
} ScheduleServicesMethods;
struct ScheduleServices { ScheduleServicesMethods * methods; };
typedef struct ScheduleWaypoint {
    s16 coordinate, line_coordinate;
    union __attribute__((packed))
    {
        u16 wait_ticks;
        u8 line_flags;
    };
    u8 flags, reserved;
} ScheduleWaypoint;
typedef struct SchedulePath {
    ScheduleWaypoint * points;
    u16 point_count;
    u8 reserved06[5];
    u8 flags;
} SchedulePath;
typedef struct ScheduleSegment { u16 start_time, reserved; SchedulePath * path; } ScheduleSegment;
typedef struct ScheduleDay { u16 segment_count, reserved; ScheduleSegment * segments; } ScheduleDay;
typedef struct ScheduleTable { u8 reserved00[8]; ScheduleDay ** days; } ScheduleTable;
struct ScheduleNpcEntity {
    ScheduleServices * services;
    u16 map, enabled;
    s32 x_q16, y_q16;
    void * effects;
    ScheduleMethods * methods;
    s32 x_speed, y_speed;
    u8 reserved20[16];
    void * npc;
    u32 variant;
    ScheduleTable * schedule;
    u8 day_index, segment_index, point_index, pause_timer;
    u16 point_ticks;
};
struct ScheduledPathFrame {
    s32 line_x, line_x_speed, line_y, line_y_speed;
    ScheduleBounds line_bounds_result, line_bounds;
    ScheduleBounds line_actor_result, line_actor_bounds, line_next_bounds;
    s32 step_x, step_x_speed, step_y, step_y_speed;
    ScheduleBounds step_bounds_result, step_bounds;
    ScheduleBounds step_actor_result, step_actor_bounds, step_next_bounds;
    ScheduleDay * day;
    SchedulePath * path;
    s32 change;
    ScheduleWaypoint * line_point;
    s32 * line_speed;
    s32 line_start, line_next_q16, line_next, line_can_move;
    ScheduleWaypoint * step_point;
    s32 * step_position;
    s32 * step_speed;
    s32 step_start, step_next_q16, step_next, step_can_move;
    u8 * segment_index;
    u8 * point_index;
    u16 * point_ticks;
};
typedef char ScheduleWaypointSize[sizeof(ScheduleWaypoint) == 8 ? 1 : -1];
typedef char ScheduleWaypointFlagsOffset[offsetof(ScheduleWaypoint, flags) == 6 ? 1 : -1];
typedef char ScheduledPathFrameSize[sizeof(ScheduledPathFrame) == 188 ? 1 : -1];
typedef char ScheduleClockTimeOffset[offsetof(ScheduleClock, time) == 10 ? 1 : -1];
typedef char ScheduleClockMethodOffset[offsetof(ScheduleServicesMethods, get_clock) == 324 ? 1 : -1];
typedef char ScheduleDayIndexOffset[offsetof(ScheduleNpcEntity, day_index) == 60 ? 1 : -1];
typedef char SchedulePointIndexOffset[offsetof(ScheduleNpcEntity, point_index) == 62 ? 1 : -1];
typedef char SchedulePauseTimerOffset[offsetof(ScheduleNpcEntity, pause_timer) == 63 ? 1 : -1];
typedef char SchedulePointTicksOffset[offsetof(ScheduleNpcEntity, point_ticks) == 64 ? 1 : -1];
typedef char ScheduleStepFrameOffset[offsetof(ScheduledPathFrame, step_x) == 56 ? 1 : -1];
void UpdateNpcScheduledPath(ScheduleNpcEntity * self) __attribute__((section(".text.npc_extra.08035380")));

inline ScheduleClock * ReadScheduleClock(ScheduleServices *services)
{
    register ScheduleServices * world asm("r5") = services;
    register ScheduleClock * (*method)(ScheduleServices *) asm("r1");
    asm("ldr r0, [%1]\n\t"
        "mov r4, #162\n\t"
        "lsl r4, r4, #1\n\t"
        "add r0, r0, r4\n\t"
        "ldr %0, [r0]"
        : "=l"(method) : "l"(world) : "r0", "r4", "cc", "memory");
    register ScheduleServices * receiver asm("r0") = world;
    return method(receiver);
}

inline u32 ReadLineNpcMap(ScheduleNpcEntity * self)
{
    register u32 map asm("r2");
    asm("ldrh %0, [%1, #4]" : "=l"(map) : "l"(self) : "memory");
    return map;
}
inline u32 ReadStepNpcMap(ScheduleNpcEntity * self)
{
    register u32 map asm("r3");
    asm("ldrh %0, [%1, #4]" : "=l"(map) : "l"(self) : "memory");
    return map;
}

}
void UpdateNpcScheduledPath(ScheduleNpcEntity *input_self)
{
    ScheduledPathFrame storage;
    register ScheduledPathFrame * frame asm("r13");
    asm("" : "=r"(frame));
    ScheduleDay *day;
    ScheduleNpcEntity *step_player;
    ScheduleNpcEntity *line_player;
    register SchedulePath *segment_path asm("r3");
    ScheduleSegment *current_segment;
    register ScheduleServices *services asm("r5");
    ScheduleTable *schedule;
    register ScheduleWaypoint *points asm("r3");
    register ScheduleWaypoint *step_point asm("r3");
    register ScheduleWaypoint *line_point asm("r3");
    s16 line_left;
    register s32 line_target asm("r0");
    s16 line_right;
    s16 line_bottom;
    s16 line_top;
    register s32 *line_position asm("r10");
    register s32 step_position_q16 asm("r0");
    register s32 step_next_position_q16 asm("r0");
    register s32 line_position_q16 asm("r1");
    register s32 line_next_position_q16 asm("r1");
    register s32 step_start_coord asm("r2");
    register s32 line_start_coord asm("r3");
    register s32 step_next_coord asm("r4");
    register s32 step_delta asm("r7");
    register s32 line_next_coord asm("r7");
    s32 line_axis_value;
    register s32 target_before_start asm("r1");
    register s32 hours_since_six asm("r2");
    register s32 step_axis_value asm("r2");
    register s32 step_axis asm("r8");
    register s32 next_segment asm("r10");
    register s32 next_segment_value asm("r2");
    s32 step_dx;
    s32 line_dx;
    s32 line_timed_out;
    register s32 line_delta asm("r7");
    register s32 step_dy asm("r9");
    register u32 point_ticks asm("r0");
    register u32 packed_time asm("r3");
    register u32 point_count asm("r4");
    u16 npc_map;
    register u32 current_minutes asm("r1");
    register u32 segment_index asm("r1");
    register u32 point_index asm("r2");

    register ScheduleNpcEntity *self asm("r6") = input_self;
    asm("" : "+l"(self));
    services = self->services;
    schedule = self->schedule;
    if (schedule == NULL)
    {
        return;
    }
    register u32 day_index asm("r0") = (u32)input_self;
    asm("add %0, #60\n\tldrb %0, [%0]" : "+l"(day_index) : : "cc", "memory");
    day = schedule->days[day_index];
    frame->day = day;
    asm("" : "+m"(frame->day));
    if (day == NULL)
    {
        return;
    }
    segment_index = self->segment_index;
    frame->segment_index = &self->segment_index;
    asm("" : "+l"(segment_index), "+m"(frame->day));
    if ((u32) segment_index >= (u32) frame->day->segment_count)
    {
        return;
    }
    asm("lsl %0, %0, #3" : "+l"(segment_index) : : "cc");
    register ScheduleDay * current_day asm("r2");
    asm("ldr %0, %1" : "=l"(current_day) : "m"(frame->day));
    current_segment = (ScheduleSegment *)((u8 *)current_day->segments + segment_index);
    segment_path = current_segment->path;
    asm("" : "+l"(segment_path));
    frame->path = segment_path;
    asm("" : "+m"(frame->path));
    if (segment_path == NULL)
    {
        return;
    }
    ScheduleClock * clock = ReadScheduleClock(services);
    asm("ldrh %0, [%1, #10]" : "=l"(packed_time) : "l"(clock) : "memory");
    asm("lsl r0, %1, #27\n\t"
        "lsr r0, r0, #27\n\t"
        "sub %0, r0, #6"
        : "=l"(hours_since_six) : "l"(packed_time) : "r0", "cc");
    if (hours_since_six < 0)
    {
        hours_since_six += 0x18;
    }
    register u32 elapsed_hours asm("r1") = hours_since_six * 60;
    asm("" : "+l"(elapsed_hours));
    register u32 minutes asm("r0");
    asm("lsl %0, %1, #21\n\tlsr %0, %0, #26" : "=l"(minutes) : "l"(packed_time) : "cc");
    current_minutes = elapsed_hours + minutes;
    asm("" : "+l"(current_minutes));
    frame->change = 0;
    register SchedulePath * selected_path asm("r2") = frame->path;
    asm("" : "+l"(selected_path));
    points = selected_path->points;
    if (points == NULL)
    {
        goto update_empty_path;
    }
    point_count = selected_path->point_count;
    if (point_count == 0) goto update_empty_path;
    asm("add r0, %1, #0\n\t"
        "add r0, #62\n\t"
        "ldrb %0, [r0]\n\t"
        "str r0, %2"
        : "=l"(point_index) : "l"(self), "m"(frame->point_index) : "r0", "cc", "memory");
    if ((u32) point_index >= (u32) point_count)
    {
        return;
    }
    register SchedulePath * flag_path asm("r4");
    asm("ldr %0, %1" : "=l"(flag_path) : "m"(frame->path));
    if ((s32) (flag_path->flags << 0x1B) >= 0)
    {
        asm("lsl r0, %2, #3\n\tadd %0, %1, r0" : "=l"(line_point) : "l"(points), "l"(point_index) : "r0", "cc");
        frame->line_point = line_point;
        line_axis_value = 0;
        if ((line_point->line_flags << 0x1F) == 0)
        {
            line_axis_value = 1;
        }
        register s32 line_axis asm("r8") = line_axis_value;
        asm("" : "+h"(line_axis));
        frame->line_x = self->x_q16;
        frame->line_y = self->y_q16;
        frame->line_x_speed = self->x_speed;
        frame->line_y_speed = self->y_speed;
        if (line_axis_value != 0)
        {
            asm("mov %0, sp" : "=h"(line_position));
            register s32 * speed asm("r7");
            asm volatile("mov %0, sp\n\t"
                "add %0, #4\n\t"
                "str %0, %1" : "=l"(speed), "=m"(frame->line_speed) : : "cc");
        }
        else
        {
            register s32 * position asm("r0");
            asm("add %0, sp, #8" : "=l"(position));
            line_position = position;
            asm("" : "+h"(line_position));
            register s32 * speed asm("r1");
            asm volatile("mov %0, sp\n\t"
                "add %0, #12\n\t"
                "str %0, %1" : "=l"(speed), "=m"(frame->line_speed) : : "cc");
        }
        asm("mov r2, %1\n\tldr %0, [r2]" : "=l"(line_position_q16) : "h"(line_position) : "r2", "memory");
        line_start_coord = line_position_q16 >> 0x10;
        frame->line_start = line_start_coord;
        register s32 * speed_pointer asm("r4");
        asm("ldr %0, %1" : "=l"(speed_pointer) : "m"(frame->line_speed));
        register s32 speed_value asm("r0") = *speed_pointer;
        asm("" : "+l"(speed_value));
        line_next_position_q16 = line_position_q16 + speed_value;
        frame->line_next_q16 = line_next_position_q16;
        line_next_coord = line_next_position_q16 >> 0x10;
        frame->line_next = line_next_coord;
        line_delta = line_next_coord - line_start_coord;
        line_timed_out = 0;
        register s32 timeout_ticks asm("r2");
        register u16 * ticks_pointer asm("r0") = &self->point_ticks;
        asm("ldrh %0, [%1]" : "=l"(timeout_ticks) : "l"(ticks_pointer) : "memory");
        register s32 maximum_ticks asm("r1") = 750;
        asm("str %0, %1" : : "l"(ticks_pointer), "m"(frame->point_ticks), "l"(maximum_ticks) : "memory");
        if (timeout_ticks >= maximum_ticks)
        {
            line_timed_out = 1;
        }
        frame->line_can_move = 1;
        {
            register u32 pause_value asm("r2");
            register u8 * pause_pointer asm("r1");
            asm("add r0, %2, #0\n\t"
                "add r0, #63\n\t"
                "ldrb %0, [r0]\n\t"
                "add %1, r0, #0"
                : "=l"(pause_value), "=l"(pause_pointer) : "l"(self) : "r0", "cc", "memory");
            if (pause_value != 0)
            {
                register u32 zero asm("r4") = 0;
                asm("" : "+l"(zero));
                frame->line_can_move = zero;

                if (line_timed_out != 0)
                {
                    *pause_pointer = zero;
                }
                else
                {
                    register u32 decreased asm("r0") = pause_value - 1;
                    asm("" : "+l"(decreased));
                    *pause_pointer = decreased;
                }
                register u32 remaining asm("r0") = *pause_pointer;
                asm("" : "+l"(remaining));
                if (remaining == 0)
                {
                    register u32 one asm("r1") = 1;
                    asm("" : "+l"(one));
                    frame->change = one;
                }
            }
        }
        if ((line_timed_out == 0) && (line_delta != 0))
        {
            line_player = services->methods->get_actor(services, 0U);
            if ((line_player != NULL) && (line_player->map == ReadLineNpcMap(self)))
            {
                self->methods->get_bounds(&storage.line_bounds_result, self);
                frame->line_bounds = frame->line_bounds_result;
                register ScheduleBounds * line_own asm("r5") = &frame->line_bounds;
                asm("" : "+l"(line_own));
                line_player->methods->get_bounds(&frame->line_actor_result, line_player);
                frame->line_actor_bounds = frame->line_actor_result;
                register ScheduleBounds * line_actor asm("r4") = &frame->line_actor_bounds;
                asm("" : "+l"(line_actor));
                register u32 collision_axis asm("r3");
                asm("mov %0, %1" : "=l"(collision_axis) : "h"(line_axis));
                if (collision_axis != 0)
                {
                    line_dx = line_delta;
                    line_delta = 0;
                }
                else
                {
                    line_dx = 0;
                }
                register s32 line_dy asm("r9") = line_delta;
                asm("" : "+h"(line_dy));
                line_left = line_own->left;
                line_right = line_own->right;
                line_top = line_own->top;
                line_bottom = line_own->bottom;
                if ((s32) ((line_left - line_actor->right) & (line_actor->left - line_right) & (line_top - line_actor->bottom) & (line_actor->top - line_bottom)) >= 0)
                {
                    register ScheduleBounds * line_next_box asm("r3") = &frame->line_next_bounds;

                    {
                        register s32 left_value asm("r12") = line_left;
                        register s32 right_value asm("r8") = line_right;
                        register s32 top_value asm("r7") = line_top;
                        register s32 bottom_value asm("r5") = line_bottom;
                        asm volatile("mov r1, %1\n\t"
                            "add r0, %2, r1\n\t"
                            "strh r0, [%0]" : : "l"(line_next_box), "r"(left_value), "l"(line_dx) : "r0", "r1", "cc", "memory");
                        asm volatile("mov r1, %1\n\t"
                            "add r0, r1, %2\n\t"
                            "strh r0, [%0, #2]" : : "l"(line_next_box), "h"(line_dy), "l"(top_value) : "r0", "r1", "cc", "memory");
                        asm volatile("mov r7, %1\n\t"
                            "add r0, %2, r7\n\t"
                            "strh r0, [%0, #4]" : : "l"(line_next_box), "r"(right_value), "l"(line_dx) : "r0", "r7", "cc", "memory");
                        asm volatile("add r0, r1, %1\n\tstrh r0, [%0, #6]" : : "l"(line_next_box), "l"(bottom_value) : "r0", "cc", "memory");
                    }
                    register s32 separation asm("r1");
                    register s32 actor_value asm("r0");
                    register s32 next_value asm("r2");
                    asm("mov r0, #0\n\tldrsh %0, [%1, r0]" : "=l"(separation) : "l"(line_next_box) : "r0", "memory");
                    asm("mov r2, #4\n\tldrsh %0, [%1, r2]" : "=l"(actor_value) : "l"(line_actor) : "r2", "memory");
                    separation -= actor_value;
                    asm("mov r5, #0\n\tldrsh %0, [%1, r5]" : "=l"(actor_value) : "l"(line_actor) : "r5", "memory");
                    asm("mov r7, #4\n\tldrsh %0, [%1, r7]" : "=l"(next_value) : "l"(line_next_box) : "r7", "memory");
                    actor_value -= next_value;
                    separation &= actor_value;
                    asm("mov r2, #2\n\tldrsh %0, [%1, r2]" : "=l"(actor_value) : "l"(line_next_box) : "r2", "memory");
                    asm("mov r5, #6\n\tldrsh %0, [%1, r5]" : "=l"(next_value) : "l"(line_actor) : "r5", "memory");
                    actor_value -= next_value;
                    separation &= actor_value;
                    asm("mov r7, #2\n\tldrsh %0, [%1, r7]" : "=l"(actor_value) : "l"(line_actor) : "r7", "memory");
                    asm("mov r4, #6\n\tldrsh %0, [%1, r4]" : "=l"(next_value) : "l"(line_next_box) : "r4", "memory");
                    actor_value -= next_value;
                    separation &= actor_value;
                    if (separation < 0)

                    {
                        {
                            register u32 stopped asm("r5") = 0;
                            asm("" : "+l"(stopped));
                            frame->line_can_move = stopped;
                        }
                    }
                }
            }
        }
        register u32 line_can_move asm("r7");
        asm("ldr %0, %1" : "=l"(line_can_move) : "m"(frame->line_can_move));
        if (line_can_move != 0)
        {
            asm("ldr r1, %1\n\t"
                "mov r2, #2\n\t"
                "ldrsh %0, [r1, r2]" : "=l"(line_target) : "m"(frame->line_point) : "r1", "r2", "memory");
            register s32 start asm("r3");
            asm("ldr %0, %1" : "=l"(start) : "m"(frame->line_start));
            if (start == line_target) goto line_reached_target;
            register s32 next asm("r4");
            asm("ldr %0, %1" : "=l"(next) : "m"(frame->line_next));
            if (next != line_target)
            {
                target_before_start = 0;
                if ((s32) line_target < start)
                {
                    target_before_start = 1;
                }
                register s32 next_again asm("r5");
                asm("ldr %0, %1" : "=l"(next_again) : "m"(frame->line_next));
                if ((s32) line_target < next_again)
                {
                    if (target_before_start == 0)
                    {
                        goto line_reached_target;
                    }
                    goto line_advance_position;
                }
                if (target_before_start != 0)
                {
                    goto line_reached_target;
                }
                goto line_advance_position;
            }
        line_reached_target:
            {
                asm volatile("lsl %0, %0, #16\n\t"
                    "mov r7, %1\n\t"
                    "str %0, [r7]"
                    : "+l"(line_target) : "h"(line_position) : "r7", "cc", "memory");
                register u32 zero asm("r1") = 0;
                asm volatile("ldr r0, %0\n\tstr %1, [r0]" : : "m"(frame->line_speed), "l"(zero) : "r0", "memory");
                register u32 ordinal asm("r0");
                register u8 * index asm("r2");
                asm volatile("ldr %1, %2\n\t"
                    "ldrb %0, [%1]\n\t"
                    "add %0, #1\n\t"
                    "strb %0, [%1]\n\t"
                    "lsl %0, %0, #24\n\t"
                    "lsr %0, %0, #24"
                    : "=l"(ordinal), "=l"(index) : "m"(frame->point_index) : "cc", "memory");
                register u32 count asm("r3");
                asm("ldr %0, %1\n\tldrh %0, [%0, #4]" : "=l"(count) : "m"(frame->path) : "memory");
                if (ordinal < count)
                {
                    register u32 change asm("r4") = 1;

                    frame->change = change;
                    goto line_commit_motion;
                }
                register u8 * segment asm("r5");
                asm("ldr %0, %1" : "=l"(segment) : "m"(frame->segment_index));
                ordinal = *segment + 1;
                asm("" : "+l"(ordinal));
                register u32 segments asm("r7");
                asm("ldr %0, %1\n\tldrh %0, [%0]" : "=l"(segments) : "m"(frame->day) : "memory");
                if ((s32)ordinal >= (s32)segments)
                    return;
                register u8 * first asm("r0");
                asm volatile("ldr %0, %1\n\tstrb %2, [%0]" : "=l"(first) : "m"(frame->point_index), "l"(zero) : "memory");
                register u32 next_segment asm("r0") = *segment + 1;
                asm("" : "+l"(next_segment));
                *segment = next_segment;
                register u32 change asm("r1") = 2;

                frame->change = change;
                goto line_commit_motion;
            }
        line_advance_position:
            {
                register u32 next_position asm("r2");
                asm volatile("ldr %0, %1\n\t"
                    "mov r3, %2\n\t"
                    "str %0, [r3]" : "=l"(next_position)
                    : "m"(frame->line_next_q16), "h"(line_position) : "r3", "memory");
            }
        line_commit_motion:
            self->x_q16 = frame->line_x;
            self->y_q16 = frame->line_y;
            self->x_speed = frame->line_x_speed;
            self->y_speed = frame->line_y_speed;
            goto finish_schedule_update;
        }
        {
            register u16 * wait asm("r4");
            asm("ldr %0, %1" : "=l"(wait) : "m"(frame->point_ticks));
            register u32 ticks asm("r0") = *wait + 1;
            asm("" : "+l"(ticks));
            *wait = ticks;
        }
        goto finish_schedule_update;
    }
    else
    {
        asm("lsl r0, %2, #3\n\tadd %0, %1, r0" : "=l"(step_point) : "l"(points), "l"(point_index) : "r0", "cc");
        frame->step_point = step_point;
        step_axis_value = 0;
        if ((s32) (step_point->flags << 0x1D) >= 0)
        {
            step_axis_value = 1;
        }
        step_axis = step_axis_value;
        asm("" : "+h"(step_axis));
        next_segment_value = 0;
        register u8 * segment_pointer asm("r3");
        asm("ldr %0, %1" : "=l"(segment_pointer) : "m"(frame->segment_index));
        register s32 next_ordinal asm("r0");
        next_ordinal = *segment_pointer + 1;
        asm("" : "+l"(next_ordinal));
        register u32 segment_count asm("r4");
        asm("ldr %0, %1\n\tldrh %0, [%0]" : "=l"(segment_count) : "m"(frame->day) : "memory");
        if ((next_ordinal < (s32)segment_count) && (current_minutes >= (u32) current_segment[1].start_time))
        {
            next_segment_value = 1;
        }
        next_segment = next_segment_value;
        asm("" : "+h"(next_segment));
        if (next_segment_value != 0)
        {
            npc_map = self->map;
            if (npc_map != services->methods->get_map(services))
            {
                asm volatile("mov r0, #0\n\t"
                    "ldr r5, %0\n\t"
                    "strb r0, [r5]" : : "m"(frame->point_index) : "r0", "r5", "memory");
                goto advance_schedule_segment;
            }
        }
        register u16 * ticks_pointer asm("r1");
        ticks_pointer = &self->point_ticks;
        asm("ldrh %0, [%1]\n\tstr %1, %2" : "=l"(point_ticks) : "l"(ticks_pointer), "m"(frame->point_ticks) : "memory");
        if (point_ticks != 0) goto waiting_at_point;
        frame->step_x = self->x_q16;
        frame->step_y = self->y_q16;
        frame->step_x_speed = self->x_speed;
        frame->step_y_speed = self->y_speed;
        register u32 movement_axis asm("r1");
        asm("mov %0, %1" : "=l"(movement_axis) : "h"(step_axis));
        if (movement_axis != 0)
        {
            {
                register s32 * pointer asm("r2");
                asm volatile("mov %0, sp\n\t"
                    "add %0, #56\n\t"
                    "str %0, %1" : "=l"(pointer), "=m"(frame->step_position) : : "cc");
            }
            {
                register s32 * pointer asm("r3");
                asm volatile("mov %0, sp\n\t"
                    "add %0, #60\n\t"
                    "str %0, %1" : "=l"(pointer), "=m"(frame->step_speed) : : "cc");
            }
        }
        else
        {
            {
                register s32 * pointer asm("r4");
                asm volatile("mov %0, sp\n\t"
                    "add %0, #64\n\t"
                    "str %0, %1" : "=l"(pointer), "=m"(frame->step_position) : : "cc");
            }
            {
                register s32 * pointer asm("r7");
                asm volatile("mov %0, sp\n\t"
                    "add %0, #68\n\t"
                    "str %0, %1" : "=l"(pointer), "=m"(frame->step_speed) : : "cc");
            }
        }
        asm("ldr r1, %1\n\tldr %0, [r1]" : "=l"(step_position_q16) : "m"(frame->step_position) : "r1", "memory");
        step_start_coord = step_position_q16 >> 0x10;
        frame->step_start = step_start_coord;
        register s32 * speed_pointer asm("r3");
        asm("ldr %0, %1" : "=l"(speed_pointer) : "m"(frame->step_speed));
        register s32 speed_value asm("r1");
        speed_value = *speed_pointer;
        asm("" : "+l"(speed_value));
        step_next_position_q16 = step_position_q16 + speed_value;
        frame->step_next_q16 = step_next_position_q16;
        step_next_coord = step_next_position_q16 >> 0x10;
        frame->step_next = step_next_coord;
        step_delta = step_next_coord - step_start_coord;
        frame->step_can_move = 1;
        {
            register u32 pause_value asm("r2");
            register u8 * pause_pointer asm("r1");
            asm("add r0, %2, #0\n\t"
                "add r0, #63\n\t"
                "ldrb %0, [r0]\n\t"
                "add %1, r0, #0"
                : "=l"(pause_value), "=l"(pause_pointer) : "l"(self) : "r0", "cc", "memory");
            if (pause_value != 0)
            {
                register u32 zero asm("r3") = 0;
                asm("" : "+l"(zero));
                frame->step_can_move = zero;
                register u32 cancel asm("r4");
                asm("mov %0, %1" : "=l"(cancel) : "h"(next_segment));
                if (cancel != 0)
                {
                    *pause_pointer = zero;
                }
                else
                {
                    register u32 decreased asm("r0") = pause_value - 1;
                    asm("" : "+l"(decreased));
                    *pause_pointer = decreased;
                }
                register u32 remaining asm("r0") = *pause_pointer;
                asm("" : "+l"(remaining));
                if (remaining == 0)
                {
                    register u32 one asm("r1") = 1;
                    asm("" : "+l"(one));
                    frame->change = one;
                }
            }
        }
        register u32 collision_cancel asm("r2");
        asm("mov %0, %1" : "=l"(collision_cancel) : "h"(next_segment));
        if ((collision_cancel == 0) && (step_delta != 0))
        {
            step_player = services->methods->get_actor(services, 0U);
            if ((step_player != NULL) && (step_player->map == ReadStepNpcMap(self)))
            {
                self->methods->get_bounds(&frame->step_bounds_result, self);
                frame->step_bounds = frame->step_bounds_result;
                register ScheduleBounds * step_own asm("r5") = &frame->step_bounds;
                asm("" : "+l"(step_own));
                step_player->methods->get_bounds(&frame->step_actor_result, step_player);
                frame->step_actor_bounds = frame->step_actor_result;
                register ScheduleBounds * step_actor asm("r4") = &frame->step_actor_bounds;
                asm("" : "+l"(step_actor));
                register u32 collision_axis asm("r0");
                asm("mov %0, %1" : "=l"(collision_axis) : "h"(step_axis));
                if (collision_axis != 0)
                {
                    step_dx = step_delta;
                    register u32 zero asm("r1") = 0;
                    asm("mov %0, %1" : "=h"(step_dy) : "l"(zero));
                }
                else
                {
                    step_dx = 0;
                    asm("mov %0, %1" : "=h"(step_dy) : "l"(step_delta));
                }
                register s32 left asm("r3");
                register s32 left_saved asm("r8");
                asm("mov r7, #0\n\t"
                    "ldrsh %0, [%2, r7]\n\t"
                    "mov %1, %0" : "=l"(left), "=h"(left_saved) : "l"(step_own) : "r7", "memory");
                register s32 separation asm("r1");
                asm("mov r0, #4\n\tldrsh %0, [%1, r0]" : "=l"(separation) : "l"(step_actor) : "r0", "memory");
                separation = left - separation;
                register s32 actor_left asm("r0");
                asm("mov r3, #0\n\tldrsh %0, [%1, r3]" : "=l"(actor_left) : "l"(step_actor) : "r3", "memory");
                register s32 right asm("r7");
                register s32 right_saved asm("r12");
                asm("mov r3, #4\n\t"
                    "ldrsh %0, [%2, r3]\n\t"
                    "mov %1, %0" : "=l"(right), "=r"(right_saved) : "l"(step_own) : "r3", "memory");
                separation &= actor_left - right;
                register s32 top asm("r7");
                top = step_own->top;
                separation &= top - step_actor->bottom;
                register s32 actor_top asm("r0");
                asm("mov r3, #2\n\tldrsh %0, [%1, r3]" : "=l"(actor_top) : "l"(step_actor) : "r3", "memory");
                register s32 bottom asm("r5");
                bottom = step_own->bottom;
                separation &= actor_top - bottom;
                if (separation >= 0)
                {
                    register ScheduleBounds * step_next_box asm("r3") = &frame->step_next_bounds;

                    {
                        register s32 left_value asm("r8") = left_saved;
                        register s32 right_value asm("r12") = right_saved;
                        register s32 top_value asm("r7") = top;
                        register s32 bottom_value asm("r5") = bottom;
                        asm volatile("mov r1, %1\n\t"
                            "add r0, %2, r1\n\t"
                            "strh r0, [%0]" : : "l"(step_next_box), "r"(left_value), "l"(step_dx) : "r0", "r1", "cc", "memory");
                        asm volatile("mov r1, %1\n\t"
                            "add r0, r1, %2\n\t"
                            "strh r0, [%0, #2]" : : "l"(step_next_box), "h"(step_dy), "l"(top_value) : "r0", "r1", "cc", "memory");
                        asm volatile("mov r7, %1\n\t"
                            "add r0, %2, r7\n\t"
                            "strh r0, [%0, #4]" : : "l"(step_next_box), "r"(right_value), "l"(step_dx) : "r0", "r7", "cc", "memory");
                        asm volatile("add r0, r1, %1\n\tstrh r0, [%0, #6]" : : "l"(step_next_box), "l"(bottom_value) : "r0", "cc", "memory");
                    }
                    register s32 separation asm("r1");
                    register s32 actor_value asm("r0");
                    register s32 next_value asm("r2");
                    asm("mov r0, #0\n\tldrsh %0, [%1, r0]" : "=l"(separation) : "l"(step_next_box) : "r0", "memory");
                    asm("mov r2, #4\n\tldrsh %0, [%1, r2]" : "=l"(actor_value) : "l"(step_actor) : "r2", "memory");
                    separation -= actor_value;
                    asm("mov r5, #0\n\tldrsh %0, [%1, r5]" : "=l"(actor_value) : "l"(step_actor) : "r5", "memory");
                    asm("mov r7, #4\n\tldrsh %0, [%1, r7]" : "=l"(next_value) : "l"(step_next_box) : "r7", "memory");
                    actor_value -= next_value;
                    separation &= actor_value;
                    asm("mov r2, #2\n\tldrsh %0, [%1, r2]" : "=l"(actor_value) : "l"(step_next_box) : "r2", "memory");
                    asm("mov r5, #6\n\tldrsh %0, [%1, r5]" : "=l"(next_value) : "l"(step_actor) : "r5", "memory");
                    actor_value -= next_value;
                    separation &= actor_value;
                    asm("mov r7, #2\n\tldrsh %0, [%1, r7]" : "=l"(actor_value) : "l"(step_actor) : "r7", "memory");
                    asm("mov r4, #6\n\tldrsh %0, [%1, r4]" : "=l"(next_value) : "l"(step_next_box) : "r4", "memory");
                    actor_value -= next_value;
                    separation &= actor_value;
                    if (separation < 0)

                    {
                        {
                            register u32 stopped asm("r5") = 0;
                            asm("" : "+l"(stopped));
                            frame->step_can_move = stopped;
                        }
                    }
                }
            }
        }
        {
            register u32 can_move asm("r7");
            asm("ldr %0, %1" : "=l"(can_move) : "m"(frame->step_can_move));
            if (can_move != 0)
            {
                register s32 target asm("r2");
                asm("ldr r0, %1\n\t"
                    "mov r1, #0\n\t"
                    "ldrsh %0, [r0, r1]" : "=l"(target) : "m"(frame->step_point) : "r0", "r1", "memory");
                register s32 next asm("r3");
                asm("ldr %0, %1" : "=l"(next) : "m"(frame->step_next));
                if (next == target) goto step_snap;
                {
                    register s32 start asm("r4");
                    asm("ldr %0, %1" : "=l"(start) : "m"(frame->step_start));
                    register s32 from_start asm("r0") = target - start;
                    register s32 from_next asm("r1") = target - next;
                    if ((from_start ^ from_next) >= 0) goto step_advance;
                }
            step_snap:
                {
                    register s32 snapped asm("r0") = target << 16;
                    register s32 * position asm("r5");
                    asm volatile("ldr %0, %1\n\tstr %2, [%0]" : "=l"(position) : "m"(frame->step_position), "l"(snapped) : "memory");
                    register u32 zero asm("r1") = 0;
                    register s32 * speed asm("r7");
                    asm volatile("ldr %0, %1\n\tstr %2, [%0]" : "=l"(speed) : "m"(frame->step_speed), "l"(zero) : "memory");
                    register u32 change_segment asm("r0");
                    asm("mov %0, %1" : "=l"(change_segment) : "h"(next_segment));
                    if (change_segment != 0) goto step_advance_point;
                    {
                        register u32 wait asm("r0");
                        asm("ldr r2, %1\n\tldrh %0, [r2, #4]" : "=l"(wait) : "m"(frame->step_point) : "r2", "memory");
                        if (wait != 0) goto step_wait;
                    }
                step_advance_point:
                    {
                        register u32 ordinal asm("r0");
                        register u8 * index asm("r3");
                        asm volatile("ldr %1, %2\n\t"
                            "ldrb %0, [%1]\n\t"
                            "add %0, #1\n\t"
                            "strb %0, [%1]\n\t"
                            "lsl %0, %0, #24\n\t"
                            "lsr %0, %0, #24"
                            : "=l"(ordinal), "=l"(index) : "m"(frame->point_index) : "cc", "memory");
                        register u32 count asm("r4");
                        asm("ldr %0, %1\n\tldrh %0, [%0, #4]" : "=l"(count) : "m"(frame->path) : "memory");
                        if (ordinal < count) goto step_changed_point;
                        *index = zero;
                        register u32 change_segment_again asm("r5");
                        asm("mov %0, %1" : "=l"(change_segment_again) : "h"(next_segment));
                        if (change_segment_again != 0)
                        {
                            register u8 * segment asm("r7");
                            asm("ldr %0, %1" : "=l"(segment) : "m"(frame->segment_index));
                            asm volatile("ldrb r0, [%0]\n\t"
                                "add r0, #1\n\t"
                                "strb r0, [%0]" : : "l"(segment) : "r0", "cc", "memory");
                        }
                        register u32 change asm("r0");
                        change = 2;

                        frame->change = change;
                        goto step_commit;
                    step_changed_point:
                        register u32 changed asm("r1") = 1;

                        frame->change = changed;
                        goto step_commit;
                    }
                step_wait:
                    {
                        register u32 one asm("r0") = 1;
                        register u16 * ticks asm("r2");
                        asm volatile("ldr %0, %1\n\tstrh %2, [%0]" : "=l"(ticks) : "m"(frame->point_ticks), "l"(one) : "memory");
                        register u32 changed asm("r3") = 1;

                        frame->change = changed;
                        goto step_commit;
                    }
                }
            step_advance:
                {
                    register s32 next asm("r4");
                    register s32 * position asm("r5");
                    asm volatile("ldr %0, %2\n\t"
                        "ldr %1, %3\n\t"
                        "str %0, [%1]" : "=l"(next), "=l"(position)
                        : "m"(frame->step_next_q16), "m"(frame->step_position) : "memory");
                }
            step_commit:
                self->x_q16 = frame->step_x;
                self->y_q16 = frame->step_y;
                self->x_speed = frame->step_x_speed;
                self->y_speed = frame->step_y_speed;
            }
        }
        goto finish_schedule_update;
    waiting_at_point:
        {
            register u32 skip_wait asm("r7");
            asm("mov %0, %1" : "=l"(skip_wait) : "h"(next_segment));
            if (skip_wait != 0) goto clear_wait;
            asm volatile("add %0, #1\n\t"
                "strh %0, [%1]\n\t"
                "lsl %0, %0, #16\n\t"
                "lsr %0, %0, #16"
                : "+l"(point_ticks) : "l"(ticks_pointer) : "cc", "memory");
            register u32 limit asm("r2");
            asm("ldr %0, %1\n\tldrh %0, [%0, #4]" : "=l"(limit) : "m"(frame->step_point) : "memory");
            if (point_ticks <= limit) goto finish_schedule_update;
        clear_wait:
            register u32 zero asm("r0");
            zero = 0;
            asm volatile("strh %0, [%1]" : : "l"(zero), "l"(ticks_pointer) : "memory");
            register u32 ordinal asm("r0");
            register u8 * index asm("r3");
            asm volatile("ldr %1, %2\n\t"
                "ldrb %0, [%1]\n\t"
                "add %0, #1\n\t"
                "strb %0, [%1]\n\t"
                "lsl %0, %0, #24\n\t"
                "lsr %0, %0, #24"
                : "=l"(ordinal), "=l"(index) : "m"(frame->point_index) : "cc", "memory");
            register u32 count asm("r4");
            asm("ldr %0, %1\n\tldrh %0, [%0, #4]" : "=l"(count) : "m"(frame->path) : "memory");
            if (ordinal < count) goto waited_point_changed;
            zero = 0;
            asm volatile("strb %0, [%1]" : : "l"(zero), "l"(index) : "memory");
            register u32 change_segment asm("r5");
            asm("mov %0, %1" : "=l"(change_segment) : "h"(next_segment));
            if (change_segment != 0)
            {
            advance_schedule_segment:
                register u8 * segment asm("r7");
                asm("ldr %0, %1" : "=l"(segment) : "m"(frame->segment_index));
                asm volatile("ldrb r0, [%0]\n\t"
                    "add r0, #1\n\t"
                    "strb r0, [%0]" : : "l"(segment) : "r0", "cc", "memory");
            }
            register u32 change asm("r0");
            change = 2;

            frame->change = change;
            goto refresh_schedule_path;
        waited_point_changed:
            register u32 changed asm("r1");
            changed = 1;

            frame->change = changed;
            goto refresh_schedule_path;
        }
    }
    goto finish_schedule_update;
update_empty_path:
    {
        register u8 * segment asm("r2");
        asm("ldr %0, %1" : "=l"(segment) : "m"(frame->segment_index));
        register u32 ordinal asm("r0");
        ordinal = *segment + 1;
        asm("" : "+l"(ordinal));
        register u32 count asm("r3");
        asm("ldr %0, %1\n\tldrh %0, [%0]" : "=l"(count) : "m"(frame->day) : "memory");
        if (((s32)ordinal < (s32)count) && (current_minutes >= (u32)current_segment[1].start_time))
        {
            asm volatile("add r1, %0, #0\n\t"
                "add r1, #62\n\t"
                "mov r0, #0\n\t"
                "strb r0, [r1]" : : "l"(self) : "r0", "r1", "cc", "memory");
            asm volatile("ldrb r0, [%0]\n\t"
                "add r0, #1\n\t"
                "strb r0, [%0]" : : "l"(segment) : "r0", "cc", "memory");
            register u32 change asm("r4") = 2;

            frame->change = change;
        }
    }

finish_schedule_update:
    register s32 schedule_change asm("r5");
    asm("ldr %0, %1" : "=l"(schedule_change) : "m"(frame->change));
    if (schedule_change > 0)
    {
    refresh_schedule_path:
        register void (*refresh)(ScheduleNpcEntity *,s32) asm("r2") = self->methods->refresh_path;
        asm("" : "+l"(refresh));
        register ScheduleNpcEntity * receiver asm("r0") = self;
        asm("" : "+l"(receiver));
        register s32 reason asm("r1") = frame->change;
        refresh(receiver, reason);
    }
}
