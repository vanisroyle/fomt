#include "g5_link.hh"

struct SceneTransition;
struct TaskNode;
struct ActivityRenderSprite;
struct AScriptEngine;
struct G1MapState;

EC void DestroySceneTransitionBase(SceneTransition *, u32) asm("func_0800080C");
EC void TaskNode_Destroy(TaskNode *, u32);
EC void DestroyActivityRenderSprite(ActivityRenderSprite *, u32);
EC void DestroyBaseScriptEngine(AScriptEngine *, u32) asm("_._13AScriptEngine");
EC void DestroyMapBuffers(G1MapState *, u32);

EC void SetJoybusStatus11WhileBusy() asm("func_080D06A8");

#define WRAPPER_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

#define DESTRUCTOR_WRAPPER(section, name, Type, destroyBase) \
    EC SECTION(section) void name(Type * self, u32 flags) \
    { \
        destroyBase(self, flags); \
    } \
    WRAPPER_END(section)

DESTRUCTOR_WRAPPER(".text.linkonce.before_animal_assignment.080D3C60", DestroyNewGameMenuSceneFactory, SceneTransition, DestroySceneTransitionBase)
DESTRUCTOR_WRAPPER(".text.linkonce.before_animal_assignment.080D3C6C", DestroyNewGameSetupSceneFactory, SceneTransition, DestroySceneTransitionBase)
DESTRUCTOR_WRAPPER(".text.linkonce.before_animal_assignment.080D4040", DestroyIntroSceneFactory, SceneTransition, DestroySceneTransitionBase)
DESTRUCTOR_WRAPPER(".text.linkonce.after_animal_assignment.080D6D8C", DestroyNewGameStartTransition, SceneTransition, DestroySceneTransitionBase)
DESTRUCTOR_WRAPPER(".text.linkonce.before_npc_wrappers.080DB314", DestroyGameStateModeFlagSceneAction, SceneTransition, DestroySceneTransitionBase)
DESTRUCTOR_WRAPPER(".text.linkonce.before_npc_wrappers.080DC1C8", DestroyGameStateLocatedSceneAction, SceneTransition, DestroySceneTransitionBase)
DESTRUCTOR_WRAPPER(".text.linkonce.before_npc_wrappers.080DC288", DestroyGameScriptSceneFactory, SceneTransition, DestroySceneTransitionBase)

DESTRUCTOR_WRAPPER(".text.linkonce.after_animal_assignment.080D7868", DestroyDmaCommitTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_animal_assignment.080D7874", DestroyOamCommitTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_animal_assignment.080D7880", DestroyDisplayCommitTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_animal_assignment.080D7B2C", DestroyAudioUpdateTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_animal_assignment.080D7B38", DestroyVBlankAudioTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_animal_assignment.080D7B44", DestroyTaskListSentinel, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080E0A7C", DestroyDialogWindowTilemapTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080E0A88", DestroyDialogFrameGraphicsTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080E0D64", DestroyClockUploadTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_script_search.080E1018", DestroyMessageWindowGraphicsTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_script_search.080E1024", DestroySpriteTileUploadTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_script_search.080E1030", DestroyCpuDmaQueueTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_script_search.080E10E0", DestroyMessageTileCopyTask, TaskNode, TaskNode_Destroy)
DESTRUCTOR_WRAPPER(".text.linkonce.after_farm_report.080E4238", DestroyMapTilemapDmaTask, TaskNode, TaskNode_Destroy)

DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DD404", DestroyPairedActivitySprite, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DD4E4", DestroyWalkingActivitySpriteVariant11, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DD588", DestroyWalkingActivitySpriteVariant10, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DD788", DestroyWalkingActivitySpriteVariant9, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DD860", DestroyWalkingActivitySpriteVariant8, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DD938", DestroyWalkingActivitySpriteVariant7, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DDC18", DestroyRandomizedActivitySprite, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DDE68", DestroyTimedActivitySprite, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DDF0C", DestroyWalkingActivitySpriteVariant4, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DDFB0", DestroyWalkingActivitySpriteVariant3, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DE050", DestroyWalkingActivitySpriteVariant2, ActivityRenderSprite, DestroyActivityRenderSprite)
DESTRUCTOR_WRAPPER(".text.linkonce.after_npc_wrappers.080DE128", DestroyWalkingActivitySpriteVariant1, ActivityRenderSprite, DestroyActivityRenderSprite)

DESTRUCTOR_WRAPPER(".text.linkonce.after_script_search.080E0EF0", DestroyScriptEngine, AScriptEngine, DestroyBaseScriptEngine)

DESTRUCTOR_WRAPPER(".text.linkonce.after_farm_report.080E59C0", DestroyFarmMapBuffers, G1MapState, DestroyMapBuffers)

#undef DESTRUCTOR_WRAPPER

#define JOYBUS_SCENE_CALLBACK(section, name, callback) \
    EC SECTION(section) void name() \
    { \
        callback(); \
    } \
    WRAPPER_END(section)

JOYBUS_SCENE_CALLBACK(".text.linkonce.after_farm_report.080E3914", StopJoybusSceneTransfers, StopJoybus)
JOYBUS_SCENE_CALLBACK(".text.linkonce.after_farm_report.080E3920", StartJoybusSceneTransfers, StartJoybus)
JOYBUS_SCENE_CALLBACK(".text.linkonce.after_farm_report.080E392C", UpdateJoybusSceneTransfers, Joybus_UpdateTransfers)
JOYBUS_SCENE_CALLBACK(".text.linkonce.after_farm_report.080E3A44", SetBusyJoybusSceneStatus, SetJoybusStatus11WhileBusy)

#undef JOYBUS_SCENE_CALLBACK
#undef WRAPPER_END
