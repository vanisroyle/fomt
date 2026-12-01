#include "scene.hh"
#include <stdlib.h>
#include <string.h>

struct MenuResourceKey
{
    u32 index;
    u32 resource;
};

struct TileResource
{
    u32 owner;
    u32 handle;
};

struct MenuResourceNode
{
    u8 color;
    MenuResourceNode * parent;
    MenuResourceNode * left;
    MenuResourceNode * right;
    MenuResourceKey item;
};

typedef void (*ResourceDestroy)(void *, u32);

EC void __builtin_delete(void *);
EC void * __builtin_new(u32);
EC void * InitializeGameScriptEngine(void *, void *) asm("__12ScriptEnginePv");
EC void * SaveData_InitializeNewGame(void *, char const *, char const *, u32, void const *);
EC u8 const gGameSceneVtable[];
EC u8 * gActiveGameScene;
EC u8 * ResetGameScenePositionEntry(u8 *);
EC u8 * ResetGameSceneRenderEntry(u8 *);
EC void GameState_Destroy(void *, u32);
EC void AssignAnimalBase(void *, void const *) asm("__as__6AnimalRC6Animal");
EC u8 * CopySavedAnimalRecords(u8 *, u8 const *);
EC u8 * CopySavedCropRecords(u8 *, u8 const *);
EC void * CopySaveBlock(void *, void const *, u32) asm("memcpy");
EC u8 * CopySavedRucksack(u8 *, u8 const *);
EC void RotateFarmReportIndexLeft(MenuResourceNode *, MenuResourceNode **);
EC void RotateFarmReportIndexRight(MenuResourceNode *, MenuResourceNode **);
EC void DestroyTileResourcePack9(void *, u32);
EC void DestroyTileResourcePack11(TileResource *, u32);
EC void DestroyTileResourcePack12(void *, u32);
EC void ResourceHandle_Release(TileResource *, u32);
EC void ResourceHandles_Destroy(TileResource *, u32);
EC void TaskNode_Destroy(void *, u32);
EC void DestroyMessageWindow(void *, u32);
EC void HardwareContext_Destroy(void *, u32);

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

struct NestedGameStateFactory
{
    AUnk_0800080C * MoveNextFactory()
    {
        AUnk_0800080C * next = factory;
        factory = nullptr;
        return next;
    }

    void const * vtable;
    AUnk_0800080C * factory;
};

EC AScene * InitializeGameStateNestedScene(void *, AUnk_0800080C **) asm("func_08077C40");

inline void * operator new(size_t, SmartPtr<AScene> * address) { return address; }

