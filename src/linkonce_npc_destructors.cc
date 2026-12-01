#include "prelude.h"

struct ANpcEntity;
struct MovingNpcEntity;

EC void DestroyNpcEntity(ANpcEntity * entity, int flags) asm("_._10ANpcEntity");
EC void DestroyMovingNpc(MovingNpcEntity * entity, u32 flags);

#define NPC_DESTRUCTOR_WRAPPER(name, Type, FlagType, destroyBase) \
    EC SECTION(".text.linkonce.npc_destructors") void name(Type * entity, FlagType flags) \
    { \
        destroyBase(entity, flags); \
    } \
    asm(".pushsection .text.linkonce.npc_destructors,\"ax\",%progbits\n.balign 4,0\n.popsection");

NPC_DESTRUCTOR_WRAPPER(DestroyUnscheduledNpcThree, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyUnscheduledNpcTwo, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyUnscheduledNpcOne, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc30, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc29, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyCarpenterNpc, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc27, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc26, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc25, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc24, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc23, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc22, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc21, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc20, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc19, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc18, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc17, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc16, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc15, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc14, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc13, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc12, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc11, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc10, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc09, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc08, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc07, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc06, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc05, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc04, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc03, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc02, ANpcEntity, int, DestroyNpcEntity)
NPC_DESTRUCTOR_WRAPPER(DestroyScheduledNpc01, ANpcEntity, int, DestroyNpcEntity)

NPC_DESTRUCTOR_WRAPPER(DestroyMovingNpcVariantSix, MovingNpcEntity, u32, DestroyMovingNpc)
NPC_DESTRUCTOR_WRAPPER(DestroyMovingNpcVariantSeven, MovingNpcEntity, u32, DestroyMovingNpc)
NPC_DESTRUCTOR_WRAPPER(DestroyDirectedMovingNpcOne, MovingNpcEntity, u32, DestroyMovingNpc)
NPC_DESTRUCTOR_WRAPPER(DestroyDirectedMovingNpcTwo, MovingNpcEntity, u32, DestroyMovingNpc)

#undef NPC_DESTRUCTOR_WRAPPER
