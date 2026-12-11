#include "prelude.h"
#include "g1_minigame.hh"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: structure and behavior match the original, but gcc2 register
// allocation and branch tail-merging differ; the matching build uses the
// original assembly in asm/g1_npc.s (.text.g1_after_b4_080A1FC4).
//
// func_080A25B0 is the scene runner for the calendar date-picker used by the
// sprite-feeding/calendar scene wrapper. The scene object is the 0x228-byte
// calendar message scene constructed by func_080A220C:
//   +0x1B4  valid-day table (6 rows x 7 columns)
//   +0x1E2  halfword copied to +0x221 when a marked day is confirmed
//   +0x1E4  cursor column (0-6)
//   +0x1E5  cursor row (0-5)
//   +0x214  i16 runner state machine state
//   +0x216  i8  message window state (2 while opening)
//   +0x218  i16 selected message index
//   +0x220/+0x221  copied marker data bytes
// The scene scans nine calendar marker entries starting at scene+4, stride 4;
// each entry keeps a sentinel byte at +0x1EC (-1 = empty), the column in the
// high nibble at +0x1EE and the row in the low nibble at +0x1EF.

EC void HardwareContext_ForceBlank(u8 *);
EC void HardwareContext_CommitFrame(u8 *);
EC void HardwareContext_UpdateKeys(u8 *);
EC u32 HardwareContext_GetRepeatedKeys(u8 *);
EC u32 HardwareContext_GetPressedKeys(u8 *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void func_080A2BA4(u8 *);
EC void func_080A303C(u8 *);
EC void func_080A32A4(u8 *);
EC void UpdateCalendarMessage(u8 *);
EC void AudioPlayer_StartSong(u8 *, u32);
EC void DisplayFade_Initialize(void *, void *);
EC void DisplayFade_StartIn(void *, u32, u32, u32);
EC void DisplayFade_StartOut(void *, u32, u32, u32);
EC void * __builtin_new(size_t);
EC u32 gDisplayFadeTaskVtable[];

EC SECTION(".text.g1_080A25B0") G1SceneOwner func_080A25B0(void * game)
{
    u32 storage[6];
    u8 * scene = static_cast<u8 *>(game);
    u8 * contextArg = scene;
    HardwareContext_ForceBlank(contextArg);
    contextArg = scene;
    func_080A2BA4(contextArg);
    contextArg = scene;
    func_080A303C(contextArg);
    contextArg = scene;
    u8 * display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(contextArg));
    u16 * zeroSlot = reinterpret_cast<u16 *>(storage);
    u32 mask = 0x3f;
    zeroSlot[0] = mask;
    display += 0x50;
    *reinterpret_cast<u16 *>(display) = mask;
    u8 * task = static_cast<u8 *>(__builtin_new(0x10));
    contextArg = scene;
    display = static_cast<u8 *>(HardwareContext_GetDisplayRegisters(contextArg));
    u8 * displayArg = display;
    u32 zero = 0;
    *reinterpret_cast<u32 *>(task + 0) = zero;
    *reinterpret_cast<u32 *>(task + 4) = zero;
    *reinterpret_cast<u32 *>(task + 8) = reinterpret_cast<u32>(gDisplayFadeTaskVtable);
    u8 * fade = task;
    fade += 0xc;
    DisplayFade_Initialize(fade, displayArg);
    storage[1] = reinterpret_cast<u32>(task);
    u32 duration = 0x889;
    u32 one2 = 1;
    u32 one3 = 1;
    DisplayFade_StartIn(fade, duration, one2, one3);
    contextArg = scene;
    {
        void * tasks = HardwareContext_GetFrameTasks(contextArg);
        typedef void (*TaskMethod)(void *, void *);
        u8 * taskObject = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks) + 8);
        u8 * taskArg = *reinterpret_cast<u8 **>(&storage[1]);
        TaskMethod method = *reinterpret_cast<TaskMethod *>(taskObject + 0x10);
        method(tasks, taskArg);
    }
    *reinterpret_cast<u8 *>(scene + 0x216) = 2;
    *reinterpret_cast<i16 *>(scene + 0x214) = zero;
    u32 done = zero;
    for (;;)
    {
        contextArg = scene;
        HardwareContext_CommitFrame(contextArg);
        contextArg = scene;
        HardwareContext_UpdateKeys(contextArg);
        {
            i32 state = *reinterpret_cast<i16 *>(scene + 0x214);
            i32 i;
            u8 * entries;
            u8 * colPtr;
            u8 * rowPtr;
            i8 * sent;
            if ((u32)state <= 4)
            {
                switch (state)
                {
                case 0:
                {
                    i32 fadeState = *reinterpret_cast<i32 *>(storage[1]);
                    i32 negated = -fadeState;
                    negated |= fadeState;
                    if (negated < 0)
                        break;
                    *reinterpret_cast<i16 *>(scene + 0x214) = 1;
                    break;
                }
                case 1:
                {
                    i32 valid = 0;
                    u32 byteMask = 0xff;
                    for (;;)
                    {
                        if ((HardwareContext_GetRepeatedKeys(scene) & 0x10) != 0)
                        {
                            u8 * cell = scene + 0x1E4;
                            u32 value = *cell;
                            u32 next;
                            if (value <= 5)
                            {
                                value += 1;
                                *cell = value;
                                next = byteMask & value;
                            }
                            else
                                next = 0;
                            *reinterpret_cast<u8 *>(scene + 0x1E4) = next;
                            AudioPlayer_StartSong(scene + 0x1c, 0xcb);
                        }
                        else if ((HardwareContext_GetRepeatedKeys(scene) & 0x20) != 0)
                        {
                            u8 * cell = scene + 0x1E4;
                            u32 value = *cell;
                            u32 next;
                            if (value != 0)
                            {
                                value -= 1;
                                *cell = value;
                                next = byteMask & value;
                            }
                            else
                                next = 6;
                            *reinterpret_cast<u8 *>(scene + 0x1E4) = next;
                            AudioPlayer_StartSong(scene + 0x1c, 0xcb);
                        }
                        else if ((HardwareContext_GetRepeatedKeys(scene) & 0x80) != 0)
                        {
                            u8 * cell = scene + 0x1E5;
                            u32 value = *cell;
                            u32 next;
                            if (value <= 4)
                            {
                                value += 1;
                                *cell = value;
                                next = byteMask & value;
                            }
                            else
                                next = 0;
                            *reinterpret_cast<u8 *>(scene + 0x1E5) = next;
                            AudioPlayer_StartSong(scene + 0x1c, 0xcb);
                        }
                        else if ((HardwareContext_GetRepeatedKeys(scene) & 0x40) != 0)
                        {
                            u8 * cell = scene + 0x1E5;
                            u32 value = *cell;
                            u32 next;
                            if (value != 0)
                            {
                                value -= 1;
                                *cell = value;
                                next = byteMask & value;
                            }
                            else
                                next = 5;
                            *reinterpret_cast<u8 *>(scene + 0x1E5) = next;
                            AudioPlayer_StartSong(scene + 0x1c, 0xcb);
                        }
                        {
                            u32 row = *reinterpret_cast<u8 *>(scene + 0x1E5);
                            u32 scaled = row << 3;
                            scaled -= row;
                            u32 col = *reinterpret_cast<u8 *>(scene + 0x1E4);
                            scaled += col;
                            if (*reinterpret_cast<u8 *>(scene + 0x1B4 + scaled) != 0)
                                valid = 1;
                        }
                        if (valid != 0)
                            break;
                    }
                    if ((HardwareContext_GetPressedKeys(scene) & 1) != 0)
                    {
                        *reinterpret_cast<u16 *>(scene + 0x218) = 0x63;
                        entries = scene + 4;
                        colPtr = scene + 0x1E4;
                        rowPtr = scene + 0x1E5;
                        for (i = 1; i <= 9; i++)
                        {
                            sent = reinterpret_cast<i8 *>(entries + 0x1EC);
                            if (*sent != -1
                                && (*reinterpret_cast<u8 *>(entries + 0x1EE) >> 4) == *colPtr
                                && ((*reinterpret_cast<u8 *>(entries + 0x1EF) << 0x1c) >> 0x1c) == *rowPtr)
                            {
                                *reinterpret_cast<u8 *>(scene + 0x220) = *reinterpret_cast<u8 *>(entries + 0x1ED);
                                *reinterpret_cast<u8 *>(scene + 0x221) = *reinterpret_cast<u16 *>(scene + 0x1E2);
                                *reinterpret_cast<i16 *>(scene + 0x218) = *sent;
                                break;
                            }
                            entries += 4;
                        }
                        *reinterpret_cast<i16 *>(scene + 0x214) = 2;
                        *reinterpret_cast<u8 *>(scene + 0x216) = 0;
                        break;
                    }
                    {
                        u32 cancel = 0;
                        if ((HardwareContext_GetPressedKeys(scene) & 2) != 0)
                            cancel = 1;
                        else if ((HardwareContext_GetPressedKeys(scene) & 8) != 0)
                            cancel = 1;
                        if (cancel != 0)
                            *reinterpret_cast<i16 *>(scene + 0x214) = 3;
                    }
                    break;
                }
                case 2:
                    if (*reinterpret_cast<i8 *>(scene + 0x216) == 2)
                        *reinterpret_cast<i16 *>(scene + 0x214) = 1;
                    break;
                case 3:
                {
                    void * taskObj = *reinterpret_cast<void **>(&storage[1]);
                    u32 durOut = 0x889;
                    taskObj = static_cast<u8 *>(taskObj) + 0xc;
                    u32 oneO2 = 1;
                    u32 oneO3 = 1;
                    DisplayFade_StartOut(taskObj, durOut, oneO2, oneO3);
                    contextArg = scene;
                    void * tasks2 = HardwareContext_GetFrameTasks(contextArg);
                    typedef void (*TaskMethod2)(void *, void *);
                    u8 * taskObject2 = *reinterpret_cast<u8 **>(static_cast<u8 *>(tasks2) + 8);
                    u8 * taskArg2 = *reinterpret_cast<u8 **>(&storage[1]);
                    TaskMethod2 method2 = *reinterpret_cast<TaskMethod2 *>(taskObject2 + 0x10);
                    method2(tasks2, taskArg2);
                    *reinterpret_cast<i16 *>(scene + 0x214) = 4;
                    break;
                }
                case 4:
                {
                    i32 fadeState2 = *reinterpret_cast<i32 *>(storage[1]);
                    i32 negated2 = -fadeState2;
                    negated2 |= fadeState2;
                    if (negated2 >= 0)
                        done = 1;
                    break;
                }
                }
            }
        }
        contextArg = scene;
        UpdateCalendarMessage(contextArg);
        contextArg = scene;
        func_080A32A4(contextArg);
        if (done != 0)
            break;
    }
    // Tear down the display fade task through both vtable slots, then return
    // an empty scene owner.
    {
        void * value = *reinterpret_cast<void **>(&storage[1]);
        if (value != nullptr)
        {
            typedef void (*DtorMethod)(void *, u32);
            void * dtorObject = *reinterpret_cast<void **>(value);
            DtorMethod dtor = *reinterpret_cast<DtorMethod *>(static_cast<u8 *>(dtorObject) + 8);
            u32 mode = 3;
            dtor(value, mode);
        }
        {
            void * taskFinal = *reinterpret_cast<void **>(&storage[1]);
            if (taskFinal != nullptr)
            {
                typedef void (*DtorMethod2)(void *, u32);
                void * vt = *reinterpret_cast<void **>(static_cast<u8 *>(taskFinal) + 8);
                DtorMethod2 dtor2 = *reinterpret_cast<DtorMethod2 *>(static_cast<u8 *>(vt) + 0xc);
                u32 mode2 = 3;
                dtor2(taskFinal, mode2);
            }
        }
    }
    return G1SceneOwner(static_cast<AUnk_0800080C *>(nullptr));
}

#endif
