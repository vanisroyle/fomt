#include "g5_link.hh"

struct DisplayRegisterBuffer;
struct OamBuffer;
struct AEntity;
struct JoybusScene;
struct HardwareContext;

EC void DisplayRegisters_Commit(DisplayRegisterBuffer *);
EC void OamBuffer_CommitAndReset(OamBuffer *);
EC void ResetEntityReaction(AEntity *) asm("vfunc_14__7AEntity");
EC void DestroyScriptSceneBase(void *, u32) asm("func_080E0908");
EC void DestroyJoybusScene(void *, u32) asm("func_08093308");
EC void RequestJoybusHandshakeState(u32) asm("func_080D0454");
EC u32 ReadJoybusHandshakeResult() asm("func_080D0678");

EC u8 const gBaseTextSubstitutionsVTable[] asm("vtable_unk_080E76F8");

struct PolymorphicObject
{
    void const * vtable;
};

EC void ** gMenuScanlineHandler asm("gUnk_03000414");

template<class Buffer>
struct BufferTask
{
    STRUCT_PAD(0x00, 0x0C);
    Buffer * buffer;
};

struct EntityReactionState
{
    STRUCT_PAD(0x00, 0x1C);
    u8 reaction;
};

template<unsigned Depth> struct AllocationSubtree
{
    u8 full;
    u8 empty;
    AllocationSubtree<Depth - 1> children[2];
};
template<> struct AllocationSubtree<0> { u32 bits; };

struct ActivityDrawSprite;
struct ActivityDrawCamera;
struct MovingActivitySprite
{
    STRUCT_PAD(0x00, 0x50);
    u32 location;
    i16 x;
    i16 y;
    STRUCT_PAD(0x58, 0x68);
    i32 elevation;
};

struct ActivitySpriteSave
{
    u8 kind : 4;
    u8 flags : 4;
    u32 location;
    i16 x;
    i16 y;
};

EC void DrawActivityNpcSprite(ActivityDrawSprite *, ActivityDrawCamera *, void *, void *, i32, i32, i32, u32);
// The input getters already zero-extend their halfword results.
EC u32 ReadHeldKeysWithoutNarrowing(HardwareContext *) asm("HardwareContext_GetHeldKeys");
EC u32 ReadPressedKeysWithoutNarrowing(HardwareContext *) asm("HardwareContext_GetPressedKeys");

EC void RunMenuScanlineInterrupt(void *) asm("HandleMenuBg1ScanlineInterrupt");

EC u8 const gMapSceneObjectVTable[] asm("vtable_unk_080E61A0");

struct TileHeapFreeEntry
{
    TileHeapFreeEntry * nextFree;
    STRUCT_PAD(0x04, 0x08);
};
struct ResourceFreeEntry { ResourceFreeEntry * nextFree; };

struct SceneOwnerWithGameState
{
    void * vtable;
    void * gameState;
};
EC void GameState_Destroy(void *, u32);
EC void DestroySceneTransitionBase(void *, u32) asm("func_0800080C");
EC void DestroyMapSceneContents(void *, u32);

EC void AllocationTreeLeafPair_MarkFull(AllocationSubtree<1> *);
EC void AllocationTreeLeafPair_MarkEmpty(AllocationSubtree<1> *);

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

#define SAVE_ACTIVITY_SPRITE(section, name, activityKind) \
    EC SECTION(section) void name(MovingActivitySprite * sprite, ActivitySpriteSave * saved) \
    { \
        saved->kind = activityKind; \
        saved->location = sprite->location; \
        saved->x = sprite->x; \
        saved->y = sprite->y; \
    } \
    LINKONCE_END(section)

SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DD410", SaveActivitySpriteVariant11, 11)
SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DD4F0", SaveActivitySpriteVariant10, 10)
SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DD594", SaveActivitySpriteVariant9, 9)
SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DD794", SaveActivitySpriteVariant8, 8)
SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DD86C", SaveActivitySpriteVariant7, 7)
SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DDC24", SaveActivitySpriteVariant5, 5)
SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DDE74", SaveActivitySpriteVariant4, 4)
SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DDF18", SaveActivitySpriteVariant3, 3)
SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DDFBC", SaveActivitySpriteVariant2, 2)
SAVE_ACTIVITY_SPRITE(".text.linkonce.after_npc_wrappers.080DE05C", SaveActivitySpriteVariant1, 1)

#undef SAVE_ACTIVITY_SPRITE

#define MARK_ALLOCATION_SUBTREE_FULL(section, name, depth, markChild) \
    EC SECTION(section) void name(AllocationSubtree<depth> * branch) \
    { \
        markChild(&branch->children[0]); \
        markChild(&branch->children[1]); \
        branch->full = 1; \
        branch->empty = 0; \
    } \
    LINKONCE_END(section)

