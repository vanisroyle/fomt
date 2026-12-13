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


// func_080A220C constructs the 0x228-byte calendar message scene object:
// hardware context base with key repeat, message window, three audio players,
// three sprite animators with identical zeroed parameter blocks, tile heap /
// resource handle pairs for the digit/marker/cursor graphics, and the packed
// calendar state derived from the input data:
//   +0x1de  packed byte: bits 0-1 tag, bits 2-6 group, written from input[0x11]
//   +0x1e0  u16 cursor index derived from input[0x10] packed column/row
//   +0x1e2  u16 low two bits of +0x1de
//   +0x1e6/+0x1e8/+0x1ea  u16 proposal-candidate schedule copy, or -1 when
//           the roster has no proposal candidate

EC void HardwareContext_InitializeWithKeyRepeat(void *, void const *);
EC void TilePool_Initialize(void *);
EC void ResourcePool_Initialize(void *);
EC void CreateMessageWindow(void *, u32, u32, u32, u32, void *, void *);
EC void ResourcePool_Destroy(void *, u32);
EC void TilePool_Destroy(void *, u32);
EC void AudioPlayer_Initialize(void *, u32);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E824(void *, void const *, u32, u32);
EC void TileHeapOwner_Initialize(void *);
EC u32 TileHandle_Allocate(void *, u32);
EC void ResourceHandles_Initialize(void *);
EC u32 ResourceHandle_Allocate(void *);
EC u32 GetRosterProposalCandidate(void *);
EC void * GetNpcScheduleContext(void *);
extern const u32 vtable_unk_080E825C[];
extern const u32 vtable_unk_080E8268[];
extern char gUnk_0874F34C[];
extern char gUnk_087506E0[];
extern char gUnk_08728208[];

static inline void ZeroCalendarSpriteBlock(u8 * block)
{
    *reinterpret_cast<u16 *>(block + 0) = 0;
    *reinterpret_cast<u16 *>(block + 2) = 0;
    *reinterpret_cast<u16 *>(block + 4) = 0;
    *reinterpret_cast<u16 *>(block + 6) = 0;
    *reinterpret_cast<u16 *>(block + 8) = 0;
    *reinterpret_cast<u32 *>(block + 0xc) = 0;
    *(block + 0x10) = 0;
    *(block + 0x11) = 0;
    *reinterpret_cast<u32 *>(block + 0x14) = 0;
    *(block + 0x18) = 0;
}

