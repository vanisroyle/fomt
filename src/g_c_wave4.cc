// Harvest Sprite watering minigame scene construction (0x080C0000-0x080C7F58).
#include "prelude.h"
#include "sprite_animation.hh"
#include "smart_ptr.hh"
#include <new>

struct WateringHardwareContext
{
    void * state;
    WateringHardwareContext() asm("HardwareContext_Initialize");
    virtual ~WateringHardwareContext();
};

struct WateringTextTiles
{
    u32 unknown_00;
    u8 pixels[0x100];
    WateringTextTiles() {}
};

struct WateringTilePool
{
    u32 storage;
    WateringTilePool() asm("TilePool_Initialize");
    ~WateringTilePool();
};

struct WateringResourcePool
{
    u32 storage;
    WateringResourcePool() asm("ResourcePool_Initialize");
    ~WateringResourcePool();
};

EC void TilePool_Destroy(WateringTilePool *, u32);
EC void ResourcePool_Destroy(WateringResourcePool *, u32);

inline WateringTilePool::~WateringTilePool() { TilePool_Destroy(this, 2); }
inline WateringResourcePool::~WateringResourcePool() { ResourcePool_Destroy(this, 2); }

struct WateringMessageWindow
{
    void * window;
    WateringMessageWindow(u32, u32, u32, u32,
        WateringTilePool const & = WateringTilePool(),
        WateringResourcePool const & = WateringResourcePool()) asm("CreateMessageWindow");
};

struct WateringAnimationData : SpriteAnimationSource
{
    u8 storage[0x2c];
    WateringAnimationData(void const *) asm("func_0805E6CC");
    virtual SpriteAnimationClip GetClip(u32) const;
};

struct WateringDisplayFade
{
    void * state;
};

EC u8 gDisplayFadeTaskVtable[], vtable_unk_080E5B70[], vtable_unk_080E5B60[];
EC void * HardwareContext_GetDisplayRegisters(void *);
EC void DisplayFade_Initialize(WateringDisplayFade *, void *);
EC void AudioPlayer_Initialize(void *, u32);

struct WateringTaskNode
{
    void * previous;
    void * next;
    void const * vtable;
    WateringTaskNode() {}
};

template <u8 * VTable>
struct WateringSceneTask : WateringTaskNode
{
    WateringSceneTask()
    {
        previous = nullptr;
        next = nullptr;
        vtable = VTable;
    }
};

struct WateringFadeTask
{
    WateringTaskNode node;
    WateringDisplayFade fade;
    WateringFadeTask(void * registers)
    {
        node.previous = nullptr;
        node.next = nullptr;
        node.vtable = gDisplayFadeTaskVtable;
        DisplayFade_Initialize(&fade, registers);
    }
};

struct WateringSpritePlacement
{
    u16 x, y, palette, tile, priority;
    u32 unknown_0C;
    bool flipX, flipY;
    u32 unknown_14;
    bool visible;
};

struct WateringSprite
{
    SmartPtr<SpriteAnimator> animator;
    SmartPtr<WateringSpritePlacement> placement;
    SpriteFrameView frame;
};

struct WateringAudioPlayer
{
    void * player;
    WateringAudioPlayer(u32 id) { AudioPlayer_Initialize(this, id); }
};

struct WateringTileResources
{
    u8 storage[0x138];
    WateringTileResources() asm("func_080E52A0");
};

struct WateringSettings
{
    u32 value;
    u8 mode;
};

struct SpriteWateringScene : WateringHardwareContext
{
    WateringTextTiles scoreText;
    WateringTextTiles textBuffers[4];
    SmartPtr<WateringMessageWindow> message;
    SmartPtr<WateringAnimationData> animation0, animation1, animation2, animation3, animation4;
    SmartPtr<WateringAnimationData> animation5, animation6, animation7, animation8;
    SmartPtr<WateringFadeTask> fade;
    u8 unknown_548[8];
    WateringSprite sprite0;
    WateringSprite sprite1;
    WateringSprite sprite2;
    SmartPtr<SpriteAnimator> animator3;
    SmartPtr<WateringSpritePlacement> placement3;
    SpriteFrameView frame3;
    SmartPtr<SpriteAnimator> animator4;
    SmartPtr<WateringSpritePlacement> placement4;
    SpriteFrameView frame4;
    // One animator drawn at each of the 25 field cells.
    SmartPtr<SpriteAnimator> cellAnimator0;
    SmartPtr<WateringSpritePlacement> cellPlacements0[25];
    SpriteFrameView cellFrame0;
    SmartPtr<SpriteAnimator> cellAnimator1;
    SmartPtr<WateringSpritePlacement> cellPlacements1[25];
    SpriteFrameView cellFrame1;
    SmartPtr<SpriteAnimator> animator5;
    SmartPtr<WateringSpritePlacement> placement5;
    SpriteFrameView frame5;
    SmartPtr<SpriteAnimator> animator6;
    SmartPtr<WateringSpritePlacement> placement6;
    SpriteFrameView frame6;
    u8 textObject[0x20];
    SmartPtr<SpriteAnimator> animator7;
    SmartPtr<WateringSpritePlacement> placement7;
    SpriteFrameView frame7;
    SmartPtr<SpriteAnimator> animator8;
    SmartPtr<WateringSpritePlacement> placement8;
    SpriteFrameView frame8;
    SmartPtr<SpriteAnimator> animator9;
    SmartPtr<WateringSpritePlacement> placement9;
    SpriteFrameView frame9;
    WateringAudioPlayer audio0, audio1, audio2, audio3, audio4;
    WateringSceneTask<vtable_unk_080E5B70> task0;
    WateringSceneTask<vtable_unk_080E5B60> task1;
    WateringTileResources tiles;
    u32 completed;
    u8 unknown_978[8];
    u32 settingValue;
    u8 unknown_984[4];
    u8 mode;