EC SECTION(".text.linkonce.before_npc_wrappers.080DBC0C") SmartPtr<AScene> * CreateGameStateNestedScene(
    SmartPtr<AScene> * result, NestedGameStateFactory * factory)
{
    AUnk_0800080C * nextFactory = factory->MoveNextFactory();
    SmartPtr<AScene> scene(InitializeGameStateNestedScene(__builtin_new(12), &nextFactory));
    SmartPtr<AScene>::MoveReference move = scene;
    register AScene ** source asm("r1") = &move.source;
    register AScene * nextScene asm("r0") = move.value;
    asm volatile("" : "+l"(source), "+l"(nextScene));
    *source = nullptr;
    new (result) SmartPtr<AScene>(nextScene);
    asm volatile("" : : : "memory");
    return result;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DBC0C")

struct ScriptTransitionFactory
{
    void const * vtable;
    u8 * scene;
    u32 argument;
};

EC void BuildScriptTransitionState(void *, void **, u32) asm("func_08093A58");
EC void TakeScriptTransitionChild(void **, void *) asm("func_08093AD4");
EC u32 GetScriptTransitionResult(void *) asm("func_08093AC8");
EC void DestroyScriptTransitionState(void *, u32) asm("func_08093A88");

EC SECTION(".text.linkonce.before_npc_wrappers.080DC3A0") u8 ** CreateScriptTransitionResult(u8 ** result, ScriptTransitionFactory * factory)
{
    register u8 ** output asm("r8") = result;
    asm("" : "+h"(output));
    register ScriptTransitionFactory * owner asm("r5") = factory;
    asm("" : "+l"(owner));
    u32 transition[3];
    void * child;
    register void ** childSlot asm("r6") = &child;
    asm("" : "+l"(childSlot));
    register u32 zero asm("r7") = 0;
    asm("" : "+l"(zero));
    child = reinterpret_cast<void *>(zero);
    BuildScriptTransitionState(transition, childSlot, owner->argument);
    TakeScriptTransitionChild(childSlot, transition);
    if (child)
        (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);

    u8 * scene = owner->scene;
    *reinterpret_cast<u32 *>(scene + 0xC) = GetScriptTransitionResult(transition);
    register u8 * movedScene asm("r0") = owner->scene;
    asm("" : "+l"(movedScene));
    owner->scene = reinterpret_cast<u8 *>(zero);
    struct SceneMove
    {
        void ** owner;
        u8 * scene;
    };
    SceneMove move;
    move.owner = childSlot;
    move.scene = movedScene;
    asm("" : : "m"(move));
    child = reinterpret_cast<void *>(zero);
    asm("" : : "m"(child));
    *output = movedScene;
    DestroyScriptTransitionState(transition, 2);
    register unsigned long long savedTransferRegisters asm("r6");
    asm volatile("" : "=l"(savedTransferRegisters));
    return output;
}
LINKONCE_END(".text.linkonce.before_npc_wrappers.080DC3A0")

EC SECTION(".text.linkonce.before_animal_assignment.080D40CC") u8 * ResetGameSceneRenderEntry(u8 * entry)
{
    u16 packed[3];
    register u8 * flags asm("r2");
    // Read the packed fields from the stack slot reserved for the copy.
    asm("mov %0, sp" : "=l"(flags) : : "memory");
    register u32 defaultLocation asm("r4") = 0x234;
    asm("" : "+l"(defaultLocation));
    register u32 coordinate asm("r6") = 0;
    asm("" : "+l"(coordinate));
    register u32 firstWord asm("r1") = *reinterpret_cast<u16 *>(flags);
    asm("" : "+l"(firstWord));
    register u32 highMask asm("r3") = ~0x3FFU;
    asm("" : "+l"(highMask));
    register u32 update asm("r0") = highMask;
    asm("" : "+l"(update));
    update &= firstWord;
    update |= defaultLocation;
    *reinterpret_cast<u16 *>(flags) = update;
    register u32 inactive asm("r8") = 0;
    asm("" : "+h"(inactive));
    register u32 control asm("r4") = flags[1];
    asm("" : "+l"(control));
    register u32 lowMask asm("r1") = 3;
    asm("" : "+l"(lowMask));
    update = lowMask;
    asm("" : "+l"(update));
    update &= control;
    flags[1] = update;
    control = *reinterpret_cast<u16 *>(flags + 2);
    asm("" : "+l"(control));
    update = highMask;
    asm("" : "+l"(update));
    update &= control;
    *reinterpret_cast<u16 *>(flags + 2) = update;
    update = flags[3];
    asm("" : "+l"(update));
    lowMask &= update;
    flags[3] = lowMask;
    update = *reinterpret_cast<u16 *>(flags + 4);
    asm("" : "+l"(update));
    highMask &= update;
    *reinterpret_cast<u16 *>(flags + 4) = highMask;
    CopySaveBlock(entry, packed, 6);
    entry[6] = inactive;
    *reinterpret_cast<u16 *>(entry + 8) = coordinate;
    *reinterpret_cast<u16 *>(entry + 10) = coordinate;
    return entry;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D40CC")

EC SECTION(".text.linkonce.before_animal_assignment.080D3EF4") u8 ** CreateGameSceneFromExistingSave(u8 ** result, u8 * config)
{
    u8 ** resultAddress = result;
    register u8 ** output asm("sb") = result;
    register u8 * settings asm("r5") = config;
    asm("" : "+h"(output), "+l"(settings));
    struct OwnershipTransfer
    {
        u8 * original;
        void * oldSave;
        u8 ** source;
        u8 * scene;
        u8 ** destination;
    };
    OwnershipTransfer transfer;
    transfer.destination = resultAddress;
    asm("" : "+m"(transfer.destination));

    register u8 ** localResult asm("sl") = &transfer.original;
    asm("" : "+h"(localResult));
    register u8 * allocation asm("r0") = static_cast<u8 *>(__builtin_new(0x554));
    asm("" : "+l"(allocation));
    register void * save asm("r1") = *reinterpret_cast<void **>(settings + 4);
    asm("" : "+l"(save));
    register u32 zero asm("r4") = 0;
    asm("" : "+l"(zero));
    *reinterpret_cast<u32 *>(settings + 4) = zero;
    register u8 * scene asm("r6") = allocation;
    asm("" : "+l"(scene));
    *reinterpret_cast<u8 const **>(scene) = gGameSceneVtable;
    transfer.oldSave = reinterpret_cast<void *>(zero);
    asm("" : "+m"(transfer.oldSave));

    *reinterpret_cast<void **>(scene + 4) = save;
    register u8 * engine asm("r0") = scene + 8;
    asm("" : "+l"(engine));
    InitializeGameScriptEngine(engine, save);

    register u32 offset asm("r1") = 0xd9;
    asm("" : "+l"(offset));
    offset *= 4;
    asm("" : "+l"(offset));

    register u8 * resumeGame asm("r0") = scene + offset;
    asm("" : "+l"(resumeGame));

    *resumeGame = zero;

    register u32 sceneState asm("r0") = 0xdb;
    asm("" : "+l"(sceneState));
    sceneState *= 4;
    asm("" : "+l"(sceneState));

    register u8 * state asm("r1") = scene + sceneState;
    asm("" : "+l"(state));
    *state = zero;
    register u32 defaultEvent asm("r0") = 0x1D;
    asm("" : "+l"(defaultEvent));
    *reinterpret_cast<u32 *>(state + 4) = defaultEvent;

    register u32 flagsOffset asm("r1") = 0xdd;
    asm("" : "+l"(flagsOffset));
    flagsOffset *= 4;
    asm("" : "+l"(flagsOffset));

    register u8 * flags asm("r2") = scene + flagsOffset;
    asm("" : "+l"(flags));
    register u32 activeFlags asm("r1") = *flags;
    asm("" : "+l"(activeFlags));
    defaultEvent -= 0x3D;
    asm("" : "+l"(defaultEvent));
    defaultEvent &= activeFlags;
    asm("" : "+l"(defaultEvent));
    defaultEvent |= 6;
    asm("" : "+l"(defaultEvent));
    *flags = defaultEvent;
    register u32 oldFlags asm("r1") = *reinterpret_cast<u16 *>(flags);
    asm("" : "+l"(oldFlags));
    register u32 preserve asm("r0") = 0xFFFFF81F;
    asm("" : "+l"(preserve));
    *reinterpret_cast<u16 *>(flags) = preserve & oldFlags;

    register u32 resourceOffset asm("r1") = 0xde;
    asm("" : "+l"(resourceOffset));
    resourceOffset *= 4;
    asm("" : "+l"(resourceOffset));

    register u32 * resourceSlot asm("r0") = reinterpret_cast<u32 *>(scene + resourceOffset);
    asm("" : "+l"(resourceSlot));
    *resourceSlot = zero;
    resourceOffset += 0x14;
    asm("" : "+l"(resourceOffset));
    resourceSlot = reinterpret_cast<u32 *>(scene + resourceOffset);
    asm("" : "+l"(resourceSlot));
    *resourceSlot = zero;

    register u32 scriptOffset asm("r1") = 0x9a;
    asm("" : "+l"(scriptOffset));
    scriptOffset *= 8;
    asm("" : "+l"(scriptOffset));

    resourceSlot = reinterpret_cast<u32 *>(scene + scriptOffset);
    asm("" : "+l"(resourceSlot));
    *resourceSlot = zero;
    register u8 * position asm("r4") = scene + 0x4DC;
    asm("" : "+l"(position));
    register i32 count asm("r5") = 5;
    asm("" : "+l"(count));
    register u8 *** stackMove asm("r1") = &transfer.source;
    asm("" : "+l"(stackMove));
    register u8 *** transferSource asm("r8") = stackMove;
    asm("" : "+h"(transferSource));
    i32 end;

    end = -1;
    asm("" : "+l"(end));
    do
    {
        ResetGameScenePositionEntry(position);
        position += 12;
        --count;
    } while (count != end);
    register u32 renderOffset asm("r0") = 0x524;
    asm("" : "+l"(renderOffset));
    position = scene + renderOffset;
    asm("" : "+l"(position));
    count = 3;
    asm("" : "+l"(count));
    end = -1;
    asm("" : "+l"(end));
    do
    {
        ResetGameSceneRenderEntry(position);
        position += 12;
        --count;
    } while (count != end);
    gActiveGameScene = scene;

    if (transfer.oldSave)
        GameState_Destroy(transfer.oldSave, 3);

    register u8 ** owner asm("r1") = localResult;
    asm("" : "+l"(owner));
    *owner = scene;
    asm("" : "+m"(transfer.original));
    register u8 * released asm("r2") = transfer.original;
    asm("" : "+l"(released));
    register u8 ** sourceSlot asm("r0") = &transfer.original;
    asm("" : "+l"(sourceSlot));
    transfer.source = sourceSlot;
    asm("" : "+m"(transfer.source));
    register u8 *** moved asm("r1") = transferSource;
    asm("" : "+l"(moved));
    *reinterpret_cast<u8 **>(moved + 1) = released;
    asm("" : "+m"(transfer.scene));
    register u8 ** clearSlot asm("r1") = transfer.source;
    asm("" : "+l"(clearSlot));
    register u8 * empty asm("r0") = 0;
    asm("" : "+l"(empty));
    *clearSlot = empty;
    *transfer.destination = released;
    u8 * remaining = transfer.original;
    if (remaining)
        (*reinterpret_cast<void (***)(u8 *, u32)>(remaining))[2](remaining, 3);
    return output;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D3EF4")

EC SECTION(".text.linkonce.after_animal_assignment.080D6C58") u8 ** CreateGameSceneForNewSave(u8 ** result, u8 * config)
{
    u8 ** resultAddress = result;
    register u8 ** output asm("sb") = result;
    register u8 * settings asm("r5") = config;
    asm("" : "+h"(output), "+l"(settings));
    struct OwnershipTransfer
    {
        void * original;
        u8 ** source;
        u8 * scene;
        u8 ** destination;
    };
    OwnershipTransfer transfer;
    transfer.destination = resultAddress;
    asm("" : "+m"(transfer.destination));

    register u8 ** stackResult asm("r1") = reinterpret_cast<u8 **>(&transfer.original);
    asm("" : "+l"(stackResult));
    register u8 ** localResult asm("sl") = stackResult;
    asm("" : "+h"(localResult));
    register u8 * allocation asm("r0") = static_cast<u8 *>(__builtin_new(0x554));
    asm("" : "+l"(allocation));
    register char const * farmerName asm("r6") = reinterpret_cast<char const *>(settings + 4);
    asm("" : "+l"(farmerName));
    register char const * farmName asm("r8") = reinterpret_cast<char const *>(settings + 0x14);
    asm("" : "+h"(farmName));
    register void const * birthday asm("r4") = settings + 0x28;
    asm("" : "+l"(birthday));
    u8 * scene = allocation;
    register u8 * seasonAddress asm("r0") = settings + 0x24;
    asm("" : "+l"(seasonAddress));
    register u32 season asm("r5") = *seasonAddress;
    asm("" : "+l"(season));
    *reinterpret_cast<u8 const **>(scene) = gGameSceneVtable;
    void * save = SaveData_InitializeNewGame(__builtin_new(0x34F4), farmerName, farmName, season, birthday);

    *reinterpret_cast<void **>(scene + 4) = save;
    register u8 * engine asm("r0") = scene;
    asm("" : "+l"(engine));
    engine += 8;
    asm("" : "+l"(engine));
    InitializeGameScriptEngine(engine, save);

    register u32 offset asm("r0") = 0xd9;
    asm("" : "+l"(offset));
    offset *= 4;
    asm("" : "+l"(offset));

    register u8 * resumeGame asm("r1") = scene + offset;
    asm("" : "+l"(resumeGame));

    register u32 zero asm("r3") = 0;
    asm("" : "+l"(zero));
    *resumeGame = 1;

    register u32 startPosition asm("r0") = 0xda;
    asm("" : "+l"(startPosition));
    startPosition *= 4;
    asm("" : "+l"(startPosition));

    register u32 * initialLocation asm("r1") = reinterpret_cast<u32 *>(scene + startPosition);
    asm("" : "+l"(initialLocation));
    *initialLocation = 0xAB;

    register u32 sceneState asm("r0") = 0xdb;
    asm("" : "+l"(sceneState));
    sceneState *= 4;
    asm("" : "+l"(sceneState));

    register u8 * state asm("r1") = scene + sceneState;
    asm("" : "+l"(state));
    *state = zero;
    register u32 defaultEvent asm("r0") = 0x1D;
    asm("" : "+l"(defaultEvent));
    *reinterpret_cast<u32 *>(state + 4) = defaultEvent;

    register u32 flagsOffset asm("r1") = 0xdd;
    asm("" : "+l"(flagsOffset));
    flagsOffset *= 4;
    asm("" : "+l"(flagsOffset));

    register u8 * flags asm("r2") = scene + flagsOffset;
    asm("" : "+l"(flags));
    register u32 activeFlags asm("r1") = *flags;
    asm("" : "+l"(activeFlags));
    defaultEvent -= 0x3D;
    asm("" : "+l"(defaultEvent));
    defaultEvent &= activeFlags;
    asm("" : "+l"(defaultEvent));
    defaultEvent |= 6;
    asm("" : "+l"(defaultEvent));
    *flags = defaultEvent;
    register u32 oldFlags asm("r1") = *reinterpret_cast<u16 *>(flags);
    asm("" : "+l"(oldFlags));
    register u32 preserve asm("r0") = 0xFFFFF81F;
    asm("" : "+l"(preserve));
    *reinterpret_cast<u16 *>(flags) = preserve & oldFlags;

    register u32 resourceOffset asm("r1") = 0xde;
    asm("" : "+l"(resourceOffset));
    resourceOffset *= 4;
    asm("" : "+l"(resourceOffset));

    register u32 * resourceSlot asm("r0") = reinterpret_cast<u32 *>(scene + resourceOffset);
    asm("" : "+l"(resourceSlot));
    *resourceSlot = zero;
    resourceOffset += 0x14;
    asm("" : "+l"(resourceOffset));
    resourceSlot = reinterpret_cast<u32 *>(scene + resourceOffset);
    asm("" : "+l"(resourceSlot));
    *resourceSlot = zero;

    register u32 scriptOffset asm("r1") = 0x9a;
    asm("" : "+l"(scriptOffset));
    scriptOffset *= 8;
    asm("" : "+l"(scriptOffset));

    resourceSlot = reinterpret_cast<u32 *>(scene + scriptOffset);
    asm("" : "+l"(resourceSlot));
    *resourceSlot = zero;
    register u8 * position asm("r4") = scene + 0x4DC;
    asm("" : "+l"(position));
    register i32 count asm("r5") = 5;
    asm("" : "+l"(count));
    register u8 *** stackMove asm("r1") = &transfer.source;
    asm("" : "+l"(stackMove));
    register u8 *** transferSource asm("r8") = stackMove;
    asm("" : "+h"(transferSource));
    register i32 end asm("r6");

    end = -1;
    asm("" : "+l"(end));
    do
    {
        ResetGameScenePositionEntry(position);
        position += 12;
        --count;
    } while (count != end);
    register u32 renderOffset asm("r0") = 0x524;
    asm("" : "+l"(renderOffset));
    position = scene + renderOffset;
    asm("" : "+l"(position));
    count = 3;
    asm("" : "+l"(count));
    end = -1;
    asm("" : "+l"(end));
    do
    {
        ResetGameSceneRenderEntry(position);
        position += 12;
        --count;
    } while (count != end);
    gActiveGameScene = scene;

    register u8 ** owner asm("r1") = localResult;
    asm("" : "+l"(owner));
    *owner = scene;
    asm("" : "+m"(transfer.original));
    register u8 * released asm("r2") = static_cast<u8 *>(transfer.original);
    asm("" : "+l"(released));
    register u8 ** sourceSlot asm("r0") = reinterpret_cast<u8 **>(&transfer.original);
    asm("" : "+l"(sourceSlot));
    transfer.source = sourceSlot;
    asm("" : "+m"(transfer.source));
    register u8 *** moved asm("r1") = transferSource;
    asm("" : "+l"(moved));
    *reinterpret_cast<u8 **>(moved + 1) = released;
    asm("" : "+m"(transfer.scene));
    register u8 ** clearSlot asm("r1") = transfer.source;
    asm("" : "+l"(clearSlot));
    register u8 * empty asm("r0") = 0;
    asm("" : "+l"(empty));
    *clearSlot = empty;
    *transfer.destination = released;
    u8 * remaining = static_cast<u8 *>(transfer.original);
    if (remaining)
        (*reinterpret_cast<void (***)(u8 *, u32)>(remaining))[2](remaining, 3);
    return output;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D6C58")

EC SECTION(".text.linkonce.before_animal_assignment.080D64C8") u8* CopyFarmSavePayload(u8 * save, u8 const * source)
{
    strcpy(reinterpret_cast<char *>(save), reinterpret_cast<char const *>(source));
    register u32 low asm("r1") = *reinterpret_cast<u16 const *>(source + 0x10) << 22;
    asm("" : "+l"(low));
    low >>= 22;
    asm("" : "+l"(low));
    register u32 old asm("r2") = *reinterpret_cast<u16 *>(save + 0x10);
    asm("" : "+l"(old));
    register u32 preserve asm("r0") = ~0x3FFU;
    asm("" : "+l"(preserve));
    preserve = (preserve & old) | low;
    asm("" : "+l"(preserve));
    *reinterpret_cast<u16 *>(save + 0x10) = preserve;
    register u32 fields asm("r3") = source[0x11];
    asm("" : "+l"(fields));
    register u32 selected asm("r1") = 4;
    asm("" : "+l"(selected));
    selected &= fields;
    asm("" : "+l"(selected));
    old = save[0x11];
    asm("" : "+l"(old));
    preserve = ~4U;
    asm("" : "+l"(preserve));
    register u32 merged asm("r0") = (preserve & old) | selected;
    asm("" : "+l"(merged));
    selected = 8U & fields;
    asm("" : "+l"(selected));
    old = ~8U;
    asm("" : "+l"(old));
    merged = (merged & old) | selected;
    asm("" : "+l"(merged));
    selected = 16U & fields;
    asm("" : "+l"(selected));
    old -= 8;
    asm("" : "+l"(old));
    save[0x11] = (merged & old) | selected;
    register u32 * slot asm("r3") = reinterpret_cast<u32 *>(save + 0x14);
    asm("" : "+l"(slot));
    register i32 counter asm("r1") = 10;
    register u32 const * input asm("r2") = reinterpret_cast<u32 const *>(source + 0x14);
    register i32 end asm("r6") = -1;
    asm("" : "+l"(counter), "+l"(input), "+l"(end));
    do
    {
        register u32 word asm("r0") = *input++;
        asm("" : "+l"(input), "+l"(word));
        *slot++ = word;
        asm("" : "+l"(slot));
        --counter;
    } while (counter != end);
    CopySaveBlock(save + 0x40, source + 0x40, 0x1A0);
    register u32 offset asm("r1") = 0x1E0;
    asm("" : "+l"(offset));
    CopySaveBlock(save + offset, source + offset, 0x21C);
    offset = 0x3FC;
    asm("" : "+l"(offset));
    CopySavedCropRecords(save + offset, source + offset);
    offset = 0x5DC;
    asm("" : "+l"(offset));
    CopySavedAnimalRecords(save + offset, source + offset);
    offset = 0x9C8;
    asm("" : "+l"(offset));
    CopySaveBlock(save + offset, source + offset, 0x10CC);
    return save;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D64C8")

EC SECTION(".text.linkonce.before_animal_assignment.080D657C") u8* CopySavedAnimalRecords(u8 * destination, u8 const * input)
{
    register u8 * save asm("r6") = destination;
    register u8 const * source asm("r4") = input;
    asm("" : "+l"(save), "+l"(source));

    {
        register u32 incoming asm("r1") = *reinterpret_cast<u8 const *>(source + 0);
        asm("" : "+l"(incoming));

        incoming <<= 31;
        asm("" : "+l"(incoming));
        incoming >>= 31;
        asm("" : "+l"(incoming));

        register u32 original asm("r2") = *reinterpret_cast<u8 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x1U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u8 *>(save + 0) = result;
    }

    {
        register u32 incoming asm("r0") = *reinterpret_cast<u16 const *>(source + 0);
        asm("" : "+l"(incoming));

        register u32 selected asm("r1") = 0x7feU;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));

        register u32 original asm("r2") = *reinterpret_cast<u16 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x7feU;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | selected;
        asm("" : "+l"(result));
        *reinterpret_cast<u16 *>(save + 0) = result;
    }

    {
        register u32 incoming asm("r3") = source[1];
        asm("" : "+l"(incoming));
        register u32 selected asm("r1") = 8U;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));
        register u32 original asm("r2") = save[1];
        asm("" : "+l"(original));
        register u32 result asm("r0") = (~8U & original) | selected;
        asm("" : "+l"(result));
        selected = 16U & incoming;
        asm("" : "+l"(selected));
        original = ~16U;
        asm("" : "+l"(original));
        save[1] = (result & original) | selected;
    }

    {
        register u32 incoming asm("r2") = *reinterpret_cast<u32 const *>(source + 0);
        asm("" : "+l"(incoming));

        register u32 selected asm("r0") = 0x1fffe000U;
        asm("" : "+l"(selected));
        incoming &= selected;
        asm("" : "+l"(incoming));

        register u32 original asm("r0") = *reinterpret_cast<u32 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r1") = ~0x1fffe000U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u32 *>(save + 0) = result;
    }

    {
        register u32 value asm("r2") = source[3];
        asm("" : "+l"(value));
        register u32 selected asm("r1") = 0x60;
        asm("" : "+l"(selected));
        selected &= value;
        asm("" : "+l"(selected));
        register u32 original asm("r3") = save[3];
        asm("" : "+l"(original));
        register u32 result asm("r0") = (~0x60U & original) | selected;
        asm("" : "+l"(result));
        value >>= 7;
        asm("" : "+l"(value));
        value <<= 7;
        asm("" : "+l"(value));
        register u32 keep asm("r1") = 0x7f;
        asm("" : "+l"(keep));
        result = (result & keep) | value;
        asm("" : "+l"(result));
        save[3] = result;
    }

    {
        register u32 incoming asm("r1") = *reinterpret_cast<u8 const *>(source + 4);
        asm("" : "+l"(incoming));

        incoming <<= 28;
        asm("" : "+l"(incoming));
        incoming >>= 28;
        asm("" : "+l"(incoming));

        register u32 original asm("r2") = *reinterpret_cast<u8 *>(save + 4);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0xfU;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u8 *>(save + 4) = result;
    }

    {
        register u32 incoming asm("r0") = *reinterpret_cast<u16 const *>(source + 4);
        asm("" : "+l"(incoming));

        register u32 selected asm("r1") = 0x3ff0U;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));

        register u32 original asm("r2") = *reinterpret_cast<u16 *>(save + 4);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x3ff0U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | selected;
        asm("" : "+l"(result));
        *reinterpret_cast<u16 *>(save + 4) = result;
    }

    {
        register u32 incoming asm("r2") = *reinterpret_cast<u32 const *>(source + 4);
        asm("" : "+l"(incoming));

        register u32 selected asm("r0") = 0xffc000U;
        asm("" : "+l"(selected));
        incoming &= selected;
        asm("" : "+l"(incoming));

        register u32 original asm("r0") = *reinterpret_cast<u32 *>(save + 4);
        asm("" : "+l"(original));
        register u32 preserve asm("r1") = ~0xffc000U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u32 *>(save + 4) = result;
    }

    {
        register u8 * output asm("r2") = save + 7;
        asm("" : "+l"(output));
        register i32 remaining asm("r3") = 1;
        register u8 const * input asm("r1") = source + 7;
        register i32 end asm("r5") = -1;
        asm("" : "+l"(remaining), "+l"(input), "+l"(end));
        do
        {
            *output = *input;
            ++output;
            ++input;
            --remaining;
        } while (remaining != end);
    }
    strcpy(reinterpret_cast<char *>(save + 0xC), reinterpret_cast<char const *>(source + 0xC));
    strcpy(reinterpret_cast<char *>(save + 0x1C), reinterpret_cast<char const *>(source + 0x1C));
    u8 * output = save + 0x2C;
    asm("" : "+l"(output));
    i32 remaining = 15;
    source += 0x2C;
    register i32 initialEnd asm("r0") = -1;
    asm("" : "+l"(remaining), "+l"(source), "+l"(initialEnd));
    register i32 end asm("r8") = initialEnd;
    asm("" : "+h"(end));
    do
    {
        CopySaveBlock(output, source, 0x3C);
        output += 0x3C;
        source += 0x3C;
        --remaining;
    } while (remaining != end);
    return save;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D657C")