EC SECTION(".text.g1_080A220C") void * func_080A220C(void * object_, void * input_)
{
    u32 storage[8];
    u16 keyRepeat[2];
    u8 * object = static_cast<u8 *>(object_);
    u8 * data = static_cast<u8 *>(input_);
    keyRepeat[0] = 0x1e;
    keyRepeat[1] = 1;
    HardwareContext_InitializeWithKeyRepeat(object, keyRepeat);
    *reinterpret_cast<const u32 **>(object + 4) = vtable_unk_080E825C;
    *reinterpret_cast<u8 **>(object + 8) = data;
    *reinterpret_cast<u32 *>(object + 0xc) = 0;
    u8 * window = static_cast<u8 *>(__builtin_new(4));
    TilePool_Initialize(storage + 3);
    ResourcePool_Initialize(storage + 4);
    *reinterpret_cast<u32 *>(storage + 0) = *reinterpret_cast<u32 *>(object + 0xc);
    *reinterpret_cast<u32 *>(storage + 1) = reinterpret_cast<u32>(storage + 3);
    *reinterpret_cast<u32 *>(storage + 2) = reinterpret_cast<u32>(storage + 4);
    CreateMessageWindow(window, 0, 0x1f, 0xf, storage[0], (void *)storage[1], (void *)storage[2]);
    *reinterpret_cast<u32 *>(object + 0x10) = reinterpret_cast<u32>(window);
    ResourcePool_Destroy(storage + 4, 2);
    TilePool_Destroy(storage + 3, 2);
    AudioPlayer_Initialize(object + 0x14, 1);
    AudioPlayer_Initialize(object + 0x18, 0);
    AudioPlayer_Initialize(object + 0x1c, 2);
    u8 * spriteA = object + 0x20;
    func_0805E6CC(spriteA, gUnk_0874F34C);
    u8 * spriteB = object + 0x50;
    func_0805E6CC(spriteB, gUnk_087506E0);
    u8 * spriteC = object + 0x80;
    func_0805E6CC(spriteC, gUnk_08728208);
    func_0805E824(object + 0xb0, spriteA, 0, 0x100);
    ZeroCalendarSpriteBlock(object + 0xc4);
    func_0805E824(object + 0xe0, spriteB, 0, 0x100);
    ZeroCalendarSpriteBlock(object + 0xf4);
    func_0805E824(object + 0x110, spriteC, 0, 0x100);
    ZeroCalendarSpriteBlock(object + 0x124);
    u8 * heapA = object + 0x174;
    TileHeapOwner_Initialize(heapA);
    *reinterpret_cast<u32 *>(heapA + 4) = TileHandle_Allocate(heapA, 7);
    u8 * resA = object + 0x17c;
    ResourceHandles_Initialize(resA);
    *reinterpret_cast<u32 *>(resA + 4) = ResourceHandle_Allocate(resA);
    u8 * resB = object + 0x184;
    ResourceHandles_Initialize(resB);
    *reinterpret_cast<u32 *>(resB + 4) = ResourceHandle_Allocate(resB);
    u8 * resC = object + 0x18c;
    ResourceHandles_Initialize(resC);
    *reinterpret_cast<u32 *>(resC + 4) = ResourceHandle_Allocate(resC);
    u8 * heapB = object + 0x194;
    TileHeapOwner_Initialize(heapB);
    *reinterpret_cast<u32 *>(heapB + 4) = TileHandle_Allocate(heapB, 6);
    u8 * resD = object + 0x19c;
    ResourceHandles_Initialize(resD);
    *reinterpret_cast<u32 *>(resD + 4) = ResourceHandle_Allocate(resD);
    u8 * heapC = object + 0x1a4;
    TileHeapOwner_Initialize(heapC);
    *reinterpret_cast<u32 *>(heapC + 4) = TileHandle_Allocate(heapC, 4);
    u8 * resE = object + 0x1ac;
    ResourceHandles_Initialize(resE);
    *reinterpret_cast<u32 *>(resE + 4) = ResourceHandle_Allocate(resE);
    u8 * flags = object + 0x1de;
    *flags &= ~3;
    *flags &= ~0x7c;
    u8 * sub = object + 0x21c;
    *reinterpret_cast<const u32 **>(sub) = vtable_unk_080E8268;
    *(sub + 4) = 0;
    *(sub + 5) = 0;
    *reinterpret_cast<u32 *>(sub + 8) = 0;
    *flags = data[0x11];
    {
        u32 packed = data[0x10];
        u32 low = (packed << 0x1d) >> 0x1d;
        u32 high = packed >> 3;
        u32 index = low + high * 7 - 1;
        *reinterpret_cast<u16 *>(object + 0x1e0) = index;
    }
    {
        u32 kind = (data[0x12] << 0x1b) >> 0x1b;
        if (kind <= 5)
        {
            u32 fb = *flags;
            u32 group = (fb << 0x19) >> 0x1b;
            u32 value;
            if (group == 0)
            {
                u32 tag = ((fb << 0x1e) >> 0x1e) - 1;
                tag &= 3;
                *flags = (fb & ~3) | tag;
                value = 0x1d;
            }
            else
            {
                value = group - 1;
            }
            value = (value & 0x1f) << 2;
            *flags = (*flags & ~0x7c) | value;
        }
    }
    {
        u32 fb2 = *(object + 0x1de);
        if (((fb2 << 0x1e) >> 0x1e) == 3)
        {
            if (((fb2 << 0x19) >> 0x1b) == 0x1d)
            {
                u16 * count = reinterpret_cast<u16 *>(object + 0x1e0);
                *count = *count - 1;
            }
        }
    }
    *reinterpret_cast<u16 *>(object + 0x1e2) = (*(object + 0x1de) << 0x1e) >> 0x1e;
    if (GetRosterProposalCandidate(data + 0x1cd4) == 0)
    {
        *reinterpret_cast<u16 *>(object + 0x1e6) = 0xffff;
        *reinterpret_cast<u16 *>(object + 0x1e8) = 0xffff;
        *reinterpret_cast<u16 *>(object + 0x1ea) = 0xffff;
    }
    else
    {
        u8 * roster = data + 0x1cd4;
        u8 * schedule = static_cast<u8 *>(GetNpcScheduleContext(roster));
        u32 cap = 200;
        u32 packed = schedule[0];
        u32 low = packed & 7;
        u32 high = packed >> 3;
        u32 total = high * 7 + low;
        u32 first = cap < total ? cap : total;
        *reinterpret_cast<u16 *>(object + 0x1e6) = first - 1;
        *reinterpret_cast<u16 *>(object + 0x1e8) = (schedule[1] << 0x1e) >> 0x1e;
        *reinterpret_cast<u16 *>(object + 0x1ea) = ((schedule[1] << 0x19) >> 0x1b) + 1;
    }
    return object;
}