    SECTION(".text.g4_080C0DCC") SpriteWateringScene(WateringSettings const & settings) asm("func_080C0DCC");
    virtual ~SpriteWateringScene();
};

EC u8 gUnk_0873E5B0[], gUnk_0873DE44[], gUnk_087405A0[], gUnk_0858BA28[], gUnk_0873D5FC[];
EC u8 gUnk_08740908[], gUnk_0871D51C[], gUnk_0872BE64[], gUnk_0873D6D8[];

SpriteWateringScene::SpriteWateringScene(WateringSettings const & settings) // 0x080C0DCC
    : message(new WateringMessageWindow(0, 24, 0, 0)),
      animation0(new WateringAnimationData(gUnk_0873E5B0)), animation1(new WateringAnimationData(gUnk_0873DE44)),
      animation2(new WateringAnimationData(gUnk_087405A0)), animation3(new WateringAnimationData(gUnk_0858BA28)),
      animation4(new WateringAnimationData(gUnk_0873D5FC)), animation5(new WateringAnimationData(gUnk_08740908)),
      animation6(new WateringAnimationData(gUnk_0871D51C)), animation7(new WateringAnimationData(gUnk_0872BE64)),
      animation8(new WateringAnimationData(gUnk_0873D6D8)),
      fade(new WateringFadeTask(HardwareContext_GetDisplayRegisters(this))),
      audio0(0), audio1(1), audio2(2), audio3(3), audio4(4),
      completed(0), settingValue(settings.value), mode(settings.mode)
{
}

struct WateringCell
{
    u8 watered;
    u8 sprouted;
    u8 unknown_02[2];
};

struct WateringRoundSettings
{
    u8 stepFrames;
    u8 count;
    u8 endFrames;
    u8 unknown_03;
};

struct WateringPlayState
{
    STRUCT_PAD(0, 0x728);
    SpriteAnimator * canAnimator;
    STRUCT_PAD(0x72C, 0x810);
    WateringAudioPlayer music;
    STRUCT_PAD(0x814, 0x818);
    WateringAudioPlayer jingle;
    STRUCT_PAD(0x81C, 0x820);
    WateringAudioPlayer effect;
    STRUCT_PAD(0x824, 0x89C);
    u32 phase;
    STRUCT_PAD(0x8A0, 0x8B0);
    u32 round;
    u8 cursorX;
    u8 cursorY;
    u8 cellX;
    u8 cellY;
    i8 stepX;
    i8 stepY;
    STRUCT_PAD(0x8BA, 0x8BC);
    u32 action;
    u32 facing;
    u8 actionChanged;
    u8 markerVisible;
    STRUCT_PAD(0x8C6, 0x904);
    WateringCell cells[25];
    u8 buttonReleased;
    u8 wateringBlocked;
    STRUCT_PAD(0x96A, 0x979);
    u8 wateringTimer;
    u8 refillTimer;
    STRUCT_PAD(0x97B, 0x97F);
    u8 wateredCount;
};

EC const WateringRoundSettings gUnk_08107FE0[];
EC u32 ReadWateringHeldKeys(void *) asm("HardwareContext_GetHeldKeys");
EC void AudioPlayer_StartSong(void *, u32);
EC void AudioPlayer_SetTempo(void *, u32);

static inline u32 TestHeldKey(u32 mask, u32 keys)
{
    return mask & keys;
}

EC void UpdateSpriteWateringPlayer(WateringPlayState * scene) asm("func_080C76D4");

