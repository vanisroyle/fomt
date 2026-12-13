// Chicken feeding minigame scene construction from asm/code_809E804.s (0x080A6660-0x080B4FFF).
#include "prelude.h"
#include "smart_ptr.hh"
#include "sprite_animation.hh"
#include <new>

struct FeedingHardwareContext
{
    void * state;
    FeedingHardwareContext() asm("HardwareContext_Initialize");
    virtual ~FeedingHardwareContext();
};

struct FeedingTextTiles
{
    u32 unknown_00;
    u8 pixels[0x100];
    FeedingTextTiles() {}
};

struct FeedingTilePool
{
    u32 storage;
    FeedingTilePool() asm("TilePool_Initialize");
    ~FeedingTilePool();
};

struct FeedingResourcePool
{
    u32 storage;
    FeedingResourcePool() asm("ResourcePool_Initialize");
    ~FeedingResourcePool();
};

EC void TilePool_Destroy(FeedingTilePool *, u32);
EC void ResourcePool_Destroy(FeedingResourcePool *, u32);

inline FeedingTilePool::~FeedingTilePool() { TilePool_Destroy(this, 2); }
inline FeedingResourcePool::~FeedingResourcePool() { ResourcePool_Destroy(this, 2); }

struct FeedingMessageWindow
{
    void * window;
    FeedingMessageWindow(u32, u32, u32, u32,
        FeedingTilePool const & = FeedingTilePool(),
        FeedingResourcePool const & = FeedingResourcePool()) asm("CreateMessageWindow");
};

struct FeedingAnimationData : SpriteAnimationSource
{
    u8 storage[0x2c];
    FeedingAnimationData(void const *) asm("func_0805E6CC");
    virtual SpriteAnimationClip GetClip(u32) const;
};

struct FeedingTaskNode
{
    void * previous;
    void * next;
    void const * vtable;
    FeedingTaskNode() {}
};

struct FeedingDisplayFade
{
    void * state;
};

EC u8 gDisplayFadeTaskVtable[], vtable_unk_080E5B70[], vtable_unk_080E5B60[];
EC void * HardwareContext_GetDisplayRegisters(void *);
EC void DisplayFade_Initialize(FeedingDisplayFade *, void *);

template <u8 * VTable>
struct FeedingSceneTask : FeedingTaskNode
{
    FeedingSceneTask()
    {
        previous = nullptr;
        next = nullptr;
        vtable = VTable;
    }
};

struct FeedingFadeTask
{
    FeedingTaskNode node;
    FeedingDisplayFade fade;
    FeedingFadeTask(void * registers)
    {
        node.previous = nullptr;
        node.next = nullptr;
        node.vtable = gDisplayFadeTaskVtable;
        DisplayFade_Initialize(&fade, registers);
    }
};

struct FeedingSpritePlacement
{
    u16 x, y, palette, tile, priority;
    u32 unknown_0C;
    bool flipX, flipY;
    u32 unknown_14;
    bool visible;
};

struct FeedingSprite
{
    SmartPtr<SpriteAnimator> animator;
    SmartPtr<FeedingSpritePlacement> placement;
    SpriteFrameView frame;
};

EC void AudioPlayer_Initialize(void *, u32);

struct FeedingAudioPlayer
{
    void * player;
    FeedingAudioPlayer(u32 id) { AudioPlayer_Initialize(this, id); }
};

struct FeedingTileOwner;
EC void TileHeapOwner_Initialize(FeedingTileOwner *);

struct FeedingTileOwner
{
    u32 heap;
    u32 allocation;
    FeedingTileOwner()
    {
        TileHeapOwner_Initialize(this);
        allocation = 0;
    }
};

struct FeedingTileSet
{
    FeedingTileOwner tiles0, tiles1, tiles2, tiles3, tiles4, tiles5, tiles6, tiles7, tiles8, tiles9, tiles10;
    FeedingTileSet() {}
};

struct FeedingSettings
{
    u32 level;
    u8 progress;
};

struct ChickenFeedingMinigameScene : FeedingHardwareContext
{
    FeedingTextTiles scoreText;
    FeedingTextTiles textBuffers[3];
    SmartPtr<FeedingMessageWindow> message;
    SmartPtr<FeedingAnimationData> animation0, animation1, animation2, animation3;
    SmartPtr<FeedingAnimationData> animation4, animation5, animation6, animation7;
    SmartPtr<FeedingFadeTask> fade;
    u8 textObject[0x20];
    FeedingSprite sprite0, sprite1, sprite2, sprite3, sprite4, sprite5;
    SmartPtr<SpriteAnimator> shadowAnimators[5];
    SmartPtr<FeedingSpritePlacement> shadowPlacements[5];
    SpriteFrameView shadowFrames[5];
    SmartPtr<SpriteAnimator> chickenAnimators[5];
    SmartPtr<FeedingSpritePlacement> chickenPlacements[5];
    SpriteFrameView chickenFrames[5];
    SmartPtr<SpriteAnimator> troughAnimators[5];
    SmartPtr<FeedingSpritePlacement> troughPlacements[5];
    SmartPtr<FeedingSpritePlacement> troughEffectPlacements[5];
    SpriteFrameView troughFrames[5];
    SmartPtr<SpriteAnimator> cursorAnimator;
    SmartPtr<FeedingSpritePlacement> cursorPlacement;
    SpriteFrameView cursorFrame;
    SmartPtr<SpriteAnimator> resultAnimator;
    SmartPtr<FeedingSpritePlacement> resultPlacement;
    SpriteFrameView resultFrame;
    FeedingAudioPlayer audio0, audio1, audio2, audio3, audio4;
    FeedingSceneTask<vtable_unk_080E5B70> task0;
    FeedingSceneTask<vtable_unk_080E5B60> task1;
    u8 unknown_838[0x50];
    FeedingTileSet tiles;
    u8 unknown_8E0[0x30];
    u32 score;
    u8 unknown_914[0x1c];
    u32 levelIndex;
    u8 unknown_934[4];
    u8 difficultyProgress;

    SECTION(".text.080ADF6C") ChickenFeedingMinigameScene(FeedingSettings const & settings) asm("func_080ADF6C");
    virtual ~ChickenFeedingMinigameScene();
};

EC u8 gUnk_0873E5B0[], gUnk_0873DE44[], gUnk_087405A0[], gUnk_0858BA28[];
EC u8 gUnk_0873AE54[], gUnk_0871D51C[], gUnk_0872BE64[], gUnk_0873D6D8[];

ChickenFeedingMinigameScene::ChickenFeedingMinigameScene(FeedingSettings const & settings) // 0x080ADF6C
    : message(new FeedingMessageWindow(0, 24, 0, 0)),
      animation0(new FeedingAnimationData(gUnk_0873E5B0)), animation1(new FeedingAnimationData(gUnk_0873DE44)),
      animation2(new FeedingAnimationData(gUnk_087405A0)), animation3(new FeedingAnimationData(gUnk_0858BA28)),
      animation4(new FeedingAnimationData(gUnk_0873AE54)), animation5(new FeedingAnimationData(gUnk_0871D51C)),
      animation6(new FeedingAnimationData(gUnk_0872BE64)), animation7(new FeedingAnimationData(gUnk_0873D6D8)),
      fade(new FeedingFadeTask(HardwareContext_GetDisplayRegisters(this))),
      audio0(0), audio1(1), audio2(2), audio3(3), audio4(4),
      score(0), levelIndex(settings.level), difficultyProgress(settings.progress)
{
}
