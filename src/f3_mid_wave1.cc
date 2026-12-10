#include "prelude.h"
#include <new>

EC void * malloc(u32);
EC void free(void *);
EC void * func_080D3BC0(u32);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void AudioPlayer_StartSong(void *, u32);
EC void * HardwareContext_GetState(void *);
EC void * HardwareContext_GetOamBuffer(void *);
EC void * HardwareContext_GetDisplayRegisters(void *);
EC void * HardwareContext_GetFrameTasks(void *);
EC void * HardwareContext_GetVBlankTasks(void *);
EC u32 UpdateMessageWindow(void *, void *, void *, void *, void *, void *, void *);
EC void OpenMessageWindow(void *);
EC void CloseMessageWindow(void *);
EC i32 GetMessageWindowSelection(void *);
EC void ConfigureMessageWindowPromptChoices(void *, char const *, char const *, char const *, u32, u32, u32);
EC const char gUnk_080FBD18[], gUnk_080FBD28[], gUnk_080FBD2C[];
EC char const * GetFarmerName(void const *);
EC char const * GetFarmName(void const *) asm("GetName__C4Farm");
EC u32 ReadCalendarSeason(void const *) asm("func_0800E324");
EC void Unpack(void const *, void *);
EC void Dma3_Copy(void const *, void *, u32);
EC void func_08077E34(void *, u32, u16 const *);
EC void func_08077E64(void *, u32, u32, u32, u32, u32, u16 const *);
EC bool SaveProgress_GetFlagA(void *);
EC bool SaveProgress_GetFlagB(void *);
EC bool SaveProgress_GetFlagC(void *);
EC const u8 gUnk_08755848[], gUnk_0875822C[];
EC const u16 gUnk_08757AE0[], gUnk_0875A358[], gUnk_08755230[], gUnk_08757C14[], gUnk_0875553C[], gUnk_08757F20[];
EC const u16 gUnk_08757BD8[], gUnk_08757BAC[], gUnk_08757BCC[], gUnk_0875A418[], gUnk_08757BA0[], gUnk_0875A438[], gUnk_08757C0C[], gUnk_0875A424[], gUnk_08757BF8[];

template <class T> inline const T & Max(const T & a, const T & b) { return a < b ? b : a; }
template <class T> inline void Construct(T * p, const T & v) { new (p) T(v); }
template <class T> inline void Destroy(T *) {}
template <class T> inline void DestroyAux(T * first, T * last) { for (; first != last; ++first) Destroy(first); }
template <class T> inline void Destroy(T * first, T * last) { DestroyAux(first, last); }
template <class T> inline T * UninitializedCopy(T * first, T * last, T * result)
{
    T * cur = result;
    for (; first != last; ++first, ++cur) Construct(cur, *first);
    return cur;
}
template <class T> inline T * UninitializedFillN(T * first, u32 n, const T & x)
{
    T * cur = first;
    for (; n > 0; --n, ++cur) Construct(cur, x);
    return cur;
}
static inline void * AllocateOrRetry(u32 bytes)
{
    void * p = malloc(bytes);
    if (p == 0) p = func_080D3BC0(bytes);
    return p;
}
template <class T> struct Allocator
{
    T * allocate(u32 n) const
    {
        return n != 0 ? (T *) AllocateOrRetry(n * sizeof(T)) : 0;
    }
    void deallocate(T * p, u32) const { if (p) free(p); }
};
template <class T> struct AllocProxy
{
    Allocator<T> allocator;
    T * data;
};
template <class T> struct Vector
{
    T * start;
    T * finish;
    AllocProxy<T> end_of_storage;

    u32 size() const { return finish - start; }
    void Clear()
    {
        Destroy(start, finish);
        end_of_storage.allocator.deallocate(start, end_of_storage.data - start);
    }
    void Set(T * s, T * f, T * e) { start = s; finish = f; end_of_storage.data = e; }
    void InsertOverflow(T * position, const T & x, u32 fill_len, bool atend = false)
    {
        const u32 old_size = size();
        const u32 len = old_size + Max(old_size, fill_len);
        T * new_start = end_of_storage.allocator.allocate(len);
        T * new_finish = new_start;
        new_finish = UninitializedCopy(start, position, new_start);
        if (fill_len == 1) { Construct(new_finish, x); ++new_finish; }
        else new_finish = UninitializedFillN(new_finish, fill_len, x);
        if (!atend) new_finish = UninitializedCopy(position, finish, new_finish);
        Clear();
        Set(new_start, new_finish, new_start + len);
    }
    void push_back(const T & x)
    {
        if (finish != end_of_storage.data) { Construct(finish, x); ++finish; }
        else InsertOverflow(finish, x, 1, true);
    }
};

