// Chicken Festival scene loop.
#include "prelude.h"
#include "scene.hh"

struct ChickenFestivalBusyFlag
{
    u32 active;
    bool IsActive() const { return active != 0; }
};

struct ChickenFestivalScene
{
    STRUCT_PAD(0, 0x704);
    u8 audio[0x9C];
    ChickenFestivalBusyFlag * transition;
    STRUCT_PAD(0x7A4, 0xB14);
    i32 phase;
    STRUCT_PAD(0xB18, 0xB32);
    u8 finished;
};

struct ChickenFestivalDisplayRegisters
{
    STRUCT_PAD(0, 0x50);
    u16 blendControl;
};

struct ChickenFestivalLayerMask
{
    u16 value;
    ChickenFestivalLayerMask(u16 layers) : value(layers) {}
    operator u16() const { return value; }
};

struct ChickenFestivalSceneResult
{
    struct Transfer
    {
        ChickenFestivalSceneResult * source;
        AUnk_0800080C * value;
        Transfer(ChickenFestivalSceneResult * owner, AUnk_0800080C * ptr) : source(owner), value(ptr) {}
    };

    mutable AUnk_0800080C * inner;

    explicit ChickenFestivalSceneResult(AUnk_0800080C * value = nullptr) : inner(value) {}
    ChickenFestivalSceneResult(ChickenFestivalSceneResult const & other) : inner(other.inner) { other.inner = nullptr; }
    ChickenFestivalSceneResult(Transfer const & transfer)
    {
        AUnk_0800080C * value = transfer.value;
        transfer.source->inner = nullptr;
        inner = value;
    }
    ~ChickenFestivalSceneResult() { delete inner; }

    Transfer Move() { return Transfer(this, inner); }
};

EC void BlankChickenFestivalDisplay(ChickenFestivalScene *);
EC ChickenFestivalDisplayRegisters * HardwareContext_GetDisplayRegisters(ChickenFestivalScene *);
EC void ResetChickenFestivalScene(ChickenFestivalScene *);
EC void AudioPlayer_StartSong(void *, u32);
EC void HardwareContext_CommitFrame(ChickenFestivalScene *);
EC void func_080B469C(ChickenFestivalScene *);
EC void func_080B5824(ChickenFestivalScene *);
EC void func_080B7648(ChickenFestivalScene *);
EC void func_080B888C(ChickenFestivalScene *);

static inline void SetBlendControl(ChickenFestivalDisplayRegisters * display, u16 const & value)
{
    display->blendControl = value;
}

EC SECTION(".text.g_low_080B44EC") ChickenFestivalSceneResult func_080B44EC(ChickenFestivalScene * scene) // 0x080B44EC
{
    BlankChickenFestivalDisplay(scene);
    // The original keeps an unused stack copy of the layer mask.
    volatile u16 layerMaskCopy;
    ChickenFestivalDisplayRegisters * display = HardwareContext_GetDisplayRegisters(scene);
    register volatile u16 * maskCopy asm("r1") = &layerMaskCopy;
    asm ("" : "+l" (maskCopy));
    register unsigned visibleLayers asm("r2") = 0x3F;
    asm ("" : "+l" (visibleLayers));
    *maskCopy = visibleLayers;
    display->blendControl = visibleLayers;
    ResetChickenFestivalScene(scene);
    AudioPlayer_StartSong(scene->audio, 0x21);

    while (!scene->finished)
    {
        HardwareContext_CommitFrame(scene);
        switch (scene->phase)
        {
        case 1: func_080B469C(scene); break;
        case 2: func_080B7648(scene); break;
        case 0: func_080B5824(scene); break;
        case 3: func_080B888C(scene); break;
        }
    }

    while (scene->transition->IsActive())
        HardwareContext_CommitFrame(scene);

    ChickenFestivalSceneResult next;
    return next.Move();
}
