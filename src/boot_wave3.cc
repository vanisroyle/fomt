#include "prelude.h"

#include <string.h>

// 0x08004570: main loop of the diary / options menu shown from the title screen.

inline void MenuWriteReg(u16 & reg, u16 const & value) { reg = value; }

struct MenuDisplay
{
    u16 control;
    u16 pad_02[3];
    u16 bg0;
    u16 pad_0A;
    u16 bg2;
    u16 bg3;
};

struct MenuFramePosition
{
    u16 y : 8;
    u16 flags : 8;
    u16 x : 9;
    u16 rest : 7;
};

struct MenuSpriteX
{
    u16 x : 9;
    u16 rest : 7;
    void Set(u16 v) { x = v; }
};
struct PACKED ALIGN(2) MenuFrameOffset
{
    u8 y;
    u8 pad;
    u16 x : 9;
    u16 rest : 7;
};

struct MenuSprite
{
    union
    {
        MenuFramePosition a;
        u32 word;
    };
    MenuSpriteX * X() { return reinterpret_cast<MenuSpriteX *>(reinterpret_cast<u16 *>(this) + 1); }
    void SetY(u8 v) { a.y = v; }
    void SetX(u16 v) { X()->x = v; }
    u32 tile;
};

struct MenuFrame
{
    MenuFrameOffset * position;
    u32 pad_04;
    void const * tiles;
    u32 pad_0C;
    void const * palette;
    u32 pad_14[3];
};

struct MenuFrameSource
{
    virtual void Unused0();
    virtual void Unused1();
    virtual MenuFrame GetFrame(u16 index);
};

struct MenuFrameIndex
{
    u16 frame;
    u16 duration;
};

struct MenuAnimator
{
    MenuFrameSource * source;
    struct FrameList
    {
        MenuFrameIndex * first;
        MenuFrameIndex * At(u32 i) { return first + i; }
    } frames;
    u32 pad_08;
    u16 index;
    MenuFrame Current() { return source->GetFrame(frames.At(index)->frame); }
};

struct MenuHandle
{
    void * pool;
    u32 handle;
    u32 TileIndex();
    u32 PaletteIndex();
};

struct MenuKeys
{
    u8 a : 1;
    u8 b : 1;
    u8 select : 1;
    u8 start : 1;
    u8 right : 1;
    u8 left : 1;
    u8 up : 1;
    u8 down : 1;
    u32 rest : 24;
};


inline bool MenuIsOff(u8 value)
{
    if (value != 0)
        return false;
    return true;
}

struct MenuOptions
{
    u8 pad[0x2210];
    u8 controls : 1;
    u8 clock : 1;
    u8 portrait : 1;
    u8 speaker : 1;
    void SetClock(u8 v) { clock = MenuIsOff(v); }
    void SetPortrait(u8 v) { portrait = MenuIsOff(v); }
    void SetSpeaker(u8 v) { speaker = MenuIsOff(v); }
};

struct MenuSlotFlags
{
    i32 controls : 1;
    u32 clock : 1;
    u32 portrait : 1;
    u32 speaker : 1;
};

struct MenuSummary
{
    char text[128];
    bool IsEmpty() const { return text[0] == 0; }
};

struct MenuScene;

struct MenuTask
{
    u32 context;
    void * vtable;
    MenuOptions * options;
    MenuScene * next;
    void * window;
    u32 textSound;
    u32 inputSound;
    u8 graphics[0x30];
    MenuHandle tiles;
    MenuHandle palette;
    MenuSprite optionSprite;
    MenuAnimator animator;
    u8 pad_74[4];
    MenuSprite cursorSprite;
    u32 selected;
    u8 values[6];
    u8 pad_8A[2];
    i32 state;
    u8 pad_90[8];
    MenuSummary summaries[2];
    MenuSlotFlags slotFlags[2];
};

struct MenuAudio
{
    u32 state;
};

