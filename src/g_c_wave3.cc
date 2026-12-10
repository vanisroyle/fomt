// Harvest Sprite watering minigame phases (0x080C0000-0x080C7F58).
#include "prelude.h"

struct WateringCellFlag
{
    u8 active;
    u8 state;
    u8 cell;
    u8 unknown_03;
};

struct WateringFade
{
    u32 active;
    u8 unknown_04[8];
    u8 fade[1];
    bool Busy() const { return active != 0; }
};

struct WateringTasks;

struct WateringTaskMethods
{
    u8 unknown_00[0x10];
    void (* enqueue)(WateringTasks *, WateringFade *);
};

struct WateringTasks
{
    u8 unknown_00[8];
    WateringTaskMethods const * methods;
};

struct WateringScene
{
    STRUCT_PAD(0, 0x544);
    WateringFade * fade;
    STRUCT_PAD(0x548, 0x818);
    u8 effects[0x84];
    u32 phase;
    i32 step;
    STRUCT_PAD(0x8A4, 0x8B0);
    u32 round;
    u8 cursorX;
    u8 cursorY;
    STRUCT_PAD(0x8B6, 0x8BC);
    u32 unknown_8BC;
    STRUCT_PAD(0x8C0, 0x8C4);
    u8 unknown_8C4;
    u8 markerVisible;
    STRUCT_PAD(0x8C6, 0x8C8);
    WateringCellFlag sequence[15];
    WateringCellFlag cells[25];
    STRUCT_PAD(0x968, 0x97D);
    u8 markerX;
    u8 markerY;
};

struct WateringRoundTiming
{
    u8 stepFrames;
    u8 count;
    u8 endFrames;
    u8 unknown_03;
};

EC const WateringRoundTiming gUnk_08107FE0[];
EC int rand(void);
EC u16 * HardwareContext_GetDisplayRegisters(void *);
EC WateringTasks * HardwareContext_GetFrameTasks(void *);
EC void HardwareContext_CommitFrame(void *);
EC void DisplayFade_StartOut(void *, i16, u32, u32);
EC void AudioPlayer_StartSong(void *, u32);
struct WateringPosition
{
    u32 packed;
    WateringPosition(WateringPosition const & other) : packed(other.packed) {}
};
EC WateringPosition GetSpriteWateringCellPosition(void * state, u32 cell);
EC void func_080C2D54(void *);

static inline u32 RandomBelow(u16 range)
{
    return (u32)((u16)rand() * range) >> 16;
}

EC void RunSpriteWateringSequenceDemo(WateringScene * scene) asm("func_080C5378");

EC SECTION(".text.g4_080C5378") void RunSpriteWateringSequenceDemo(WateringScene * scene) // 0x080C5378
{
    u8 used[25];
    u16 displayControl;
    int timer, shown, i;
    int stepFrames, count, endFrames;

    scene->cursorX = 0x78;
    scene->cursorY = 0x98;
    scene->unknown_8BC = 2;
    scene->unknown_8C4 = 1;
    timer = 0;
    shown = 0;
    stepFrames = gUnk_08107FE0[scene->round].stepFrames;
    count = gUnk_08107FE0[scene->round].count;
    endFrames = gUnk_08107FE0[scene->round].endFrames;

    u16 * control = &displayControl;
    for (i = 0; i < 25; i++)
    {
        scene->cells[i].active = 0;
        scene->cells[i].state = 0;
    }
    for (i = 0; i < 15; i++)
    {
        scene->sequence[i].active = 0;
        scene->sequence[i].state = 0;
    }
    for (i = 0; i < 25; i++)
        used[i] = 0;

    for (i = 0; i < count; i++)
        scene->sequence[i].cell = RandomBelow(25 - i);
    used[scene->sequence[0].cell] = 1;
    for (i = 0; i < count - 1; i++)
    {
        int skip = scene->sequence[i + 1].cell;
        scene->sequence[i + 1].cell = 0xFF;
        while (skip >= 0)
        {
            scene->sequence[i + 1].cell++;
            if (!used[scene->sequence[i + 1].cell])
                skip--;
        }
        used[scene->sequence[i + 1].cell] = 1;
    }
    if (count <= 14)
        scene->sequence[count].active = 1;

    u16 * registers = HardwareContext_GetDisplayRegisters(scene);
    *control = 0x1640;
    *registers = *control;
    func_080C2D54(scene);

    int current = 0;
    while (scene->phase == 2)
    {
        HardwareContext_CommitFrame(scene);
        switch (scene->step)
        {
        case 0:
            if (timer == 0)
            {
                if (scene->sequence[current].active)
                {
                    scene->step = 1;
                    break;
                }
                scene->markerVisible = 1;
                AudioPlayer_StartSong(scene->effects, 0xBE);
                WateringPosition x = GetSpriteWateringCellPosition(scene, scene->sequence[current].cell);
                scene->markerX = x.packed + 8;
                WateringPosition y = GetSpriteWateringCellPosition(scene, scene->sequence[current].cell);
                scene->markerY = (y.packed >> 8) + 0x18;
            }
            else if (timer == 20)
            {
                scene->cells[scene->sequence[current].cell].active = 1;
            }
            else if (timer == stepFrames)
            {
                timer = -1;
                scene->markerVisible = 0;
                current++;
            }
            timer++;
            break;
        case 1:
            if (shown == endFrames)
            {
                scene->step = 2;
                if (!scene->fade->Busy())
                {
                    DisplayFade_StartOut(scene->fade->fade, 0x889, 1, 1);
                    WateringTasks * tasks = HardwareContext_GetFrameTasks(scene);
                    tasks->methods->enqueue(tasks, scene->fade);
                }
            }
            shown++;
            break;
        case 2:
            if (!scene->fade->Busy())
            {
                scene->step = 0;
                scene->phase = 3;
            }
            break;
        }
        func_080C2D54(scene);
    }
}