EC SECTION(".text.linkonce.before_animal_assignment.080D66A4") u8* CopySavedCropRecords(u8 * destination, u8 const * input)
{
    register u8 * save asm("r4") = destination;
    register u8 const * source asm("r6") = input;
    asm("" : "+l"(save), "+l"(source));

    {
        register u32 incoming asm("r1") = *reinterpret_cast<u8 const *>(source + 0);
        asm("" : "+l"(incoming));

        incoming <<= 31;
        asm("" : "+l"(incoming));
        incoming >>= 31;
        asm("" : "+l"(incoming));

        register u32 original asm("r2") = *reinterpret_cast<u8 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x1U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u8 *>(save + 0) = result;
    }

    {
        register u32 incoming asm("r0") = *reinterpret_cast<u16 const *>(source + 0);
        asm("" : "+l"(incoming));

        register u32 selected asm("r1") = 0x7feU;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));

        register u32 original asm("r2") = *reinterpret_cast<u16 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x7feU;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | selected;
        asm("" : "+l"(result));
        *reinterpret_cast<u16 *>(save + 0) = result;
    }

    {
        register u32 incoming asm("r0") = *reinterpret_cast<u8 const *>(source + 1);
        asm("" : "+l"(incoming));

        register u32 selected asm("r1") = 0x8U;
        asm("" : "+l"(selected));
        selected &= incoming;
        asm("" : "+l"(selected));

        register u32 original asm("r2") = *reinterpret_cast<u8 *>(save + 1);
        asm("" : "+l"(original));
        register u32 preserve asm("r0") = ~0x8U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | selected;
        asm("" : "+l"(result));
        *reinterpret_cast<u8 *>(save + 1) = result;
    }

    {
        register u32 incoming asm("r2") = *reinterpret_cast<u32 const *>(source + 0);
        asm("" : "+l"(incoming));

        register u32 selected asm("r0") = 0xff000U;
        asm("" : "+l"(selected));
        incoming &= selected;
        asm("" : "+l"(incoming));

        register u32 original asm("r0") = *reinterpret_cast<u32 *>(save + 0);
        asm("" : "+l"(original));
        register u32 preserve asm("r1") = ~0xff000U;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = (preserve & original) | incoming;
        asm("" : "+l"(result));
        *reinterpret_cast<u32 *>(save + 0) = result;
    }

    {
        register u32 value asm("r2") = source[2];
        asm("" : "+l"(value));
        register u32 selected asm("r1") = 0x10;
        asm("" : "+l"(selected));
        selected &= value;
        asm("" : "+l"(selected));
        register u32 original asm("r3") = save[2];
        asm("" : "+l"(original));
        register u32 result asm("r0") = (~0x10U & original) | selected;
        asm("" : "+l"(result));
        value >>= 5;
        asm("" : "+l"(value));
        value <<= 5;
        asm("" : "+l"(value));
        register u32 keep asm("r1") = 0x1f;
        asm("" : "+l"(keep));
        result = (result & keep) | value;
        asm("" : "+l"(result));
        save[2] = result;
    }

    {
        register u32 third asm("r2") = source[3];
        register u32 fourth asm("r0") = source[4];
        asm("" : "+l"(third), "+l"(fourth));
        register u32 lowBits asm("r3") = 3;
        asm("" : "+l"(lowBits));
        fourth &= lowBits;
        asm("" : "+l"(fourth));
        register u32 selected asm("r1") = third >> 8;
        asm("" : "+l"(selected), "+l"(third));
        save[3] = third;
        selected = (selected | fourth) & lowBits;
        asm("" : "+l"(selected));
        register u32 original asm("r2") = save[4];
        asm("" : "+l"(original));
        register u32 updated asm("r0") = (~3U & original) | selected;
        asm("" : "+l"(updated));
        save[4] = updated;
    }
    strcpy(reinterpret_cast<char *>(save + 8), reinterpret_cast<char const *>(source + 8));
    struct CropSlot { u32 words[12]; };
    struct CropHistory { u32 words[2]; };
    register CropSlot * output asm("ip") = reinterpret_cast<CropSlot *>(0x18 + save);
    asm("" : "+h"(output));
    i32 remaining = 7;
    asm("" : "+l"(remaining));
    register CropSlot const * item asm("r2") = reinterpret_cast<CropSlot const *>(source + 0x18);
    asm("" : "+l"(item));
    i32 end = -1;
    asm("" : "+l"(end));
    do
    {
        register CropSlot * to asm("r1") = output;
        asm("" : "+l"(to));
        register CropSlot const * from asm("r0") = item;
        asm("" : "+l"(from));
        *to = *from;
        ++output;
        asm("" : "+h"(output));
        ++item;
        --remaining;
    } while (remaining != end);
    register u32 offset asm("r0") = 0x198;
    asm("" : "+l"(offset));
    register CropHistory * history asm("r3") = reinterpret_cast<CropHistory *>(save + offset);
    asm("" : "+l"(history));
    remaining = 7;
    asm("" : "+l"(remaining));
    register CropHistory const * entry asm("r2") = reinterpret_cast<CropHistory const *>(source + offset);
    asm("" : "+l"(entry));
    register i32 endLow asm("r5") = -1;
    asm("" : "+l"(endLow));
    register i32 historyEnd asm("r9") = endLow;
    asm("" : "+h"(historyEnd));
    register i32 step asm("r7");
    do
    {
        register CropHistory * to asm("r1") = history;
        asm("" : "+l"(to));
        register CropHistory const * from asm("r0") = entry;
        asm("" : "+l"(from));
        // Keep this pair transfer in two Thumb instructions; agbcp spills with these live cursors.
        asm volatile("ldmia %0!, {r5, r7}\n\tstmia %1!, {r5, r7}"
                     : "+l"(from), "+l"(to) : : "r5", "r7", "memory");
        ++history;
        asm("" : "+l"(history));
        ++entry;
        step = -1;
        asm("" : "+l"(step));
        remaining += step;
    } while (remaining != historyEnd);
    offset = 0x1D8;
    asm("" : "+l"(offset));
    register u32 * target asm("r2") = reinterpret_cast<u32 *>(save + offset);
    asm("" : "+l"(target));
    register i32 count asm("r3") = 1;
    register u32 const * tail asm("r1") = reinterpret_cast<u32 const *>(source + offset);
    asm("" : "+l"(count), "+l"(tail));
    register i32 tailEnd asm("r5") = step;
    asm("" : "+l"(tailEnd));
    do
    {
        *target++ = *tail++;
        --count;
    } while (count != tailEnd);
    return save;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D66A4")