MARK_ALLOCATION_SUBTREE_FULL(".text.linkonce.after_animal_assignment.080D6EAC", AllocationTreeFourLeafSubtree_MarkFull, 2, AllocationTreeLeafPair_MarkFull)
MARK_ALLOCATION_SUBTREE_FULL(".text.linkonce.after_animal_assignment.080D6ECC", AllocationTreeEightLeafSubtree_MarkFull, 3, AllocationTreeFourLeafSubtree_MarkFull)
MARK_ALLOCATION_SUBTREE_FULL(".text.linkonce.after_animal_assignment.080D6EEC", AllocationTreeBranch_MarkFull, 4, AllocationTreeEightLeafSubtree_MarkFull)

#undef MARK_ALLOCATION_SUBTREE_FULL

#define MARK_ALLOCATION_SUBTREE_EMPTY(section, name, depth, markChild) \
    EC SECTION(section) void name(AllocationSubtree<depth> * branch) \
    { \
        markChild(&branch->children[1]); \
        markChild(&branch->children[0]); \
        branch->full = 0; \
        branch->empty = 1; \
    } \
    LINKONCE_END(section)

MARK_ALLOCATION_SUBTREE_EMPTY(".text.linkonce.after_animal_assignment.080D6F1C", AllocationTreeFourLeafSubtree_MarkEmpty, 2, AllocationTreeLeafPair_MarkEmpty)
MARK_ALLOCATION_SUBTREE_EMPTY(".text.linkonce.after_animal_assignment.080D6F3C", AllocationTreeEightLeafSubtree_MarkEmpty, 3, AllocationTreeFourLeafSubtree_MarkEmpty)
MARK_ALLOCATION_SUBTREE_EMPTY(".text.linkonce.after_animal_assignment.080D6F5C", AllocationTreeBranch_MarkEmpty, 4, AllocationTreeEightLeafSubtree_MarkEmpty)

#undef MARK_ALLOCATION_SUBTREE_EMPTY

#define INITIALIZE_FREE_LIST(section, name, Entry) \
    EC SECTION(section) Entry * name(Entry * first, u32 count, Entry * tail) \
    { \
        Entry * current = first + (count - 1); \
        current->nextFree = tail; \
        while (current != first) \
        { \
            Entry * next = current--; \
            current->nextFree = next; \
        } \
        return current; \
    } \
    LINKONCE_END(section)

INITIALIZE_FREE_LIST(".text.linkonce.after_animal_assignment.080D6D98", ResourceHandleEntries_InitializeFreeList, ResourceFreeEntry)
INITIALIZE_FREE_LIST(".text.linkonce.after_animal_assignment.080D770C", TileHeapEntries_InitializeFreeList, TileHeapFreeEntry)

#undef INITIALIZE_FREE_LIST

#define RESTORE_VTABLE_DESTRUCTOR(section, name, baseVtable) \
    EC SECTION(section) void name(PolymorphicObject * object, u32 flags) \
    { \
        object->vtable = baseVtable; \
        if (flags & 1) \
            delete reinterpret_cast<u8 *>(object); \
    } \
    LINKONCE_END(section)

RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_npc_wrappers.080DE220", DestroyGameScriptTextVariables, gBaseTextSubstitutionsVTable)
RESTORE_VTABLE_DESTRUCTOR(".text.linkonce.after_farm_report.080E4544", DestroyMapSceneObject, gMapSceneObjectVTable)

#undef RESTORE_VTABLE_DESTRUCTOR

EC SECTION(".text.linkonce.before_animal_assignment.080D404C") void DestroyGameStateSceneTransition(SceneOwnerWithGameState * transition, u32 flags)
{
    if (transition->gameState)
        GameState_Destroy(transition->gameState, 3);
    DestroySceneTransitionBase(transition, flags);
}
LINKONCE_END(".text.linkonce.before_animal_assignment.080D404C")