// func_080A2BA4 is the calendar scene graphics loader: clears the windowing
// display registers, fills/unpacks the background tilemaps and tile data,
// writes the BG control registers, then walks the sprite animator clips and
// DMA-copies tile and palette data for the digit, marker and cursor sprites.
//
// The frame info struct returned by the animator clip query is 0x20 bytes:
//   +0x08  tile data pointer        +0x0c  u16 tile byte count
//   +0x10  palette data pointer     +0x14  u16 palette byte count

EC void * HardwareContext_GetDisplayRegisters2(void *) asm("HardwareContext_GetDisplayRegisters");
EC void Dma3_Fill2(u32, void *, u32) asm("Dma3_Fill");
EC void Dma3_Copy2(void const *, void *, u32) asm("Dma3_Copy");
EC void Unpack2(void const *, void *) asm("Unpack");
EC void func_0805E790(void *, void *, u32);
EC u32 ResourceHandle_GetIndex2(void *, u32) asm("ResourceHandle_GetIndex");
EC u32 TileHandle_GetTileIndex2(void *, u32) asm("TileHandle_GetTileIndex");
EC void SetSpriteAnimatorClip(void *, u32);
EC void * memcpy(void *, void const *, size_t);
extern char gUnk_0874EF14[];
extern char gUnk_0874EF3C[];
extern char gUnk_0874EFEC[];
extern char gUnk_0874F050[];
extern char gUnk_0874F2EC[];

typedef void (*CalendarClipQueryMethod)(void *, void *, u32);

static inline void QueryCalendarClip(void * work, u8 * animator)
{
    u8 * data = *reinterpret_cast<u8 **>(animator);
    CalendarClipQueryMethod method = *reinterpret_cast<CalendarClipQueryMethod *>(*reinterpret_cast<u8 **>(data) + 0x10);
    u32 tableIndex = *reinterpret_cast<u16 *>(animator + 0xc) << 2;
    u8 * table = *reinterpret_cast<u8 **>(animator + 4);
    u32 frame = *reinterpret_cast<u16 *>(table + tableIndex);
    method(work, data, frame);
}

static inline void CopyCalendarClipPalette(u8 * object, u32 handleOffset, u32 const * frameCopy)
{
    u8 * handleOwner = object + handleOffset;
    u32 handle = *reinterpret_cast<u32 *>(handleOwner + 4);
    u32 index = ResourceHandle_GetIndex2(reinterpret_cast<void *>(handleOwner), handle);
    u32 byteOffset = index << 5;
    u8 * paletteDest = reinterpret_cast<u8 *>(0x05000200 + byteOffset);
    void const * source = reinterpret_cast<void const *>(frameCopy[4]);
    u32 size = 0;
    if (frameCopy[4] != 0)
        size = *reinterpret_cast<u16 const *>(reinterpret_cast<u8 const *>(frameCopy) + 0x14);
    Dma3_Copy2(source, paletteDest, size);
}

static inline void CopyCalendarClipTiles(u8 * object, u32 handleOffset, u32 const * frameCopy)
{
    u8 * handleOwner = object + handleOffset;
    u32 handle = *reinterpret_cast<u32 *>(handleOwner + 4);
    u32 index = TileHandle_GetTileIndex2(reinterpret_cast<void *>(handleOwner), handle);
    u32 byteOffset = index << 5;
    u8 * tileDest = reinterpret_cast<u8 *>(0x06010000 + byteOffset);
    void const * source = reinterpret_cast<void const *>(frameCopy[2]);
    u32 size = 0;
    if (frameCopy[2] != 0)
        size = *reinterpret_cast<u16 const *>(reinterpret_cast<u8 const *>(frameCopy) + 0xc);
    Dma3_Copy2(source, tileDest, size);
}