EC SECTION(".text.linkonce.before_animal_assignment.080D67C8") u8* CopyAnimalSaveFields(u8 * animal, u8 const * source)
{
    AssignAnimalBase(animal, source);
    animal[0x1C] = source[0x1C];
    register u32 incoming asm("r3") = source[0x1D];
    asm("" : "+l"(incoming));
    register u32 first asm("r1") = (incoming << 31) >> 31;
    asm("" : "+l"(first));
    register u32 oldFlags asm("r2") = animal[0x1D];
    asm("" : "+l"(oldFlags));
    register u32 flags asm("r0") = (~1U & oldFlags) | first;
    asm("" : "+l"(flags));
    register u32 second asm("r1") = 2U & incoming;
    asm("" : "+l"(second));
    register u32 preserve asm("r2") = ~2U;
    asm("" : "+l"(preserve));
    animal[0x1D] = (flags & preserve) | second;
    *reinterpret_cast<u32 *>(animal + 0x20) = *reinterpret_cast<u32 const *>(source + 0x20);
    struct Pair { u32 first; u32 second; };
    *reinterpret_cast<Pair *>(animal + 0x24) = *reinterpret_cast<Pair const *>(source + 0x24);
    register u32 firstField asm("r1") = (*reinterpret_cast<u16 const *>(source + 0x2C) << 22U);
    asm("" : "+l"(firstField));
    firstField >>= 22;
    asm("" : "+l"(firstField));
    register u32 lowOld asm("r2") = *reinterpret_cast<u16 *>(animal + 0x2C);
    asm("" : "+l"(lowOld));
    register u32 lowPreserve asm("r0") = ~0x3FFU;
    asm("" : "+l"(lowPreserve));
    *reinterpret_cast<u16 *>(animal + 0x2C) = (lowPreserve & lowOld) | firstField;
    register u8 const * sourceFlags asm("r0") = source + 0x2D;
    asm("" : "+l"(sourceFlags));
    register u32 inputFlags asm("r0") = *sourceFlags;
    asm("" : "+l"(inputFlags));
    register u8 * destinationFlags asm("r3") = animal + 0x2D;
    asm("" : "+l"(destinationFlags));
    register u32 middle asm("r1") = inputFlags & 0x1C;
    asm("" : "+l"(middle));
    register u32 middleOld asm("r2") = *destinationFlags;
    asm("" : "+l"(middleOld));
    register u32 middlePreserve asm("r0") = ~0x1CU;
    asm("" : "+l"(middlePreserve));
    *destinationFlags = (middlePreserve & middleOld) | middle;
    register u32 finalBits asm("r2") = *reinterpret_cast<u32 const *>(source + 0x2C);
    asm("" : "+l"(finalBits));
    finalBits &= 0x1FE000;
    asm("" : "+l"(finalBits));
    *reinterpret_cast<u32 *>(animal + 0x2C) =
        (*reinterpret_cast<u32 *>(animal + 0x2C) & ~0x1FE000U) | finalBits;
    return animal;
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D67C8")

EC SECTION(".text.linkonce.after_animal_assignment.080D68C0") u8* CopySavedFarmer(u8 * destination, u8 const * input)
{
    u8 * save = destination;
    register u8 const * source asm("r8") = input;
    asm("" : "+h"(source));
    strcpy(reinterpret_cast<char *>(save), reinterpret_cast<char const *>(input));
    strcpy(reinterpret_cast<char *>(save + 0x10), reinterpret_cast<char const *>(source + 0x10));
    register u8 * birthday asm("r1") = save + 0x20;
    asm("" : "+l"(birthday));
    register u8 const * inputBirthday asm("r0") = source + 0x20;
    asm("" : "+l"(inputBirthday));
    *birthday = *inputBirthday;
    struct HeldItemWords { u32 words[2]; };
    register HeldItemWords * locationCopy asm("r1") = reinterpret_cast<HeldItemWords *>(birthday + 4);
    asm("" : "+l"(locationCopy));
    register HeldItemWords const * locationCopyInput asm("r0") = reinterpret_cast<HeldItemWords const *>(source + 0x24);
    asm("" : "+l"(locationCopyInput));
    // Preserve the two-word Thumb transfer for this pair of save fields.
    asm volatile("ldmia %0!, {r2, r3}\n\tstmia %1!, {r2, r3}"
                 : "+l"(locationCopyInput), "+l"(locationCopy) : : "r2", "r3", "memory");
    register u32 * field asm("r3") = reinterpret_cast<u32 *>(save + 0x2C);
    asm("" : "+l"(field));
    register i32 count asm("r1") = 5;
    asm("" : "+l"(count));
    register u32 const * fieldInput asm("r2") = reinterpret_cast<u32 const *>(source + 0x2C);
    asm("" : "+l"(fieldInput));
    register i32 end asm("r4") = -1;
    asm("" : "+l"(end));
    do
    {
        *field++ = *fieldInput++;
        --count;
    } while (count != end);
    register u8 const * in asm("r4") = source + 0x44;
    asm("" : "+l"(in));
    register u32 bits asm("r3") = *in;
    asm("" : "+l"(bits));
    register u32 low asm("r1") = bits << 28;
    asm("" : "+l"(low));
    register u8 * out asm("r5") = save + 0x44;
    asm("" : "+l"(out));
    low >>= 28;
    asm("" : "+l"(low));
    register u32 old asm("r2") = *out;
    asm("" : "+l"(old));
    register u32 combined asm("r0") = (old & ~0xFU) | low;
    asm("" : "+l"(combined));
    register u32 clear asm("r2");

    low = 0x10;
    asm("" : "+l"(low));
    low &= bits;
    asm("" : "+l"(low));
    clear = ~0x10U;

    asm("" : "+l"(clear));
    combined = (combined & clear) | low;
    asm("" : "+l"(combined));

    low = 0x20;
    asm("" : "+l"(low));
    low &= bits;
    asm("" : "+l"(low));
    clear -= 0x10;

    asm("" : "+l"(clear));
    combined = (combined & clear) | low;
    asm("" : "+l"(combined));

    low = 0x40;
    asm("" : "+l"(low));
    low &= bits;
    asm("" : "+l"(low));
    clear -= 0x20;

    asm("" : "+l"(clear));
    combined = (combined & clear) | low;
    asm("" : "+l"(combined));

    *out = combined;
    register u32 preserve asm("r4");

    {
        register u32 value asm("r0") = *reinterpret_cast<u16 const *>(in);
        asm("" : "+l"(value));

        register u32 mask asm("r1") = 0xFF;
        asm("" : "+l"(mask));
        mask <<= 7;
        asm("" : "+l"(mask));
        mask &= value;
        asm("" : "+l"(mask));
        register u32 before asm("r2") = *reinterpret_cast<u16 *>(out);
        asm("" : "+l"(before));
        preserve = 0xFFFF807F;
        asm("" : "+l"(preserve));
        register u32 result asm("r0") = preserve;
        asm("" : "+l"(result));
        result = (result & before) | mask;
        *reinterpret_cast<u16 *>(out) = result;
    }

    {
        register u8 const * record asm("r0") = source;
        asm("" : "+l"(record));
        register u32 incoming asm("r2") = *reinterpret_cast<u32 const *>(record + 0x44);
        asm("" : "+l"(incoming));
        register u32 mask asm("r0") = 0xFF;
        asm("" : "+l"(mask));
        mask <<= 15;
        asm("" : "+l"(mask));
        incoming &= mask;
        asm("" : "+l"(incoming));
        register u32 value asm("r0") = *reinterpret_cast<u32 *>(save + 0x44);
        asm("" : "+l"(value));
        register u32 keep asm("r1") = 0xFF807FFF;
        asm("" : "+l"(keep));
        *reinterpret_cast<u32 *>(save + 0x44) = (value & keep) | incoming;
    }
    register u8 const * inFlags asm("r0") = source + 0x46;
    asm("" : "+l"(inFlags));
    register u32 inputHalf asm("r0") = *reinterpret_cast<u16 const *>(inFlags);
    asm("" : "+l"(inputHalf));
    register u8 * outFlags asm("r3") = save + 0x46;
    asm("" : "+l"(outFlags));

    {
        register u32 value asm("r0") = inputHalf;
        asm("" : "+l"(value));
        asm("" : "+l"(outFlags));
        register u32 mask asm("r1") = 0xFF;
        asm("" : "+l"(mask));
        mask <<= 7;
        asm("" : "+l"(mask));
        mask &= value;
        asm("" : "+l"(mask));
        register u32 before asm("r2") = *reinterpret_cast<u16 *>(outFlags);
        asm("" : "+l"(before));

        asm("" : "+l"(preserve));
        register u32 result asm("r0") = preserve;
        asm("" : "+l"(result));
        result = (result & before) | mask;
        *reinterpret_cast<u16 *>(outFlags) = result;
    }

    register u32 appearance asm("r3");
    register u32 appearanceLow asm("r5");

    {
        register u8 const * from asm("r0") = source + 0x47;
        asm("" : "+l"(from));
        register u32 incoming asm("r1") = *from;
        asm("" : "+l"(incoming));
        incoming >>= 7;
        asm("" : "+l"(incoming));

        register u8 const * record asm("r2") = source;
        asm("" : "+l"(record));
        appearance = *reinterpret_cast<u32 const *>(record + 0x48);
        asm("" : "+l"(appearance));
        appearanceLow = 0x1FFFFFFF;
        asm("" : "+l"(appearanceLow));

        register u8 * to asm("r6") = save + 0x47;
        asm("" : "+l"(to));
        incoming <<= 7;
        asm("" : "+l"(incoming));
        register u32 old asm("r2") = *to;
        asm("" : "+l"(old));
        register u32 stored asm("r0") = (1U << 7) - 1;
        asm("" : "+l"(stored));
        *to = (stored & old) | incoming;
    }

    appearance &= appearanceLow;
    asm("" : "+l"(appearance));
    register u32 value asm("r0") = *reinterpret_cast<u32 *>(save + 0x48);
    asm("" : "+l"(value));
    register u32 retain asm("r1") = 0xE0;
    asm("" : "+l"(retain));
    retain <<= 24;
    asm("" : "+l"(retain));
    *reinterpret_cast<u32 *>(save + 0x48) = (value & retain) | appearance;
    register u8 * priorByte asm("r3");
    register u32 keepByte asm("r5");

    {
        register u8 const * from asm("r0") = source + 0x4b;
        asm("" : "+l"(from));
        register u32 incoming asm("r1") = *from;
        asm("" : "+l"(incoming));
        incoming >>= 5;
        asm("" : "+l"(incoming));

        priorByte = save + 0x4b;
        asm("" : "+l"(priorByte));
        incoming <<= 5;
        asm("" : "+l"(incoming));
        register u32 old asm("r2") = *priorByte;
        asm("" : "+l"(old));

        keepByte = 31;
        asm("" : "+l"(keepByte));
        register u32 stored asm("r0") = keepByte;

        asm("" : "+l"(stored));
        *priorByte = (stored & old) | incoming;
    }

    register u8 const * statusInput asm("r6") = source + 0x4C;
    asm("" : "+l"(statusInput));
    register u32 statusBits asm("r1") = *statusInput;
    asm("" : "+l"(statusBits));
    statusBits <<= 25;
    asm("" : "+l"(statusBits));
    register u8 * statusOutput asm("r3") = priorByte + 1;
    asm("" : "+l"(statusOutput));
    statusBits >>= 25;
    asm("" : "+l"(statusBits));
    register u32 previousByte asm("r2") = *statusOutput;
    asm("" : "+l"(previousByte));
    register u32 highBit asm("r0") = 0xFFFFFF80;
    asm("" : "+l"(highBit));
    highBit = (highBit & previousByte) | statusBits;
    asm("" : "+l"(highBit));
    *statusOutput = highBit;
    register u32 incomingChild asm("r1") = *reinterpret_cast<u16 const *>(statusInput);
    asm("" : "+l"(incomingChild));
    register u32 statusMask asm("r0") = 0xFF;
    asm("" : "+l"(statusMask));
    statusMask <<= 7;
    asm("" : "+l"(statusMask));
    statusMask &= incomingChild;
    asm("" : "+l"(statusMask));
    register u32 previousHalf asm("r1") = *reinterpret_cast<u16 *>(statusOutput);
    asm("" : "+l"(previousHalf));
    preserve = (preserve & previousHalf) | statusMask;
    *reinterpret_cast<u16 *>(statusOutput) = preserve;
    register u8 const * record asm("r3") = source;
    asm("" : "+l"(record));
    register u32 statusWord asm("r2") = *reinterpret_cast<u32 const *>(record + 0x4C) >> 15;
    asm("" : "+l"(statusWord));
    register u8 const * half asm("r0") = source + 0x50;
    asm("" : "+l"(half));
    register u32 statusHalf asm("r4") = *reinterpret_cast<u16 const *>(half);
    asm("" : "+l"(statusHalf));
    register u32 lower13 asm("r6") = 0x1FFF;
    asm("" : "+l"(lower13));
    statusHalf &= lower13;
    asm("" : "+l"(statusHalf));
    register u32 overflow asm("r3") = statusWord >> 17;
    asm("" : "+l"(overflow));
    statusWord <<= 15;
    asm("" : "+l"(statusWord));
    register u32 oldWord asm("r0") = *reinterpret_cast<u32 *>(save + 0x4C);
    asm("" : "+l"(oldWord));
    register u32 lower15 asm("r1") = 0x7FFF;
    asm("" : "+l"(lower15));
    *reinterpret_cast<u32 *>(save + 0x4C) = (oldWord & lower15) | statusWord;
    overflow |= statusHalf;
    asm("" : "+l"(overflow));
    register u8 * finalFlags asm("r2") = save + 0x50;
    asm("" : "+l"(finalFlags));
    overflow &= lower13;
    asm("" : "+l"(overflow));
    register u32 oldHalf asm("r1") = *reinterpret_cast<u16 *>(finalFlags);
    asm("" : "+l"(oldHalf));
    register u32 upper3 asm("r0") = ~0x1FFFU;
    asm("" : "+l"(upper3));
    upper3 = (upper3 & oldHalf) | overflow;
    asm("" : "+l"(upper3));
    *reinterpret_cast<u16 *>(finalFlags) = upper3;
    register u8 const * lastFlags asm("r0") = source + 0x51;
    asm("" : "+l"(lastFlags));
    register u32 upperBits asm("r0") = *lastFlags;
    asm("" : "+l"(upperBits));
    upperBits >>= 5;
    asm("" : "+l"(upperBits));
    ++finalFlags;
    asm("" : "+l"(finalFlags));
    upperBits <<= 5;
    asm("" : "+l"(upperBits));
    register u32 oldFlags asm("r1") = *finalFlags;
    asm("" : "+l"(oldFlags));
    keepByte = (keepByte & oldFlags) | upperBits;
    asm("" : "+l"(keepByte));
    *finalFlags = keepByte;
    register HeldItemWords * heldItemCopy asm("r1") = reinterpret_cast<HeldItemWords *>(save + 0x54);
    asm("" : "+l"(heldItemCopy));
    register HeldItemWords const * heldItemCopyInput asm("r0") = reinterpret_cast<HeldItemWords const *>(source + 0x54);
    asm("" : "+l"(heldItemCopyInput));
    // Use the same two-word transfer as the first pair.
    asm volatile("ldmia %0!, {r2, r3}\n\tstmia %1!, {r2, r3}"
                 : "+l"(heldItemCopyInput), "+l"(heldItemCopy) : : "r2", "r3", "memory");
    CopySaveBlock(save + 0x5C, source + 0x5C, 2);
    CopySavedRucksack(save + 0x60, source + 0x60);
    return save;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D68C0")

EC SECTION(".text.linkonce.after_animal_assignment.080D6A80") u8 * CopySavedRucksack(u8 * destination, u8 const * source)
{
    register u8 * output asm("r7") = destination;
    register u8 const * input asm("r4") = source;
    asm("" : "+l"(output), "+l"(input));
    register u32 zero asm("r0") = 0;
    register u32 * itemSlot asm("r2") = reinterpret_cast<u32 *>(output);
    // Clear the destination item count and advance to the item array.
    asm("stmia %0!, {%1}" : "+l"(itemSlot) : "l"(zero) : "memory");
    register u32 const * itemStart asm("r0") = reinterpret_cast<u32 const *>(input);
    register u32 itemCount asm("r5");
    // Load the source item count and advance to the item array.
    asm("ldmia %0!, {%1}" : "+l"(itemStart), "=l"(itemCount) : : "memory");
    register u32 const * itemEnd asm("r1") = reinterpret_cast<u32 const *>(itemCount * 4 + reinterpret_cast<u32>(itemStart));
    asm("" : "+l"(itemEnd));
    register u32 const * item asm("r3") = itemStart;
    asm("" : "+l"(item));
    for (; item != itemEnd; ++item, ++itemSlot)
    {
        if (itemSlot)
            *itemSlot = *item;
    }
    *reinterpret_cast<u32 *>(output) = itemCount;
    register u32 countOffset asm("r0") = 0x24;
    asm("" : "+l"(countOffset));
    register u32 * cropCountSlot asm("r9") = reinterpret_cast<u32 *>(countOffset + output);
    asm("" : "+h"(cropCountSlot));
    *reinterpret_cast<u32 *>(output + 0x24) = 0;
    register u32 count asm("r1") = *reinterpret_cast<u32 const *>(input + 0x24);
    asm("" : "+l"(count));
    register u32 cropCount asm("r8") = count;
    asm("" : "+h"(cropCount));
    register u16 const * cropStart asm("r1") = reinterpret_cast<u16 const *>(input + 0x28);
    asm("" : "+l"(cropStart));
    register u32 length asm("r2") = cropCount;
    asm("" : "+l"(length));
    register u32 cropBytes asm("r0") = length * 2;
    asm("" : "+l"(cropBytes));
    register u16 const * cropEnd asm("r6") = reinterpret_cast<u16 const *>(cropBytes + reinterpret_cast<u32>(cropStart));
    asm("" : "+l"(cropEnd));
    register u16 const * crop asm("r4") = cropStart;
    register u16 * cropSlot asm("r5") = reinterpret_cast<u16 *>(output + 0x28);
    asm("" : "+l"(crop), "+l"(cropSlot));
    for (; crop != cropEnd; ++crop, ++cropSlot)
    {
        if (cropSlot)
            CopySaveBlock(cropSlot, crop, sizeof(*crop));
    }
    register u32 finalCount asm("r0") = cropCount;
    asm("" : "+l"(finalCount));
    register u32 * finalSlot asm("r1") = cropCountSlot;
    asm("" : "+l"(finalSlot));
    *finalSlot = finalCount;
    register unsigned long long saved asm("r6");
    asm volatile("" : "=l"(saved));
    return output;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D6A80")

EC SECTION(".text.linkonce.after_animal_assignment.080D6B40") u8* CopySavedActorSlotCollections(u8 * destination, u8 const * input)
{
    register u8 * save asm("r5") = destination;
    register u8 const * source asm("r6") = input;

    struct SavedEntry { u32 first; u32 second; };
    asm("" : "+l"(save), "+l"(source));
    *reinterpret_cast<u32 *>(save) = *reinterpret_cast<u32 const *>(source);
    register u32 incoming asm("r3") = source[4];
    asm("" : "+l"(incoming));
    register u32 first asm("r1") = (incoming << 31) >> 31;
    asm("" : "+l"(first));
    register u32 oldFlags asm("r2") = save[4];
    asm("" : "+l"(oldFlags));
    register u32 flags asm("r0") = (~1U & oldFlags) | first;
    asm("" : "+l"(flags));
    register u32 second asm("r1") = 2U & incoming;
    asm("" : "+l"(second));
    register u32 preserve asm("r2") = ~2U;
    asm("" : "+l"(preserve));
    save[4] = (flags & preserve) | second;

    {
        register u32 countOffset asm("r0") = 8;
        asm("" : "+l"(countOffset));
        register u32 * countSlot asm("ip") = reinterpret_cast<u32 *>(countOffset + save);
        asm("" : "+h"(countSlot));
        *reinterpret_cast<u32 *>(save + 8) = 0;
        u32 count;
        count = *reinterpret_cast<u32 const *>(source + 8);
        asm("" : "+l"(count));
        register u32 inputOffset asm("r0") = 12;

        register SavedEntry const * first asm("r1") = reinterpret_cast<SavedEntry const *>(source + inputOffset);
        asm("" : "+l"(first));
        register u32 bytes asm("r0");
        bytes = count * 8;
        asm("" : "+l"(bytes), "+l"(count));
        register SavedEntry const * end asm("r4") = reinterpret_cast<SavedEntry const *>(bytes + reinterpret_cast<u32>(first));
        asm("" : "+l"(end));
        register SavedEntry const * item asm("r2") = first;
        const u32 outputOffset = 12;
        register SavedEntry * output asm("r3") = reinterpret_cast<SavedEntry *>(save + outputOffset);
        asm("" : "+l"(item), "+l"(output));
        for (; item != end; ++item, ++output)
        {
            if (output)
                *output = *item;
        }
        register u32 * finalCount asm("r2") = countSlot;
        asm("" : "+l"(finalCount), "+l"(count));
        *finalCount = count;
    }

    {
        register u32 countOffset asm("r0") = 252;
        asm("" : "+l"(countOffset));
        register u32 * countSlot asm("ip") = reinterpret_cast<u32 *>(countOffset + save);
        asm("" : "+h"(countSlot));

        register u32 const * countInput asm("r1") = reinterpret_cast<u32 const *>(source + 0xFC);
        asm("" : "+l"(countInput));
        register u32 zero asm("r0") = 0;
        asm("" : "+l"(zero));
        register u32 * clearCount asm("r2") = countSlot;
        asm("" : "+l"(clearCount), "+l"(countInput), "+l"(zero));
        *clearCount = zero;

        u32 count;
        count = *countInput;
        asm("" : "+l"(count));
        register u32 inputOffset asm("r0") = 256;
        asm("" : "+l"(inputOffset));
        register SavedEntry const * first asm("r1") = reinterpret_cast<SavedEntry const *>(source + inputOffset);
        asm("" : "+l"(first));
        register u32 bytes asm("r0");
        bytes = count * 8;
        asm("" : "+l"(bytes), "+l"(count));
        register SavedEntry const * end asm("r4") = reinterpret_cast<SavedEntry const *>(bytes + reinterpret_cast<u32>(first));
        asm("" : "+l"(end));
        register SavedEntry const * item asm("r2") = first;

        asm("" : "+l"(item));
        register u32 outputOffset asm("r0") = 256;
        asm("" : "+l"(outputOffset));

        register SavedEntry * output asm("r3") = reinterpret_cast<SavedEntry *>(save + outputOffset);
        asm("" : "+l"(item), "+l"(output));
        for (; item != end; ++item, ++output)
        {
            if (output)
                *output = *item;
        }
        register u32 * finalCount asm("r2") = countSlot;
        asm("" : "+l"(finalCount), "+l"(count));
        *finalCount = count;
    }

    {
        register u32 offset asm("r0") = 288;
        asm("" : "+l"(offset));
        register SavedEntry * output asm("r2") = reinterpret_cast<SavedEntry *>(save + offset);
        asm("" : "+l"(output), "+l"(offset));
        register SavedEntry const * input asm("r0") = reinterpret_cast<SavedEntry const *>(source + offset);
        asm("" : "+l"(input));
        register u32 second asm("r1") = input->second;
        asm("" : "+l"(second), "+l"(input));
        output->first = input->first;
        output->second = second;
    }

    {
        register u32 offset asm("r0") = 296;
        asm("" : "+l"(offset));
        register SavedEntry * output asm("r2") = reinterpret_cast<SavedEntry *>(save + offset);
        asm("" : "+l"(output), "+l"(offset));
        register SavedEntry const * input asm("r0") = reinterpret_cast<SavedEntry const *>(source + offset);
        asm("" : "+l"(input));
        register u32 second asm("r1") = input->second;
        asm("" : "+l"(second), "+l"(input));
        output->first = input->first;
        output->second = second;
    }
    return save;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D6B40")

EC SECTION(".text.linkonce.after_farm_report.080E21E0") void RebalanceMenuResourceIndex(MenuResourceNode * node, MenuResourceNode ** root)
{
    node->color = 0;
    if (node != *root)
    {
        MenuResourceNode * parent = node->parent;
        if (!parent->color)
        {
            u32 black = 1;
            u32 red = 0;
            asm("" : "+l"(black), "+l"(red));
        rebalance:
            {
                MenuResourceNode * grandparent = parent->parent;
                MenuResourceNode * uncle = grandparent->left;
                register u32 uncleColor asm("r1");
                if (parent == uncle)
                {
                    uncle = grandparent->right;
                    if (uncle)
                    {
                        uncleColor = uncle->color;
                        asm("" : "+l"(uncleColor));
                        if (!uncleColor)
                            goto recolor;
                    }
                    if (node == node->parent->right)
                    {
                        node = node->parent;
                        RotateFarmReportIndexLeft(node, root);
                    }
                    node->parent->color = black;
                    asm("" : : "m"(node->parent));
                    node->parent->parent->color = red;
                    asm("" : : "m"(node->parent));
                    RotateFarmReportIndexRight(node->parent->parent, root);
                }
                else if (uncle && (uncleColor = uncle->color))
                    goto rotateLeft;
                else if (uncle)
                {
                recolor:
                    parent->color = black;
                    uncle->color = black;
                    asm("" : : "m"(node->parent));
                    node->parent->parent->color = uncleColor;
                    asm("" : : "m"(node->parent));
                    node = node->parent->parent;
                }
                else
                {
                rotateLeft:
                    if (node == node->parent->left)
                    {
                        node = node->parent;
                        RotateFarmReportIndexRight(node, root);
                    }
                    node->parent->color = black;
                    asm("" : : "m"(node->parent));
                    node->parent->parent->color = red;
                    asm("" : : "m"(node->parent));
                    RotateFarmReportIndexLeft(node->parent->parent, root);
                }
                if (node == *root)
                    goto finish;
                parent = node->parent;
                asm("" : "+l"(parent));
                if (!parent->color)
                    goto rebalance;
            }
        }
    }
    finish:
    (*root)->color = 1;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E21E0")

// Load a resource byte offset from the scene's Thumb literal pool.
#define LOAD_SCENE_RESOURCE_OFFSET(output, offset) asm("ldr %0, =" #offset : "=l"(output))

EC SECTION(".text.linkonce.after_farm_report.080E4564") void DestroyResourcePack11Scene(u8 * scene, u32 flags)
{
    register u8 * context asm("r5") = scene;
    u32 releaseFlags = flags;
    asm("" : "+l"(context), "+l"(releaseFlags));
    register u32 offset asm("r1");
    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x888);
    DestroyTileResourcePack11(reinterpret_cast<TileResource *>(context + offset), 2);
    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x82C);
    TaskNode_Destroy(context + offset, 2);
    offset = 0x820;
    asm("" : "+l"(offset));
    TaskNode_Destroy(context + offset, 2);

    offset = 0x7e8;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x7e4);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x7c0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x7bc);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x708;
    asm("" : "+l"(offset));
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 20;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0") = 0x708;
                asm("" : "+l"(startOffset));
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x6f4);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 20;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x6f4);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0x6e0;
    asm("" : "+l"(offset));
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 20;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0") = 0x6e0;
                asm("" : "+l"(startOffset));
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x62c);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 20;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x62c);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0x618;
    asm("" : "+l"(offset));
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 20;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0") = 0x618;
                asm("" : "+l"(startOffset));
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x564);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 20;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x564);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0x550;
    asm("" : "+l"(offset));
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 20;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0") = 0x550;
                asm("" : "+l"(startOffset));
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x52c);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x528;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x504);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x500;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x4dc);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4d8;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x4b4);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4b0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x48c);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x488;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x464);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x460;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x43c);
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 8))[3](child, 3);
    }

    offset = 0x438;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x434);
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    offset = 0x430;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x42c);
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    offset = 0x428;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x424);
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    offset = 0x420;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x41c);
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    offset = 0x418;
    register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
    asm("" : "+l"(slot));
    void * window = *slot;
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(context, releaseFlags);
}

