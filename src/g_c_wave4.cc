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