EC SECTION(".text.g4_080C76D4") void UpdateSpriteWateringPlayer(WateringPlayState * scene) // 0x080C76D4
{
    u32 keys = ReadWateringHeldKeys(scene);

    switch (scene->action)
    {
    case 4:
        if (scene->cursorX > 0x58)
        {
            scene->cursorX -= 2;
            scene->stepX -= 2;
            if (scene->stepX == -16)
            {
                scene->stepX = 0;
                scene->cellX--;
                u8 held = TestHeldKey(0x20, keys);
                if (!held)
                {
                    scene->action = held;
                    scene->actionChanged = 1;
                }
            }
            else if (scene->stepX == 0)
            {
                u8 held = TestHeldKey(0x20, keys);
                if (!held)
                {
                    scene->action = held;
                    scene->actionChanged = 1;
                }
            }
        }
        else if (scene->cursorX == 0x58)
        {
            scene->action = 0;
            scene->actionChanged = 1;
        }
        break;
    case 5:
        if (scene->cursorX < 0x98)
        {
            scene->cursorX += 2;
            scene->stepX += 2;
            if (scene->stepX == 16)
            {
                scene->stepX = 0;
                scene->cellX++;
                u8 held = TestHeldKey(0x10, keys);
                if (!held)
                {
                    scene->action = 1;
                    scene->actionChanged = 1;
                }
            }
            else if (scene->stepX == 0)
            {
                if (!TestHeldKey(0x10, keys))
                {
                    scene->action = 1;
                    scene->actionChanged = 1;
                }
            }
        }
        else if (scene->cursorX == 0x98)
        {
            scene->action = 1;
            scene->actionChanged = 1;
        }
        break;
    case 6:
        if (scene->cursorY > 0x31)
        {
            scene->cursorY -= 2;
            scene->stepY -= 2;
            if (scene->stepY == -16)
            {
                scene->stepY = 0;
                scene->cellY--;
                if (!TestHeldKey(0x40, keys))
                {
                    scene->action = 2;
                    scene->actionChanged = 1;
                }
            }
            else if (scene->stepY == 0)
            {
                if (!TestHeldKey(0x40, keys))
                {
                    scene->action = 2;
                    scene->actionChanged = 1;
                }
            }
        }
        else if (scene->cursorY == 0x31)
        {
            scene->action = 2;
            scene->actionChanged = 1;
        }
        break;
    case 7:
        if (scene->cursorY < 0x71)
        {
            scene->cursorY += 2;
            scene->stepY += 2;
            if (scene->stepY == 16)
            {
                scene->stepY = 0;
                scene->cellY++;
                if (!TestHeldKey(0x80, keys))
                {
                    scene->action = 3;
                    scene->actionChanged = 1;
                }
            }
            else if (scene->stepY == 0)
            {
                if (!TestHeldKey(0x80, keys))
                {
                    scene->action = 3;
                    scene->actionChanged = 1;
                }
            }
        }
        else if (scene->cursorY == 0x71)
        {
            scene->action = 3;
            scene->actionChanged = 1;
        }
        break;
    case 8:
    {
        int cell = scene->cellX + scene->cellY * 5;
        if (scene->wateringTimer == 0)
        {
            scene->markerVisible = 1;
            scene->cursorY -= 10;
        }
        else if (scene->wateringTimer == 20)
        {
            scene->cells[cell].watered = 1;
        }
        else if (scene->wateringTimer == 50 && !scene->wateringBlocked)
        {
            scene->cells[cell].sprouted = 1;
            AudioPlayer_StartSong(&scene->effect, 0x6c);
        }
        if (++scene->wateringTimer == 60)
        {
            scene->cursorY += 10;
            scene->markerVisible = 0;
            scene->wateringTimer = 0;
            scene->action = scene->facing;
            scene->actionChanged = 1;
            if (keys & 1)
                scene->buttonReleased = 0;
            if (scene->wateredCount == gUnk_08107FE0[scene->round].count)
            {
                scene->wateredCount = 0;
                scene->phase = 5;
                AudioPlayer_SetTempo(&scene->music, 0x100);
                AudioPlayer_StartSong(&scene->jingle, 0xbb);
            }
        }
        break;
    }
    case 9:
        if (++scene->refillTimer == 60)
        {
            scene->refillTimer = 0;
            scene->action = scene->facing;
            scene->actionChanged = 1;
            scene->canAnimator->speed_q8 = 0x100;
            SetSpriteAnimatorClip(scene->canAnimator, 6);
            if (keys & 1)
                scene->buttonReleased = 0;
        }
        break;
    }

    if (scene->buttonReleased)
        return;
    if (keys & 1)
        return;
    scene->buttonReleased = 1;
}