struct Entry
{
    u16 kind;
    u32 a;
    u32 b;
    u32 c;
};

EC SECTION(".text.f3_08075334") void func_08075334(u8 * self, u32 a, u16 kind, u32 b, u32 c)
{
    Entry e;
    e.a = a;
    e.kind = kind;
    e.b = b;
    e.c = c;
    ((Vector<Entry> *) (self + 0x594))->push_back(e);
}

struct PromptScene
{
    u8 padding0[0xc];
    void * message;
    u8 messageState[0x44e - 0x10];
    i16 phase;
    i16 declined;
};

EC SECTION(".text.f3_0806DD9C") void func_0806DD9C(PromptScene * scene)
{
    void * message = scene->message;
    void * input = HardwareContext_GetState(scene);
    void * oam = HardwareContext_GetOamBuffer(scene);
    void * display = HardwareContext_GetDisplayRegisters(scene);
    void * frames = HardwareContext_GetFrameTasks(scene);
    void * vblank = HardwareContext_GetVBlankTasks(scene);
    register void * messageState asm("r1") = scene->messageState;
    asm ("" : "+r" (messageState) : "r" (frames), "r" (vblank));
    switch (UpdateMessageWindow(message, input, oam, display, frames, vblank, messageState))
    {
    case 0:
        if (scene->phase == 0)
        {
            OpenMessageWindow(scene->message);
            scene->phase = 3;
        }
        else scene->phase = 2;
        break;
    case 3:
        if (scene->phase == 5)
        {
            CloseMessageWindow(scene->message);
            scene->phase = 1;
        }
        else if (scene->phase == 4)
        {
            i32 choice = GetMessageWindowSelection(scene->message);
            scene->phase = 5;
            if (choice == 1) scene->declined = 0;
            else if (choice == 2) scene->declined = 1;
        }
        else if (scene->phase == 3)
        {
            scene->phase = 5;
            ConfigureMessageWindowPromptChoices(scene->message, gUnk_080FBD18, gUnk_080FBD28, gUnk_080FBD2C, 0, 0, 0);
            scene->phase = 4;
        }
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        break;
    }
}

struct NameEntryScene
{
    u8 padding0[0x14];
    u8 audio[0x24];
    i8 column;
    i8 row;
};

EC SECTION(".text.f3_0806DEC0") void func_0806DEC0(NameEntryScene * scene)
{
    u32 keys = HardwareContext_GetRepeatedKeys(scene);
    if (keys & 0x40)
    {
        if (scene->row != 0)
        {
            AudioPlayer_StartSong(scene->audio, 0xcb);
            if (scene->row > 1) scene->row--;
            else if (scene->row == 1)
            {
                if (scene->column > 3) scene->row = 4;
                else scene->row = 5;
            }
        }
    }
    else if (keys & 0x80)
    {
        if (scene->row != 0)
        {
            AudioPlayer_StartSong(scene->audio, 0xcb);
            scene->row++;
            if (scene->row == 6 || (scene->row == 5 && scene->column > 3)) scene->row = 1;
        }
    }
    else if (keys & 0x20)
    {
        AudioPlayer_StartSong(scene->audio, 0xcb);
        if (scene->row == 0)
        {
            scene->column -= 4;
            if (scene->column < 0) scene->column = 12;
        }
        else
        {
            scene->column -= 2;
            if (scene->column < 0)
            {
                scene->row--;
                if (scene->row <= 0)
                {
                    scene->row = 5;
                    scene->column = 3;
                }
                else scene->column = 13;
            }
        }
    }
    else if (keys & 0x10)
    {
        AudioPlayer_StartSong(scene->audio, 0xcb);
        if (scene->row == 0)
        {
            scene->column += 4;
            if (scene->column > 12) scene->column = 0;
        }
        else
        {
            scene->column += 2;
            if (scene->row == 5)
            {
                if (scene->column > 3)
                {
                    scene->row = 1;
                    scene->column = 1;
                }
            }
            else if (scene->column > 13)
            {
                scene->row++;
                scene->column = 1;
            }
        }
    }
}