EC void HardwareContext_ForceBlank(void *);
EC MenuDisplay * HardwareContext_GetDisplayRegisters(void *);
EC void HardwareContext_CommitFrame(void *);
EC void HardwareContext_UpdateKeys(void *);
EC MenuKeys HardwareContext_GetRepeatedKeys(void *);
EC void Dma3_Copy(void const *, void *, u32);
EC void DrawMessageFrame(void *, u32, u32, u32, u32, u32, u32);
EC void NewGameMenu_DrawOptionLabels(MenuTask *);
EC void ClearMessageWindowButtonMask(void *, u32);
EC void FinishOpeningMessageWindow(void *);
EC void func_08003C28(MenuTask *);
EC void func_08003EEC(MenuTask *);
EC void func_0805E790(MenuFrame *, void *, u32);
EC u32 TileHandle_GetTileIndex(MenuHandle *, u32);
EC u32 ResourceHandle_GetIndex(MenuHandle *, u32);
EC void func_08003DF0(MenuTask *, u32, MenuSprite);
EC void func_08003E88(MenuTask *, u32, MenuSprite);
EC void NewGameMenu_FadeIn(MenuTask *);
EC void NewGameMenu_FadeOut(MenuTask *);
EC u32 func_0805E8F0(MenuAnimator *);
EC void AudioPlayer_StartSong(void *, u16);
EC void AudioPlayer_Initialize(MenuAudio *, u32);
EC void AudioPlayer_FadeOut(MenuAudio *, u32);
EC void ConfigureMessageWindowPromptChoices(void *, char const *, char const *, char const *, u32, u32, u32);
EC void SetMessageWindowTextOptions(void *, char const *, int, int);
EC int GetMessageWindowPhase(void *);
EC int GetMessageWindowSelection(void *);
EC void NewGameMenu_WriteSaveSlot(MenuTask *);
EC u8 NewGameMenu_LoadSaveSlot(MenuTask *);

inline u32 MenuHandle::TileIndex() { return TileHandle_GetTileIndex(this, handle); }
inline u32 MenuHandle::PaletteIndex() { return ResourceHandle_GetIndex(this, handle); }
extern void const * gMenuPalette asm("gUnk_080F9F78");
extern u32 gMenuPaletteSize asm("gUnk_080F9F7C");
extern void const * gMenuTiles asm("gUnk_080F9F70");
extern u32 gMenuTilesSize asm("gUnk_080F9F74");
extern char gMenuOverwritePrompt[] asm("gUnk_080E890C");
extern char gMenuWritePrompt[] asm("gUnk_080E8914");
extern char gMenuYes[] asm("gUnk_080E86EC");
extern char gMenuNo[] asm("gUnk_080E86F0");
extern char gMenuEmptySlot[] asm("gUnk_080E878C");

struct MenuResult
{
    MenuScene * scene;
    MenuResult(MenuScene * s) : scene(s) {}
    MenuResult(MenuResult const & other) : scene(other.scene) {}
};