// Flush scene resource offsets into the final literal pool.
asm(".pushsection .text.linkonce.after_farm_report.080E4564,\"ax\",%progbits\n.ltorg\n.popsection");

EC SECTION(".text.linkonce.after_farm_report.080E4940") void DestroyChickenFestivalHardwareScene(u8 * scene, u32 flags)
{
    register u8 * context asm("r5") = scene;
    u32 releaseFlags = flags;
    asm("" : "+l"(context), "+l"(releaseFlags));
    register u32 offset asm("r1");

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0xaec);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 40;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0xaec);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0xac8);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0xaa4);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0xa8;
    asm("" : "+l"(offset));
    offset <<= 4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0xa7c);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0xa34);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 8;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0xa34);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0xa3;
    asm("" : "+l"(offset));
    offset <<= 4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x9e8);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 8;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x9e8);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x9e4);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x9c;
    asm("" : "+l"(offset));
    offset <<= 4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x9bc);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x998);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x994);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x97;
    asm("" : "+l"(offset));
    offset <<= 4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x96c);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x924);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 8;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x924);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x91c);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 8;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x91c);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x8f8);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x8f4);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x8d;
    asm("" : "+l"(offset));
    offset <<= 4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x8cc);
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x884);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 8;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x884);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x87c);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 8;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x87c);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0xf9;
    asm("" : "+l"(offset));
    offset <<= 3;
    asm("" : "+l"(offset));
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 20;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0") = 0xf9;
                asm("" : "+l"(startOffset));
                startOffset <<= 3;
                asm("" : "+l"(startOffset));
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x7b4);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 20;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x7b4);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x7ac);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 8;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x7ac);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x7a4);
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 8;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x7a4);
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0xf4;
    asm("" : "+l"(offset));
    offset <<= 3;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 8))[3](child, 3);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x79c);
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    offset = 0xf3;
    asm("" : "+l"(offset));
    offset <<= 3;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x794);
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    offset = 0xf2;
    asm("" : "+l"(offset));
    offset <<= 3;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x78c);
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    offset = 0xf1;
    asm("" : "+l"(offset));
    offset <<= 3;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    LOAD_SCENE_RESOURCE_OFFSET(offset, 0x784);
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    offset = 0xf0;
    asm("" : "+l"(offset));
    offset <<= 3;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);
    }

    register u32 childOffset asm("r0");
    LOAD_SCENE_RESOURCE_OFFSET(childOffset, 0x77C);
    register TileResource * last asm("r4") = reinterpret_cast<TileResource *>(context + childOffset);
    asm("" : "+l"(last));
    register u8 * child asm("r1") = *reinterpret_cast<u8 **>(last);
    asm("" : "+l"(child));
    if (child)
        (*reinterpret_cast<ResourceDestroy **>(child))[2](child, 3);

    {
        LOAD_SCENE_RESOURCE_OFFSET(offset, 0x73c);
        register TileResource * first asm("r0") = reinterpret_cast<TileResource *>(context + offset);
        asm("" : "+l"(first));
        if (first)
        {
            if (first != last)
            {
                register TileResource * stop asm("r6") = first;
                asm("" : "+l"(stop));
                do
                {
                    --last;
                    ResourceHandle_Release(last, last->handle);
                    ResourceHandles_Destroy(last, 2);
                } while (stop != last);
            }
        }
    }

    {
        LOAD_SCENE_RESOURCE_OFFSET(offset, 0x72c);
        register TileResource * first asm("r0") = reinterpret_cast<TileResource *>(context + offset);
        asm("" : "+l"(first));
        if (first)
        {
            offset += 0x10;
            asm("" : "+l"(offset));
            last = reinterpret_cast<TileResource *>(context + offset);
            asm("" : "+l"(last));

            // Branch over the literal pool without changing the range comparison flags.
            asm volatile("cmp %0, %1\n\tb 1f\n\t.ltorg\n1:\n\tbeq 2f" : : "l"(first), "l"(last) : "cc", "memory");
            {
                register u32 startOffset asm("r0");
                LOAD_SCENE_RESOURCE_OFFSET(startOffset, 0x72C);
                register TileResource * stop asm("r6") = reinterpret_cast<TileResource *>(context + startOffset);
                asm("" : "+l"(stop));

                do
                {
                    --last;
                    ResourceHandle_Release(last, last->handle);
                    ResourceHandles_Destroy(last, 2);
                } while (stop != last);
            }
            // Skip the release loop when the resource range is empty.
            asm volatile("2:" : : : "memory");
        }
    }

    {
        register u32 singleOffset asm("r1");
        LOAD_SCENE_RESOURCE_OFFSET(singleOffset, 0x724);
        last = reinterpret_cast<TileResource *>(context + singleOffset);
        asm("" : "+l"(last));

        ResourceHandle_Release(last, last->handle);
        ResourceHandles_Destroy(last, 2);
    }

    {
        register u32 singleOffset asm("r0");
        LOAD_SCENE_RESOURCE_OFFSET(singleOffset, 0x71c);
        last = reinterpret_cast<TileResource *>(context + singleOffset);
        asm("" : "+l"(last));

        ResourceHandle_Release(last, last->handle);
        ResourceHandles_Destroy(last, 2);
    }

    register u32 windowOffset asm("r1") = 0xe3;
    asm("" : "+l"(windowOffset));
    windowOffset *= 8;
    asm("" : "+l"(windowOffset));

    register void ** windowSlot asm("r0") = reinterpret_cast<void **>(context + windowOffset);
    asm("" : "+l"(windowSlot));
    void * window = *windowSlot;
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(context, releaseFlags);
}