struct TownMapScene
{
    u8 padding0[8];
    u8 * game;
};

EC SECTION(".text.f3_08077EC0") void func_08077EC0(TownMapScene * scene)
{
    u32 season = ReadCalendarSeason(scene->game + 0x10);
    bool winter = season == 3;

    Unpack(winter ? gUnk_0875822C : gUnk_08755848, (void *) 0x06000000);
    Dma3_Copy(winter ? gUnk_0875A358 : gUnk_08757AE0, (void *) 0x05000020, 0xc0);
    func_08077E34(scene, 30, winter ? gUnk_08757C14 : gUnk_08755230);
    func_08077E34(scene, 29, winter ? gUnk_08757F20 : gUnk_0875553C);

    if (season == 0) func_08077E64(scene, 30, 10, 10, 5, 3, gUnk_08757BD8);
    else if (season == 2) func_08077E64(scene, 30, 10, 10, 5, 3, gUnk_08757BAC);
    if (season == 1) func_08077E64(scene, 29, 24, 7, 3, 2, gUnk_08757BCC);

    if (SaveProgress_GetFlagA(scene->game))
        func_08077E64(scene, 29, 0, 5, 3, 2, winter ? gUnk_0875A418 : gUnk_08757BA0);
    if (SaveProgress_GetFlagB(scene->game))
        func_08077E64(scene, 29, 14, 5, 2, 2, winter ? gUnk_0875A438 : gUnk_08757C0C);
    if (SaveProgress_GetFlagC(scene->game))
        func_08077E64(scene, 29, 27, 6, 3, 3, winter ? gUnk_0875A424 : gUnk_08757BF8);
}

struct MessageFormatter
{
    u8 padding0[8];
    u8 * game;
};

EC SECTION(".text.f3_0807A708") void func_0807A708(MessageFormatter * self, char const * source, char * destination)
{
    i32 count = 0;
    char code[3];

    code[0] = source[0];
    code[1] = source[1];
    while (code[0] != 0)
    {
        if (code[0] == '<')
        {
            if ((u8) (code[1] - '0') <= 9) source += 5;
            else if (code[1] == 'p')
            {
                for (i32 i = 0; i <= 12 && GetFarmerName(self->game + 0x1bd8)[i] != 0; i++)
                    *destination++ = GetFarmerName(self->game + 0x1bd8)[i];
                source += 3;
            }
            else if (code[1] == 'f')
            {
                for (i32 i = 0; i <= 12 && GetFarmName(self->game + 0x14)[i] != 0; i++)
                    *destination++ = GetFarmName(self->game + 0x14)[i];
                source += 3;
            }
            else if (code[1] == 'c')
            {
                code[2] = source[2];
                char const * name = 0;
                if (code[2] == 'p') name = (char const *) (self->game + 0x21f0);
                else if (code[2] == 'f') name = (char const *) (self->game + 0x21e0);
                else if (code[2] == 's') name = (char const *) (self->game + 0x2200);
                if (name != 0)
                {
                    for (i32 i = 0; i <= 0x10 && name[i] != 0; i++) *destination++ = name[i];
                }
                source += 4;
            }
        }
        else
        {
            destination[0] = code[0];
            destination[1] = code[1];
            destination += 2;
            source += 2;
        }
        count++;
        if (count > 13) break;
        code[0] = source[0];
        code[1] = source[1];
    }
    *destination = 0;
}