EC SECTION(".text.linkonce.after_animal_assignment.080D780C") bool RunDisplayCommitTask(BufferTask<DisplayRegisterBuffer> * task)
{
    DisplayRegisters_Commit(task->buffer);
    return false;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D780C")

EC SECTION(".text.linkonce.after_animal_assignment.080D781C") bool RunOamCommitTask(BufferTask<OamBuffer> * task)
{
    OamBuffer_CommitAndReset(task->buffer);
    return false;
}
LINKONCE_END(".text.linkonce.after_animal_assignment.080D781C")

EC SECTION(".text.linkonce.after_npc_wrappers.080DCFCC") void ClearNpcReactionEffect(EntityReactionState * entity)
{
    ResetEntityReaction(reinterpret_cast<AEntity *>(entity));
    entity->reaction = 0;
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DCFCC")

EC SECTION(".text.linkonce.after_npc_wrappers.080DDC48") void DrawWalkingActivitySpriteVariant5(MovingActivitySprite * sprite, ActivityDrawCamera * camera, void * sprites, void * tiles)
{
    DrawActivityNpcSprite(reinterpret_cast<ActivityDrawSprite *>(sprite), camera, sprites, tiles, sprite->x, sprite->y, sprite->elevation >> 16, 2);
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DDC48")

EC SECTION(".text.linkonce.after_npc_wrappers.080DE280") void DestroyScriptSceneFromPrimaryInterface(u8 * interface, u32 flags)
{
    DestroyScriptSceneBase(interface - 4, flags);
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DE280")

EC SECTION(".text.linkonce.after_npc_wrappers.080DE28C") void DestroyScriptSceneFromSecondaryInterface(u8 * interface, u32 flags)
{
    DestroyScriptSceneBase(interface - 12, flags);
}
LINKONCE_END(".text.linkonce.after_npc_wrappers.080DE28C")

EC SECTION(".text.linkonce.after_farm_report.080E35DC") void DestroyJoybusSceneFromLinkInterface(u8 * interface, u32 flags)
{
    DestroyJoybusScene(interface - 8, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E35DC")

EC SECTION(".text.linkonce.after_farm_report.080E3730") void IgnoreJoybusSceneIdleTick(JoybusScene *)
{
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3730")

EC SECTION(".text.linkonce.after_farm_report.080E3858") void IgnoreAlternateJoybusSceneIdleTick(JoybusScene *)
{
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3858")

EC SECTION(".text.linkonce.after_farm_report.080E385C") u32 ReadJoybusSceneHeldKeys(u8 * interface)
{
    return ReadHeldKeysWithoutNarrowing(reinterpret_cast<HardwareContext *>(interface - 8));
}
LINKONCE_END(".text.linkonce.after_farm_report.080E385C")

EC SECTION(".text.linkonce.after_farm_report.080E3868") u32 ReadJoybusScenePressedKeys(u8 * interface)
{
    return ReadPressedKeysWithoutNarrowing(reinterpret_cast<HardwareContext *>(interface - 8));
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3868")

EC SECTION(".text.linkonce.after_farm_report.080E3910") bool JoybusScene_IsReady(JoybusScene *)
{
    return true;
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3910")

EC SECTION(".text.linkonce.after_farm_report.080E3A50") u32 ReadJoybusSceneHandshakeResult(JoybusScene *)
{
    return ReadJoybusHandshakeResult();
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3A50")

EC SECTION(".text.linkonce.after_farm_report.080E3A5C") void QueueJoybusSceneWordExchange(JoybusScene *, u32 sendWord, u8 requireHandshake)
{
    Joybus_QueueWordExchange(sendWord, requireHandshake);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3A5C")

EC SECTION(".text.linkonce.after_farm_report.080E3A6C") void QueueJoybusSceneBufferExchange(JoybusScene *, u8 * sendBuffer, u32 sendBytes, u8 * receiveBuffer, u32 receiveBytes)
{
    Joybus_QueueBufferExchange(sendBuffer, sendBytes, receiveBuffer, receiveBytes);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3A6C")

EC SECTION(".text.linkonce.after_farm_report.080E3A80") void RequestJoybusSceneHandshakeState(JoybusScene *)
{
    RequestJoybusHandshakeState(0);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3A80")

EC SECTION(".text.linkonce.after_farm_report.080E3A8C") void SetJoybusSceneHandshakeWords(JoybusScene *, u32 sendWord, u32 expectedWord)
{
    SetJoybusHandshakeWords(sendWord, expectedWord);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3A8C")

EC SECTION(".text.linkonce.after_farm_report.080E44B8") void DestroyMapSceneWithContents(PolymorphicObject * scene, u32 flags)
{
    DestroyMapSceneContents(scene + 1, 2);
    scene->vtable = gMapSceneObjectVTable;
    if (flags & 1)
        delete reinterpret_cast<u8 *>(scene);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E44B8")

EC SECTION(".text.linkonce.after_farm_report.080E5418") void DispatchMenuScanlineInterrupt()
{
    RunMenuScanlineInterrupt(*gMenuScanlineHandler);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E5418")

EC TileHeapFreeEntry * func_080D770C(TileHeapFreeEntry *, u32, TileHeapFreeEntry *) ALIAS(TileHeapEntries_InitializeFreeList);

#undef LINKONCE_END