// Flush scene resource offsets into the final literal pool.
asm(".pushsection .text.linkonce.after_farm_report.080E4940,\"ax\",%progbits\n.ltorg\n.popsection");

#undef LOAD_SCENE_RESOURCE_OFFSET

EC SECTION(".text.linkonce.after_farm_report.080E4D50") void DestroyResourcePack9Scene(u8 * scene, u32 flags)
{
    register u32 offset asm("r1") = 0x5B0;
    asm("" : "+l"(offset));
    DestroyTileResourcePack9(scene + offset, 2);
    offset = 0x594;
    asm("" : "+l"(offset));
    TaskNode_Destroy(scene + offset, 2);
    offset = 0x588;
    asm("" : "+l"(offset));
    TaskNode_Destroy(scene + offset, 2);

    offset = 0x554;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x550;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x52c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x528;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x504;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x500;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4dc;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4d8;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4b4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x4b0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x48c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x488;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x464;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x460;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x43c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 8))[3](child, 3);
    }

    offset = 0x438;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x434;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x430;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x42c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x428;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x424;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x420;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x41c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(scene + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x418;
    asm("" : "+l"(offset));
    register void ** slot asm("r0") = reinterpret_cast<void **>(scene + offset);
    asm("" : "+l"(slot));
    void * window = *slot;
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(scene, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E4D50")

EC SECTION(".text.linkonce.after_farm_report.080E4FF0") void DestroyResourcePack12Scene(u8 * scene, u32 flags)
{
    register u8 * context asm("r5") = scene;
    u32 releaseFlags = flags;
    asm("" : "+l"(context), "+l"(releaseFlags));
    register u32 offset asm("r1") = 0x83C;
    asm("" : "+l"(offset));
    DestroyTileResourcePack12(context + offset, 2);
    offset = 0x830;
    asm("" : "+l"(offset));
    TaskNode_Destroy(context + offset, 2);
    offset = 0x824;
    asm("" : "+l"(offset));
    TaskNode_Destroy(context + offset, 2);

    offset = 0x7ec;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x7e8;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x7c4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x7c0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x79c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x798;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x754;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x750;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x72c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x728;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x6a4;
    asm("" : "+l"(offset));
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 0x64;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0") = 0x6a4;
                asm("" : "+l"(startOffset));
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0x6a0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x61c;
    asm("" : "+l"(offset));
    {
        register void ** start asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(start), "+l"(offset));
        if (start)
        {
            offset += 0x64;
            asm("" : "+l"(offset));
            register void ** cursor asm("r4") = reinterpret_cast<void **>(context + offset);
            asm("" : "+l"(cursor));
            if (start != cursor)
            {
                register u32 startOffset asm("r0") = 0x61c;
                asm("" : "+l"(startOffset));
                register void ** first asm("r6") = reinterpret_cast<void **>(context + startOffset);
                asm("" : "+l"(first));
                do
                {
                    __builtin_delete(*--cursor);
                } while (first != cursor);
            }
        }
    }

    offset = 0x618;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5f4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5f0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5cc;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5c8;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5a4;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x5a0;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x57c;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x578;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x554;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x550;
    asm("" : "+l"(offset));
    {
        register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
        asm("" : "+l"(slot));
        __builtin_delete(*slot);
    }

    offset = 0x544;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 8))[3](child, 3);
    }

    offset = 0x540;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x53c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x538;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x534;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x530;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x52c;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x528;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x524;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x520;
    asm("" : "+l"(offset));
    {
        register u8 ** slot asm("r0") = reinterpret_cast<u8 **>(context + offset);
        asm("" : "+l"(slot));
        register u8 * child asm("r1") = *slot;
        asm("" : "+l"(child));
        if (child)
            (*reinterpret_cast<ResourceDestroy **>(child + 0))[2](child, 3);
    }

    offset = 0x51C;
    asm("" : "+l"(offset));
    register void ** slot asm("r0") = reinterpret_cast<void **>(context + offset);
    asm("" : "+l"(slot));
    void * window = *slot;
    if (window)
        DestroyMessageWindow(window, 3);
    HardwareContext_Destroy(context, releaseFlags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E4FF0")

#undef LINKONCE_END