EC MenuResult RunNewGameMenuTask(MenuTask * self) asm("func_08004570") SECTION(".text.func_08004570");
EC MenuResult RunNewGameMenuTask(MenuTask * self)
{
    u16 value;
    HardwareContext_ForceBlank(self);
    MenuDisplay * display = HardwareContext_GetDisplayRegisters(self);
    u32 zero;
    MenuWriteReg(display->control, (value = 0x1C40, zero = ({ register u32 r asm("r4") = 0; asm("" : "+l"(r)); r; }), value));
    Dma3_Copy(gMenuPalette, reinterpret_cast<void *>(0x05000000), gMenuPaletteSize);
    MenuWriteReg(display->bg3, value = 0x1E4C);
    Dma3_Copy(gMenuTiles, reinterpret_cast<void *>(0x0600C000), gMenuTilesSize);
    DrawMessageFrame(reinterpret_cast<void *>(0x0600F000), 0, 0, 30, 20, zero, zero);
    MenuWriteReg(display->bg2, value = 0x1D40);
    NewGameMenu_DrawOptionLabels(self);
    ClearMessageWindowButtonMask(&self->window, 0x2C);
    FinishOpeningMessageWindow(&self->window);
    func_08003C28(self);
    u16 bg0 = display->bg0;
    bg0 |= 0x40;
    display->bg0 = bg0;
    func_08003EEC(self);
    struct P { void const * p; u32 n; void const * Get() const { return p; } };
    struct G { P pos; P tiles; P palette; P x; };
    G g = ((G (*)(void *, u32))func_0805E790)(self->graphics, 0);
    Dma3_Copy(g.tiles.Get(), reinterpret_cast<void *>(0x06010000 + self->tiles.TileIndex() * 32), 0x80);
    Dma3_Copy(g.palette.Get(), reinterpret_cast<void *>(0x05000200 + self->palette.PaletteIndex() * 32), 0x20);
    for (u32 i = 0; i <= 5; i++)
        func_08003DF0(self, i, self->optionSprite);
    NewGameMenu_FadeIn(self);
    for (;;)
    {
        HardwareContext_CommitFrame(self);
        HardwareContext_UpdateKeys(self);
        func_08003C28(self);
        MenuKeys keys = HardwareContext_GetRepeatedKeys(self);
        switch (self->state)
        {
        case 0:
            if (i32(func_0805E8F0(&self->animator) << 30) < 0)
            {
                MenuFrameOffset * p = self->animator.Current().position;
                self->cursorSprite.SetY(p->y);
                self->cursorSprite.SetX(p->x);
                func_08003DF0(self, self->selected, self->cursorSprite);
                func_08003E88(self, self->selected, self->options != nullptr ? self->cursorSprite : self->optionSprite);
            }
            if (keys.b)
            {
                if (self->options != nullptr)
                {
                    if (self->selected != 1)
                        goto done;
                    AudioPlayer_StartSong(&self->inputSound, 0xC6);
                    self->selected = 0;
                    func_08003EEC(self);
                    func_08003DF0(self, 1, self->optionSprite);
                    func_08003DF0(self, 0, self->cursorSprite);
                }
                else
                {
                    AudioPlayer_StartSong(&self->inputSound, 0xC6);
                    MenuAudio audio;
                    AudioPlayer_Initialize(&audio, 0);
                    AudioPlayer_FadeOut(&audio, 2);
                    goto done;
                }
            }
            else if (keys.a)
            {
                u32 selected = self->selected;
                if (selected == 0)
                {
                    self->selected = 1;
                    func_08003DF0(self, 0, self->optionSprite);
                    func_08003DF0(self, 1, self->cursorSprite);
                    func_08003EEC(self);
                    AudioPlayer_StartSong(&self->inputSound, 0xC5);
                }
                else if (selected == 1)
                {
                    u8 slot = self->values[1];
                    if (self->values[0] != 0)
                    {
                        if ((self->summaries[slot].IsEmpty() ^ 1) != 0)
                        {
                            ConfigureMessageWindowPromptChoices(&self->window, gMenuOverwritePrompt, gMenuYes, gMenuNo, 0, 0, 0);
                            self->state = 2;
                        }
                        else
                        {
                            SetMessageWindowTextOptions(&self->window, gMenuEmptySlot, 0, 0);
                            self->state = 3;
                            AudioPlayer_StartSong(&self->inputSound, 0xC7);
                        }
                    }
                    else
                    {
                        if ((self->summaries[slot].IsEmpty() ^ 1) != 0)
                        {
                            ConfigureMessageWindowPromptChoices(&self->window, gMenuWritePrompt, gMenuYes, gMenuNo, 0, 0, 0);
                            self->state = 1;
                        }
                        else
                            NewGameMenu_WriteSaveSlot(self);
                    }
                }
            }
            else if (keys.right != keys.left)
            {
                u8 value = self->values[self->selected];
                value ^= 1;
                self->values[self->selected] = value;
                if (self->options != nullptr)
                {
                    switch (self->selected)
                    {
                    case 0:
                    case 1:
                        func_08003EEC(self);
                        break;
                    case 2: self->options->controls = value != 0; break;
                    case 3: self->options->SetClock(value); break;
                    case 4: self->options->SetPortrait(value); break;
                    case 5: self->options->SetSpeaker(value); break;
                    }
                }
                else
                {
                    func_08003EEC(self);
                    u32 offset = self->values[1] * sizeof(MenuSlotFlags);
                    MenuSlotFlags * flags = reinterpret_cast<MenuSlotFlags *>(offset + reinterpret_cast<u32>(self));
                    flags += offsetof(MenuTask, slotFlags) / sizeof(MenuSlotFlags);
                    self->values[2] = (*reinterpret_cast<u32 *>(flags) << 31) == 0x80000000;
                    func_08003DF0(self, 2, self->optionSprite);
                    self->values[3] = !flags->clock;
                    func_08003DF0(self, 3, self->optionSprite);
                    self->values[4] = !flags->portrait;
                    func_08003DF0(self, 4, self->optionSprite);
                    self->values[5] = !flags->speaker;
                    func_08003DF0(self, 5, self->optionSprite);
                }
                func_08003DF0(self, self->selected, self->cursorSprite);
                AudioPlayer_StartSong(&self->inputSound, 0xCB);
            }
            else if (self->options != nullptr && keys.down != keys.up)
            {
                u32 previous = self->selected;
                u32 next;
                if (keys.down)
                {
                    if (previous == 0)
                        self->selected = 2;
                    else
                    {
                        next = previous == 5 ? 0 : previous + 1;
                        self->selected = next;
                    }
                }
                else
                {
                    if (previous == 2)
                        self->selected = 0;
                    else if (previous == 1)
                        self->selected = 5;
                    else
                    {
                        next = previous == 0 ? 5 : previous - 1;
                        self->selected = next;
                    }
                }
                func_08003DF0(self, previous, self->optionSprite);
                func_08003DF0(self, self->selected, self->cursorSprite);
                func_08003E88(self, self->selected, self->cursorSprite);
                func_08003EEC(self);
                AudioPlayer_StartSong(&self->inputSound, 0xCB);
            }
            break;
        case 1:
            switch (GetMessageWindowPhase(&self->window))
            {
            case 3:
            default:
                if (GetMessageWindowSelection(&self->window) == 1)
                    NewGameMenu_WriteSaveSlot(self);
                else
                {
                    AudioPlayer_StartSong(&self->inputSound, 0xC5);
                    func_08003EEC(self);
                    self->state = 0;
                }
                break;
            case 6:
                break;
            }
            break;
        case 2:
            switch (GetMessageWindowPhase(&self->window))
            {
            case 3:
            default:
                if (GetMessageWindowSelection(&self->window) == 1)
                {
                    if (NewGameMenu_LoadSaveSlot(self))
                    {
                        MenuAudio audio;
                        AudioPlayer_Initialize(&audio, 0);
                        AudioPlayer_FadeOut(&audio, 2);
                        goto done;
                    }
                }
                else
                {
                    AudioPlayer_StartSong(&self->inputSound, 0xC5);
                    func_08003EEC(self);
                    self->state = 0;
                }
                break;
            case 6:
                break;
            }
            break;
        case 3:
            if (GetMessageWindowPhase(&self->window) != 5)
            {
                func_08003EEC(self);
                self->state = 0;
            }
            break;
        }
    }
done:
    NewGameMenu_FadeOut(self);
    MenuScene * next = self->next;
    self->next = nullptr;
    return MenuResult(next);
}