EC SECTION(".text.g1_080A2BA4") void func_080A2BA4(u8 * object)
{
    u32 frameCopy[8];
    u32 frameWork[8];
    u16 zeroHalf = 0;

    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0x14) = zeroHalf;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0x16) = zeroHalf;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0x18) = zeroHalf;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0x1a) = zeroHalf;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0x1c) = zeroHalf;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0x1e) = zeroHalf;
    Dma3_Fill2(0, reinterpret_cast<void *>(0x06007FE0), 0x20);
    u32 fill = (u32)-1;
    Dma3_Fill2(fill, reinterpret_cast<void *>(0x0600E000), 0x800);
    Dma3_Fill2(fill, reinterpret_cast<void *>(0x0600E800), 0x800);
    Dma3_Fill2(fill, reinterpret_cast<void *>(0x0600F000), 0x800);
    Unpack2(gUnk_0874EF14, reinterpret_cast<void *>(0x0600E000));
    Unpack2(gUnk_0874EF3C, reinterpret_cast<void *>(0x0600E800));
    Unpack2(gUnk_0874EFEC, reinterpret_cast<void *>(0x0600F000));
    Unpack2(gUnk_0874F050, reinterpret_cast<void *>(0x06000000));
    Dma3_Copy2(gUnk_0874F2EC, reinterpret_cast<void *>(0x05000000), 0x200);
    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0) = 0x1e40;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0xe) = 0x1c43;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0xc) = 0x1d41;
    *reinterpret_cast<u16 *>(static_cast<u8 *>(HardwareContext_GetDisplayRegisters2(object)) + 0xa) = 0x1e42;

    frameCopy[0] = 0;
    *reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(frameCopy) + 4) = 0;
    frameCopy[2] = 0;
    *reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(frameCopy) + 0x10) = 0;
    frameCopy[4] = 0;
    *reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(frameCopy) + 0x18) = 0;
    frameCopy[6] = 0;
    *reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(frameCopy) + 0x20) = 0;

    // Initial frame info comes from the cursor sprite data (object+0x80);
    // its graphics go to the cursor handles.
    func_0805E790(frameWork, object + 0x80, 0);
    memcpy(frameCopy, frameWork, 0x20);
    CopyCalendarClipPalette(object, 0x1ac, frameCopy);
    CopyCalendarClipTiles(object, 0x1a4, frameCopy);

    u8 * digitAnimator = object + 0xb0;
    u8 * markerAnimator = object + 0xe0;

    // Digit sprite palettes for the season/headers (clips 0, 0xf, 0x15).
    SetSpriteAnimatorClip(digitAnimator, 0);
    QueryCalendarClip(frameWork, digitAnimator);
    memcpy(frameCopy, frameWork, 0x20);
    CopyCalendarClipPalette(object, 0x17c, frameCopy);
    SetSpriteAnimatorClip(digitAnimator, 0xf);
    QueryCalendarClip(frameWork, digitAnimator);
    memcpy(frameCopy, frameWork, 0x20);
    CopyCalendarClipPalette(object, 0x184, frameCopy);
    SetSpriteAnimatorClip(digitAnimator, 0x15);
    QueryCalendarClip(frameWork, digitAnimator);
    memcpy(frameCopy, frameWork, 0x20);
    CopyCalendarClipPalette(object, 0x18c, frameCopy);

    // Copy every digit clip's tiles contiguously into VRAM and record each
    // clip's running tile offset at object+0x140[clip].
    u32 tileCount = 0;
    for (u32 clip = 0; clip <= 0x15; clip++)
    {
        SetSpriteAnimatorClip(digitAnimator, clip);
        QueryCalendarClip(frameWork, digitAnimator);
        memcpy(frameCopy, frameWork, 0x20);
        *reinterpret_cast<u16 *>(object + 0x140 + clip * 2) = tileCount;
        CopyCalendarClipTiles(object, 0x174, frameCopy);
        u32 size = 0;
        if (frameCopy[2] != 0)
            size = *reinterpret_cast<u16 const *>(reinterpret_cast<u8 const *>(frameCopy) + 0xc);
        tileCount += size >> 5;
    }

    // Marker sprite palette.
    SetSpriteAnimatorClip(markerAnimator, 0);
    QueryCalendarClip(frameWork, markerAnimator);
    memcpy(frameCopy, frameWork, 0x20);
    CopyCalendarClipPalette(object, 0x19c, frameCopy);

    // Cursor clips 0..3, tiles contiguous, offsets at object+0x16c[clip].
    u32 cursorTiles = 0;
    for (u32 clip = 0; clip <= 3; clip++)
    {
        SetSpriteAnimatorClip(markerAnimator, clip);
        QueryCalendarClip(frameWork, markerAnimator);
        memcpy(frameCopy, frameWork, 0x20);
        *reinterpret_cast<u16 *>(object + 0x16c + clip * 2) = cursorTiles;
        CopyCalendarClipTiles(object, 0x194, frameCopy);
        u32 size = 0;
        if (frameCopy[2] != 0)
            size = *reinterpret_cast<u16 const *>(reinterpret_cast<u8 const *>(frameCopy) + 0xc);
        cursorTiles += size >> 5;
    }
}

#endif
