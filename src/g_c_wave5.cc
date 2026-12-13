// Inventory menu hardware context construction (0x080C7F58).
#include "prelude.h"
#include "sprite_animation.hh"

struct InventoryHardwareContext
{
    void * state;
    InventoryHardwareContext() asm("HardwareContext_Initialize");
    virtual ~InventoryHardwareContext();
};

struct InventoryTilePool
{
    u32 storage;
    InventoryTilePool() asm("TilePool_Initialize");
    ~InventoryTilePool();
};

struct InventoryResourcePool
{
    u32 storage;
    InventoryResourcePool() asm("ResourcePool_Initialize");
    ~InventoryResourcePool();
};

EC void TilePool_Destroy(InventoryTilePool *, u32);
EC void ResourcePool_Destroy(InventoryResourcePool *, u32);

inline InventoryTilePool::~InventoryTilePool() { TilePool_Destroy(this, 2); }
inline InventoryResourcePool::~InventoryResourcePool() { ResourcePool_Destroy(this, 2); }

struct InventoryMessageWindow
{
    u32 storage[3];
    InventoryMessageWindow(u32, u32, u32, u32,
        InventoryTilePool const & = InventoryTilePool(),
        InventoryResourcePool const & = InventoryResourcePool()) asm("CreateMessageWindow");
};

struct InventoryAudioPlayer
{
    void * player;
    InventoryAudioPlayer(u32 id) { AudioPlayer_Initialize(this, id); }
    static void AudioPlayer_Initialize(InventoryAudioPlayer *, u32) asm("AudioPlayer_Initialize");
};

struct InventoryTileOwner
{
    u32 heap;
    u32 handle;
    void Initialize() asm("TileHeapOwner_Initialize");
    u32 Allocate(u32 order) asm("TileHandle_Allocate");
    void Release(u32 handle) asm("TileHandle_Release");
    InventoryTileOwner() { Initialize(); handle = 0; }
    InventoryTileOwner(u32 order) { Initialize(); handle = Allocate(order); }
    void Reset(u32 order) { Release(handle); handle = Allocate(order); }
};

struct InventoryPaletteOwner
{
    u32 registry;
    u32 handle;
    void Initialize() asm("ResourceHandles_Initialize");
    u32 Allocate() asm("ResourceHandle_Allocate");
    void Release(u32 handle) asm("ResourceHandle_Release");
    InventoryPaletteOwner() { Initialize(); handle = 0; }
    InventoryPaletteOwner(int) { Initialize(); handle = Allocate(); }
    void Reset() { Release(handle); handle = Allocate(); }
};

struct InventoryMenuContext;

struct InventoryGlyphState
{
    u8 storage[0x9c];
    InventoryGlyphState(InventoryMenuContext * const & owner) asm("func_080E542C");
};

struct InventoryAnimationData : SpriteAnimationSource
{
    u8 storage[0x2c];
    InventoryAnimationData(void const *) asm("func_0805E6CC");
    virtual SpriteAnimationClip GetClip(u32) const;
};

struct InventoryAnimator : SpriteAnimator
{
    InventoryAnimator(SpriteAnimationSource const * source, u32 clip, int speed) asm("func_0805E824");
};

struct InventorySpritePlacement
{
    u16 x, y, palette, tile, priority;
    u32 unknown_0C;
    bool flipX, flipY;
    u32 unknown_14;
    bool visible;
    InventorySpritePlacement()
        : x(0), y(0), palette(0), tile(0), priority(0), unknown_0C(0),
          flipX(false), flipY(false), unknown_14(0), visible(false) {}
};

struct InventorySprite
{
    u16 x, y;
    InventoryAnimator animator;
    InventorySpritePlacement placement;
    bool enabled;
    InventorySprite(SpriteAnimationSource const & source, u32 clip)
        : x(0), y(0), animator(&source, clip, 0x100), enabled(false) {}
};

struct InventoryCountLimit
{
    u32 value;
    InventoryCountLimit(u32 value) : value(value) {}
};

struct InventoryCountSprite
{
    u16 x;
    InventoryCountLimit y;
    InventoryAnimator animator;
    InventorySpritePlacement placement;
    bool enabled;
    u32 value;
    InventoryCountSprite(SpriteAnimationSource const & source)
        : x(12), y(40), animator(&source, 0, 0x100), enabled(true), value(0) {}
};

struct InventoryQuantitySelector
{
    u32 storage[7];
    InventoryQuantitySelector(InventoryMenuContext *) asm("InventoryMenu_InitializeQuantitySelector");
};

struct InventoryEntry
{
    u32 words[4];
};

struct InventoryEntryList
{
    void * state;
    u32 count;
    InventoryEntry entries[40];
    InventoryEntryList() : state(nullptr), count(0) {}
};

EC u8 gUnk_08527094[], gUnk_08728208[], gUnk_087536E4[];

struct InventoryMenuContext : InventoryHardwareContext
{
    void * owner;
    u16 unknown_0C;
    u32 unknown_10;
    i32 unknown_14;
    InventoryAudioPlayer audio;
    void * entryState;
    u32 entryCount;
    InventoryEntry entries[40];
    u32 unknown_2A4;
    u8 unknown_2A8[0xa0];
    InventoryMessageWindow message;
    InventoryTileOwner tiles0;
    InventoryPaletteOwner palette0;
    InventoryTileOwner tiles1;
    InventoryPaletteOwner palette1;
    InventoryTileOwner tiles2;
    InventoryTileOwner tiles3;
    InventoryPaletteOwner palette2;
    InventoryTileOwner tiles4;
    InventoryTileOwner tiles5;
    InventoryPaletteOwner palette3;
    InventoryTileOwner itemTiles[9];
    InventoryPaletteOwner itemPalettes[9];
    u16 irqFlags;
    InventoryGlyphState glyphs;
    InventoryAnimationData animation0, animation1, animation2;
    InventorySprite sprite0, sprite1, sprite2, sprite3;
    InventoryCountSprite countSprite;
    InventoryQuantitySelector quantity;
    u8 flag0, flag1, flag2, flag3;

    SECTION(".text.g4_080C7F58") InventoryMenuContext(void * owner) asm("func_080C7F58");
    virtual ~InventoryMenuContext();
};

InventoryMenuContext::InventoryMenuContext(void * owner) // 0x080C7F58
    : owner(owner), unknown_0C(0), unknown_10(0), unknown_14(-1), audio(1), entryState(nullptr), entryCount(0), unknown_2A4(0),
      message(0, 28, 0, 0),
      tiles0(2), palette0(0), tiles1(2), palette1(0), tiles2(1), tiles3(1), palette2(0),
      tiles4(1), tiles5(1), palette3(0),
      irqFlags(0), glyphs(this),
      animation0(gUnk_08527094), animation1(gUnk_08728208), animation2(gUnk_087536E4),
      sprite0(animation0, 0), sprite1(animation0, 1), sprite2(animation2, 0), sprite3(animation2, 1),
      countSprite(animation1), quantity(this),
      flag0(0), flag1(0), flag2(0), flag3(0)
{
    for (int i = 0; i <= 8; i++)
    {
        itemTiles[i].Reset(2);
        itemPalettes[i].Reset();
    }
}
