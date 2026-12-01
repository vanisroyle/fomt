    .section .rodata

	.global vtable_unk_080E59EC
vtable_unk_080E59EC:
	.incbin "baserom.gba", 0xE59EC, 0x8
	.4byte DestroyNewGameMenuSceneFactory
	.4byte CreateNewGameMenuScene

	.global vtable_unk_080E59FC
vtable_unk_080E59FC:
	.incbin "baserom.gba", 0xE59FC, 0x8
	.4byte DestroyNewGameSetupSceneFactory
	.4byte CreateNewGameSetupScene

	.global vtable_unk_080E5A0C
vtable_unk_080E5A0C:
	.incbin "baserom.gba", 0xE5A0C, 0x8
	.4byte DestroyGameSceneGraphicsResources

	.global vtable_unk_080E5A18
vtable_unk_080E5A18:
	.incbin "baserom.gba", 0xE5A18, 0xC
	.4byte IntroScene_Run

	@ ASprite
	.global vtable_unk_080E5A28
vtable_unk_080E5A28:
	.incbin "baserom.gba", 0xE5A28, 0x8
	.4byte DestroyBaseSprite
	.incbin "baserom.gba", 0xE5A34, 0x8

	.global vtable_unk_080E5A3C
vtable_unk_080E5A3C:
	.incbin "baserom.gba", 0xE5A3C, 0x8
	.4byte DestroyIntroSceneFactory
	.4byte CreateIntroScene

	.global vtable_unk_080E5A4C
vtable_unk_080E5A4C:
	.incbin "baserom.gba", 0xE5A4C, 0x8
	.4byte DestroyGameStateSceneTransition
	.4byte CreateGameSceneFromExistingSave

	.global vtable_unk_080E5A5C
vtable_unk_080E5A5C:
	.incbin "baserom.gba", 0xE5A5C, 0x8
	.4byte DestroySceneTransitionMessage

	.global vtable_unk_080E5A68
vtable_unk_080E5A68:
	.incbin "baserom.gba", 0xE5A68, 0xC
	.4byte NewGameMenuScene_Run

	.global vtable_unk_080E5A78
vtable_unk_080E5A78:
	.incbin "baserom.gba", 0xE5A78, 0x8
	.4byte DestroyNewGameStartTransition
	.4byte CreateGameSceneForNewSave

	.global vtable_unk_080E5A88
vtable_unk_080E5A88:
	.incbin "baserom.gba", 0xE5A88, 0xC
	.4byte NewGameSetupScene_Run

	.global vtable_unk_080E5A98
vtable_unk_080E5A98:
	.incbin "baserom.gba", 0xE5A98, 0xC

	.global vtable_unk_080E5AA4
vtable_unk_080E5AA4:
	.incbin "baserom.gba", 0xE5AA4, 0xC
	.4byte NewGameChoiceDialogScene_Run

	.global vtable_unk_080E5AB4
vtable_unk_080E5AB4:
	.incbin "baserom.gba", 0xE5AB4, 0xC

	.global vtable_unk_080E5AC0
vtable_unk_080E5AC0:
	.incbin "baserom.gba", 0xE5AC0, 0xC
	.4byte NameEntryScene_Run

	.global vtable_unk_080E5AD0
vtable_unk_080E5AD0:
	.incbin "baserom.gba", 0xE5AD0, 0x8
	.4byte RunDmaCommandVectorTask
	.4byte DestroyDmaCommitTask

	.global vtable_unk_080E5AE0
vtable_unk_080E5AE0:
	.incbin "baserom.gba", 0xE5AE0, 0x8
	.4byte RunOamCommitTask
	.4byte DestroyOamCommitTask

	.global vtable_unk_080E5AF0
vtable_unk_080E5AF0:
	.incbin "baserom.gba", 0xE5AF0, 0x8
	.4byte RunDisplayCommitTask
	.4byte DestroyDisplayCommitTask

	.global gHardwareContextVtable
gHardwareContextVtable:
	.incbin "baserom.gba", 0xE5B00, 0xC

	.global gVBlankIrqSubscriptionVtable
gVBlankIrqSubscriptionVtable:
	.incbin "baserom.gba", 0xE5B0C, 0x8
	.4byte DestroyVBlankTaskListOwnerFromRegistration

	.global gVBlankRootTaskListVtable
gVBlankRootTaskListVtable:
	.incbin "baserom.gba", 0xE5B18, 0xC
	.4byte DestroyVBlankTaskListOwner
	.incbin "baserom.gba", 0xE5B28, 0x14

	.global vtable_unk_080E5B3C
vtable_unk_080E5B3C:
	.incbin "baserom.gba", 0xE5B3C, 0x8
	.4byte DestroyVBlankIrqRegistration

	.global vtable_unk_080E5B48
vtable_unk_080E5B48:
	.incbin "baserom.gba", 0xE5B48, 0x8
	.4byte DestroyVBlankScanlineHandler

	.global vtable_unk_080E5B54
vtable_unk_080E5B54:
	.incbin "baserom.gba", 0xE5B54, 0x8
	.4byte DestroyBaseVBlankScanlineHandler

	.global vtable_unk_080E5B60
vtable_unk_080E5B60:
	.incbin "baserom.gba", 0xE5B60, 0xC
	.4byte DestroyAudioUpdateTask

	.global vtable_unk_080E5B70
vtable_unk_080E5B70:
	.incbin "baserom.gba", 0xE5B70, 0xC
	.4byte DestroyVBlankAudioTask

	.global gDisplayFadeTaskVtable
gDisplayFadeTaskVtable:
	.incbin "baserom.gba", 0xE5B80, 0x10

	.global gIrqTaskListVtable
gIrqTaskListVtable:
	.incbin "baserom.gba", 0xE5B90, 0x24

	.global gTaskListVtable
gTaskListVtable:
	.incbin "baserom.gba", 0xE5BB4, 0x24

	.global vtable_unk_080E5BD8
vtable_unk_080E5BD8:
	.incbin "baserom.gba", 0xE5BD8, 0xC
	.4byte DestroyTaskListSentinel

	.global gTaskNodeVtable
gTaskNodeVtable:
	.incbin "baserom.gba", 0xE5BE8, 0x10

	.global gGameSceneVtable
gGameSceneVtable:
	.incbin "baserom.gba", 0xE5BF8, 0x10

	.global vtable_unk_080E5C08
vtable_unk_080E5C08:
	.incbin "baserom.gba", 0xE5C08, 0x8
	.4byte DestroyScriptSceneTaskOwner

	.global vtable_unk_080E5C14
vtable_unk_080E5C14:
	.incbin "baserom.gba", 0xE5C14, 0x8
	.4byte DestroyGameStateModeFlagSceneFactory
	.4byte CreateGameStateModeFlagScene

	.global vtable_unk_080E5C24
vtable_unk_080E5C24:
	.incbin "baserom.gba", 0xE5C24, 0x8
	.4byte DestroyGameStateModeFlagSceneAction
	.incbin "baserom.gba", 0xE5C30, 0x4

	.global vtable_unk_080E5C34
vtable_unk_080E5C34:
	.incbin "baserom.gba", 0xE5C34, 0x8
	.4byte DestroyGameScriptSceneVariant20Factory
	.4byte CreateMapScriptScene

	.global vtable_unk_080E5C44
vtable_unk_080E5C44:
	.incbin "baserom.gba", 0xE5C44, 0x8
	.4byte DestroyGameScriptSceneVariant29Factory
	.4byte CreateChildhoodMemoryScriptScene

	.global vtable_unk_080E5C54
vtable_unk_080E5C54:
	.incbin "baserom.gba", 0xE5C54, 0x8
	.4byte DestroyScriptSceneFactoryWithContextPair
	.4byte CreateOwnedScriptSceneWithContextPair

	.global vtable_unk_080E5C64
vtable_unk_080E5C64:
	.incbin "baserom.gba", 0xE5C64, 0x8
	.4byte DestroyScriptSceneFactoryWithByteArgument
	.4byte CreateScriptSceneWithByteArgument

	.global vtable_unk_080E5C74
vtable_unk_080E5C74:
	.incbin "baserom.gba", 0xE5C74, 0x8
	.4byte DestroyScriptSceneFactoryWithWordArgument
	.4byte CreateScriptSceneWithWordArgument

	.global vtable_unk_080E5C84
vtable_unk_080E5C84:
	.incbin "baserom.gba", 0xE5C84, 0x8
	.4byte DestroyAlternateScriptSceneFactoryWithWordArgument
	.4byte CreateFirstAlternateScriptSceneWithWordArgument

	.global vtable_unk_080E5C94
vtable_unk_080E5C94:
	.incbin "baserom.gba", 0xE5C94, 0x8
	.4byte DestroyGameScriptSceneVariant21Factory
	.4byte CreateSecondAlternateScriptSceneWithWordArgument

	.global vtable_unk_080E5CA4
vtable_unk_080E5CA4:
	.incbin "baserom.gba", 0xE5CA4, 0x8
	.4byte DestroyGameScriptSceneVariant24Factory
	.4byte CreateAlternateMapScriptScene

	.global vtable_unk_080E5CB4
vtable_unk_080E5CB4:
	.incbin "baserom.gba", 0xE5CB4, 0x8
	.4byte DestroyGameScriptSceneVariant19Factory
	.4byte CreateSpriteFeedingScriptScene

	.global vtable_unk_080E5CC4
vtable_unk_080E5CC4:
	.incbin "baserom.gba", 0xE5CC4, 0x8
	.4byte DestroyGameScriptSceneVariant1BFactory
	.4byte CreateGameScriptSceneVariant1B

	.global vtable_unk_080E5CD4
vtable_unk_080E5CD4:
	.incbin "baserom.gba", 0xE5CD4, 0x8
	.4byte DestroyGameScriptSceneVariant1CFactory
	.4byte CreateGameScriptSceneVariant1C

	.global vtable_unk_080E5CE4
vtable_unk_080E5CE4:
	.incbin "baserom.gba", 0xE5CE4, 0x8
	.4byte DestroyGameScriptSceneVariant1AFactory
	.4byte CreateGameScriptSceneVariant1A

	.global vtable_unk_080E5CF4
vtable_unk_080E5CF4:
	.incbin "baserom.gba", 0xE5CF4, 0x8
	.4byte DestroyGameScriptSceneVariant2BFactory
	.4byte CreateGameScriptSceneVariant2B

	.global vtable_unk_080E5D04
vtable_unk_080E5D04:
	.incbin "baserom.gba", 0xE5D04, 0x8
	.4byte DestroyGameScriptSceneVariant28Factory
	.4byte CreateFestivalResultsScriptScene

	.global vtable_unk_080E5D14
vtable_unk_080E5D14:
	.incbin "baserom.gba", 0xE5D14, 0x8
	.4byte DestroyGameScriptSceneVariant27Factory
	.4byte CreateFrisbeeScriptScene

	.global vtable_unk_080E5D24
vtable_unk_080E5D24:
	.incbin "baserom.gba", 0xE5D24, 0x8
	.4byte DestroyGameScriptSceneVariant26Factory
	.4byte CreateMedalExchangeScriptScene

	.global vtable_unk_080E5D34
vtable_unk_080E5D34:
	.incbin "baserom.gba", 0xE5D34, 0x8
	.4byte DestroyGameScriptSceneVariant25Factory
	.4byte CreateHorseRaceScriptScene

	.global vtable_unk_080E5D44
vtable_unk_080E5D44:
	.incbin "baserom.gba", 0xE5D44, 0x8
	.4byte DestroyGameScriptSceneVariant1EOr1FFactory
	.4byte CreateGameScriptSceneVariant25

	.global vtable_unk_080E5D54
vtable_unk_080E5D54:
	.incbin "baserom.gba", 0xE5D54, 0x8
	.4byte DestroyGameScriptSceneVariant18Factory
	.4byte CreateGameScriptSceneVariant1EOr1F

	.global vtable_unk_080E5D64
vtable_unk_080E5D64:
	.incbin "baserom.gba", 0xE5D64, 0x8
	.4byte DestroyGameScriptSceneVariant16Factory
	.4byte CreateGameScriptSceneVariant18

	.global vtable_unk_080E5D74
vtable_unk_080E5D74:
	.incbin "baserom.gba", 0xE5D74, 0x8
	.4byte DestroyGameStateNestedSceneFactory
	.4byte CreateGameStateNestedScene

	.global vtable_unk_080E5D84
vtable_unk_080E5D84:
	.incbin "baserom.gba", 0xE5D84, 0x8
	.4byte DestroyGameScriptSceneVariant17Factory
	.4byte CreateGameScriptSceneVariant17

	.global vtable_unk_080E5D94
vtable_unk_080E5D94:
	.incbin "baserom.gba", 0xE5D94, 0x8
	.4byte DestroyGameScriptSceneVariant11Factory
	.4byte CreateGameScriptSceneVariant11

	.global vtable_unk_080E5DA4
vtable_unk_080E5DA4:
	.incbin "baserom.gba", 0xE5DA4, 0x8
	.4byte DestroyGameScriptSceneVariant14Factory
	.4byte CreateGameScriptSceneVariant14

	.global vtable_unk_080E5DB4
vtable_unk_080E5DB4:
	.incbin "baserom.gba", 0xE5DB4, 0x8
	.4byte DestroyGameScriptSceneVariant12Factory
	.4byte CreateGameScriptSceneVariant12

	.global vtable_unk_080E5DC4
vtable_unk_080E5DC4:
	.incbin "baserom.gba", 0xE5DC4, 0x8
	.4byte DestroyGameScriptSceneVariant13Factory
	.4byte CreateGameScriptSceneVariant13

	.global vtable_unk_080E5DD4
vtable_unk_080E5DD4:
	.incbin "baserom.gba", 0xE5DD4, 0x8
	.4byte DestroyGameScriptSceneVariant10Factory
	.4byte CreateGameScriptSceneVariant10

	.global vtable_unk_080E5DE4
vtable_unk_080E5DE4:
	.incbin "baserom.gba", 0xE5DE4, 0x8
	.4byte DestroyGameScriptSceneVariant0CFactory
	.4byte CreateGameScriptSceneVariant0C

	.global vtable_unk_080E5DF4
vtable_unk_080E5DF4:
	.incbin "baserom.gba", 0xE5DF4, 0x8
	.4byte DestroyGameScriptSceneVariant0DFactory
	.4byte CreateGameScriptSceneVariant0D

	.global vtable_unk_080E5E04
vtable_unk_080E5E04:
	.incbin "baserom.gba", 0xE5E04, 0x8
	.4byte DestroyGameScriptSceneVariant0FFactory
	.4byte CreateGameScriptSceneVariant0F

	.global vtable_unk_080E5E14
vtable_unk_080E5E14:
	.incbin "baserom.gba", 0xE5E14, 0x8
	.4byte DestroyGameScriptSceneVariant0EFactory
	.4byte CreateParameterizedNestedScriptScene

	.global vtable_unk_080E5E24
vtable_unk_080E5E24:
	.incbin "baserom.gba", 0xE5E24, 0x8
	.4byte DestroyGameScriptSceneVariant0BFactory
	.4byte CreateGameScriptSceneVariant0B

	.global vtable_unk_080E5E34
vtable_unk_080E5E34:
	.incbin "baserom.gba", 0xE5E34, 0x8
	.4byte DestroyGameScriptSceneVariant0AFactory
	.4byte CreateGameScriptSceneVariant0A

	.global vtable_unk_080E5E44
vtable_unk_080E5E44:
	.incbin "baserom.gba", 0xE5E44, 0x8
	.4byte DestroyGameStateLocatedSceneAction
	.incbin "baserom.gba", 0xE5E50, 0x4

	.global vtable_unk_080E5E54
vtable_unk_080E5E54:
	.incbin "baserom.gba", 0xE5E54, 0x8
	.4byte DestroyGameScriptSceneVariant1DFactory
	.4byte CreateGameScriptSceneVariant1D

	.global vtable_unk_080E5E64
vtable_unk_080E5E64:
	.incbin "baserom.gba", 0xE5E64, 0x10

	.global vtable_unk_080E5E74
vtable_unk_080E5E74:
	.incbin "baserom.gba", 0xE5E74, 0x8
	.4byte DestroyGameScriptSceneFactory
	.4byte CreateScriptSceneWithEntrySpec

	.global vtable_unk_080E5E84
vtable_unk_080E5E84:
	.incbin "baserom.gba", 0xE5E84, 0x8
	.4byte DestroyNestedGameStateScene
	.4byte CreateScriptTransitionResult

	.global vtable_unk_080E5E94
vtable_unk_080E5E94:
	.incbin "baserom.gba", 0xE5E94, 0x8
	.4byte DestroyNestedSceneWithContextFactory
	.4byte CreateNestedSceneWithContext

	.global vtable_unk_080E5EA4
vtable_unk_080E5EA4:
	.incbin "baserom.gba", 0xE5EA4, 0x8
	.4byte DestroyMenuSceneFactory080E5EA4
	.4byte CreateMenuScene080E5EA4

	.global vtable_unk_080E5EB4
vtable_unk_080E5EB4:
	.incbin "baserom.gba", 0xE5EB4, 0x8
	.4byte DestroyFarmReportSceneFactory
	.4byte CreateFarmReportScene

	.global vtable_unk_080E5EC4
vtable_unk_080E5EC4: @ game object
	.word 0, 0
	.word GameStateMapScene_Destroy @ 08
	.word GameStateMapScene_Update @ 0C
	.word GameStateMapScene_Draw @ 10
	.word GameStateGetMapViewId
	.word GameStateGetCameraX
	.word GameStateGetCameraY
	.word GameStateSetCameraCenter
	.word GameStatePanCamera @ 20
	.word GameStateIsCameraIdle
	.word GameStateGetMapWidthPixels
	.word GameStateGetMapHeightPixels
	.word GameStateGetMapTerrain @ 34
	.word GameStateRespawnActor
	.word GameStateRemoveEntitySlot
	.word GameStateGetEntitySlot
	.word GameStateGetConstEntitySlot
	.word GameStateCallback_0801B5C0
	.word GameStateClearSpriteCacheEntry
	.word GameStateGetCachedSpriteSlot
	.word GameStateCallback_0801B9E8
	.word GameStateGetMapEffect
	.word GameStateGetSpriteArchive2
	.word GameStateGetSpriteArchive3
	.word GameStateGetSpriteArchive1
	.word GameStateGetSpriteArchive0
	.word GameStateGetSpriteArchive4
	.word GameStateGetSpriteArchive8
	.word GameStateGetSpriteArchive9
	.word GameStateGetSpriteArchive10
	.word GameStateGetSpriteArchive11
	.word GameStateStartMapViewTimer
	.word GameStateApplyRow15TilePatchVariant1
	.word GameStateApplyRow15TilePatchVariant2
	.word GameStateApplyRow3TilePatchVariant1
	.word GameStateApplyRow3TilePatchVariant2
	.word GameStateApplyRow2TilePatchVariant1
	.word GameStateApplyRow2TilePatchVariant2
	.word GameStateApplyMapTilePatchAtIndex
	.word GameStateApplyMapTilePatchInColumn
	.word GameStateRemoveRecordPlayerAlbum
	.word GameStateSetRecordPlayerAlbum
	.word GameStateApplyMapTilePatchWithAlternateRow
	.word GameMap_IsInteriorOrForced
	.word GameStateTransitionMap
	.word GameStateRefreshMapDaylight
	.word GameStateAdvanceClockToTime
	.word GameStateHoeFarmPlot
	.word GameStateCallback_0801CA1C
	.word GameStateCallback_0801C49C
	.word GameStateCallback_0801CAD8
	.word GameStateCallback_0801CEFC
	.word GameStateCallback_0801D23C
	.word GameStateCallback_0801D3FC
	.word GameStateCallback_0801D4E0
	.word GameStateCallback_0801D5BC
	.word GameStateCallback_0801D7B0
	.word GameStateCheckFarmPlotPlacement
	.word GameStateCallback_0801CBB0
	.word GameStateCallback_0801CFB8
	.word GameStateNoOpMapAction
	.word GameStateCallback_0801C3E0
	.word GameStateApplyMapTilePatchAtRow20
	.word GameStateApplyMapTilePatchAtRow23
	.word GameStateQueueMapEvent1D
	.word GameStateClearNearestEligibleFarmPlot
	.word GameStateSetMapTileVariant
	.word GameStateClearMapTileVariant
	.word GameStateSettleShippingBin
	.word GameStateStartMapInteraction
	.word GameStateClearMapInteraction
	.word GameStateIsWinterOrSpecialOutdoorTile
	.word GameStateEnableEntities
	.word GameStateDisableEntities
	.word GameStateLookupEntitySlot
	.word GameStateLookupConstEntitySlot
	.word GameStateCallback_0801B498
	.word GameStateCallback_0801E084
	.word GameStateRequestDayUpdate
	.word GameStateQueueScriptEvent
	.word GameStateGetPlayerData
	.word GameStateCallback_0801D9BC
	.word GameStateGetAudioList
	.word GameStateCallback_0801F518
	.word GameStateSetVaseArticle
	.word GameStateDisplayDroppedItem
	.word GameStateShipProduct
	.word GameStateCallback_0801C550
	.word GameStateCallback_0801C69C

	.global vtable_unk_080E602C
vtable_unk_080E602C:
	.incbin "baserom.gba", 0xE602C, 0x8
	.4byte DestroyMapSpriteResourceFromRenderInterface

	.global vtable_unk_080E6038
vtable_unk_080E6038:
	.incbin "baserom.gba", 0xE6038, 0x8
	.4byte DestroyMapSpriteResourceBase
	.incbin "baserom.gba", 0xE6044, 0x15C

	.global vtable_unk_080E61A0
vtable_unk_080E61A0:
	.incbin "baserom.gba", 0xE61A0, 0x8
	.4byte DestroyAlternateMapSpriteResourceBase
	.incbin "baserom.gba", 0xE61AC, 0xA4

	.section .rodata.080E6284

	.global vtable_unk_080E6284
vtable_unk_080E6284:
	.incbin "baserom.gba", 0xE6284, 0x8C

	.global vtable_unk_080E6310
vtable_unk_080E6310:
	.incbin "baserom.gba", 0xE6310, 0x8C

	.global vtable_unk_080E639C
vtable_unk_080E639C:
	.incbin "baserom.gba", 0xE639C, 0x8C

	.global vtable_unk_080E6428
vtable_unk_080E6428:
	.incbin "baserom.gba", 0xE6428, 0x8C

	.global vtable_unk_080E64B4
vtable_unk_080E64B4:
	.incbin "baserom.gba", 0xE64B4, 0x8
	.4byte DestroyTwoLayerReactionSprite
	.incbin "baserom.gba", 0xE64C0, 0x8

	.global vtable_unk_080E64C8
vtable_unk_080E64C8:
	.incbin "baserom.gba", 0xE64C8, 0x8C

	.global __vt_15Entity_080E6554
__vt_15Entity_080E6554:
	.incbin "baserom.gba", 0xE6554, 0x8
	.4byte DestroyBaseNpcGraphicsOwner
	.incbin "baserom.gba", 0xE6560, 0x80

	.global vtable_unk_080E65E0
vtable_unk_080E65E0:
	.incbin "baserom.gba", 0xE65E0, 0x8
	.4byte DestroyReactionSpriteBase
	.incbin "baserom.gba", 0xE65EC, 0x8

	.global vtable_unk_080E65F4
vtable_unk_080E65F4:
	.incbin "baserom.gba", 0xE65F4, 0x8
	.4byte DestroyItemDisplayNpcGraphicsOwner
	.incbin "baserom.gba", 0xE6600, 0x3C
	.4byte BeginItemDisplayThrow
	.incbin "baserom.gba", 0xE6640, 0x4

	.global vtable_unk_080E6644
vtable_unk_080E6644:
	.incbin "baserom.gba", 0xE6644, 0x8
	.4byte DestroyLayeredReactionSprite
	.incbin "baserom.gba", 0xE6650, 0x4
	.4byte DrawItemDisplayGraphics

	.global vtable_unk_080E6658
vtable_unk_080E6658:
	.incbin "baserom.gba", 0xE6658, 0xB0

	.global vtable_unk_080E6708
vtable_unk_080E6708:
	.incbin "baserom.gba", 0xE6708, 0x8
	.4byte DestroyReactionSpriteWithAttachedLayers
	.4byte TickFarmerEffectGraphics
	.incbin "baserom.gba", 0xE6718, 0x4

	.global vtable_unk_080E671C
vtable_unk_080E671C:
	.incbin "baserom.gba", 0xE671C, 0x8
	.4byte DestroyFarmerEffectNpcGraphicsOwner
	.incbin "baserom.gba", 0xE6728, 0x44

	.global vtable_unk_080E676C
vtable_unk_080E676C:
	.incbin "baserom.gba", 0xE676C, 0x8
	.4byte DestroyAlternateFarmerEffectNpcGraphicsOwner
	.incbin "baserom.gba", 0xE6778, 0xA4

	.global vtable_unk_080E681C
vtable_unk_080E681C:
	.incbin "baserom.gba", 0xE681C, 0x8
	.4byte DestroyMapSpriteResourceFromEffectInterface

	.global vtable_unk_080E6828
vtable_unk_080E6828:
	.incbin "baserom.gba", 0xE6828, 0x3C

	.global vtable_unk_080E6864
vtable_unk_080E6864:
	.incbin "baserom.gba", 0xE6864, 0x8
	.4byte DestroyTwoLayerReactionSpriteWithTileCopy
	.incbin "baserom.gba", 0xE6870, 0x8

	.global __vt_12AActorEntity
__vt_12AActorEntity:
	.incbin "baserom.gba", 0xE6878, 0x8
	.4byte DestroyTileCopyNpcGraphicsOwner
	.incbin "baserom.gba", 0xE6884, 0x30

	.global vtable_unk_080E68B4
vtable_unk_080E68B4:
	.incbin "baserom.gba", 0xE68B4, 0x8
	.4byte DestroyAlternateTwoLayerReactionSprite
	.incbin "baserom.gba", 0xE68C0, 0x8

	.global vtable_unk_080E68C8
vtable_unk_080E68C8:
	.incbin "baserom.gba", 0xE68C8, 0x3C

	.global vtable_unk_080E6904
vtable_unk_080E6904:
	.incbin "baserom.gba", 0xE6904, 0x8
	.4byte DestroyThreeLayerReactionSprite
	.incbin "baserom.gba", 0xE6910, 0x8

	.global vtable_unk_080E6918
vtable_unk_080E6918:
	.incbin "baserom.gba", 0xE6918, 0x8
	.4byte DestroyScheduledNpcFromBase
	.incbin "baserom.gba", 0xE6924, 0x34

	.global vtable_unk_080E6958
vtable_unk_080E6958:
	.incbin "baserom.gba", 0xE6958, 0x8
	.4byte DestroyAlternateScheduledNpcFromBase
	.incbin "baserom.gba", 0xE6964, 0x34

	.global vtable_unk_080E6998
vtable_unk_080E6998:
	.incbin "baserom.gba", 0xE6998, 0x8
	.4byte DestroyUnscheduledNpcThree
	.incbin "baserom.gba", 0xE69A4, 0x34

	.global vtable_unk_080E69D8
vtable_unk_080E69D8:
	.incbin "baserom.gba", 0xE69D8, 0x8
	.4byte DestroyUnscheduledNpcTwo
	.incbin "baserom.gba", 0xE69E4, 0x34

	.global vtable_unk_080E6A18
vtable_unk_080E6A18:
	.incbin "baserom.gba", 0xE6A18, 0x8
	.4byte DestroyUnscheduledNpcOne
	.incbin "baserom.gba", 0xE6A24, 0x34

	.global vtable_unk_080E6A58
vtable_unk_080E6A58:
	.incbin "baserom.gba", 0xE6A58, 0x8
	.4byte DestroyScheduledNpc30
	.incbin "baserom.gba", 0xE6A64, 0x34

	.global vtable_unk_080E6A98
vtable_unk_080E6A98:
	.incbin "baserom.gba", 0xE6A98, 0x8
	.4byte DestroyScheduledNpc29
	.incbin "baserom.gba", 0xE6AA4, 0x34

	.global vtable_unk_080E6AD8
vtable_unk_080E6AD8:
	.incbin "baserom.gba", 0xE6AD8, 0x8
	.4byte DestroyCarpenterNpc
	.incbin "baserom.gba", 0xE6AE4, 0x34

	.global vtable_unk_080E6B18
vtable_unk_080E6B18:
	.incbin "baserom.gba", 0xE6B18, 0x8
	.4byte DestroyScheduledNpc27
	.incbin "baserom.gba", 0xE6B24, 0x34

	.global vtable_unk_080E6B58
vtable_unk_080E6B58:
	.incbin "baserom.gba", 0xE6B58, 0x8
	.4byte DestroyScheduledNpc26
	.incbin "baserom.gba", 0xE6B64, 0x34

	.global vtable_unk_080E6B98
vtable_unk_080E6B98:
	.incbin "baserom.gba", 0xE6B98, 0x8
	.4byte DestroyScheduledNpc25
	.incbin "baserom.gba", 0xE6BA4, 0x34

	.global vtable_unk_080E6BD8
vtable_unk_080E6BD8:
	.incbin "baserom.gba", 0xE6BD8, 0x8
	.4byte DestroyScheduledNpc24
	.incbin "baserom.gba", 0xE6BE4, 0x34

	.global vtable_unk_080E6C18
vtable_unk_080E6C18:
	.incbin "baserom.gba", 0xE6C18, 0x8
	.4byte DestroyScheduledNpc23
	.incbin "baserom.gba", 0xE6C24, 0x34

	.global vtable_unk_080E6C58
vtable_unk_080E6C58:
	.incbin "baserom.gba", 0xE6C58, 0x8
	.4byte DestroyScheduledNpc22
	.incbin "baserom.gba", 0xE6C64, 0x34

	.global vtable_unk_080E6C98
vtable_unk_080E6C98:
	.incbin "baserom.gba", 0xE6C98, 0x8
	.4byte DestroyScheduledNpc21
	.incbin "baserom.gba", 0xE6CA4, 0x34

	.global vtable_unk_080E6CD8
vtable_unk_080E6CD8:
	.incbin "baserom.gba", 0xE6CD8, 0x8
	.4byte DestroyScheduledNpc20
	.incbin "baserom.gba", 0xE6CE4, 0x34

	.global vtable_unk_080E6D18
vtable_unk_080E6D18:
	.incbin "baserom.gba", 0xE6D18, 0x8
	.4byte DestroyScheduledNpc19
	.incbin "baserom.gba", 0xE6D24, 0x34

	.global vtable_unk_080E6D58
vtable_unk_080E6D58:
	.incbin "baserom.gba", 0xE6D58, 0x8
	.4byte DestroyScheduledNpc18
	.incbin "baserom.gba", 0xE6D64, 0x34

	.global vtable_unk_080E6D98
vtable_unk_080E6D98:
	.incbin "baserom.gba", 0xE6D98, 0x8
	.4byte DestroyScheduledNpc17
	.incbin "baserom.gba", 0xE6DA4, 0x34

	.global vtable_unk_080E6DD8
vtable_unk_080E6DD8:
	.incbin "baserom.gba", 0xE6DD8, 0x8
	.4byte DestroyScheduledNpc16
	.incbin "baserom.gba", 0xE6DE4, 0x34

	.global vtable_unk_080E6E18
vtable_unk_080E6E18:
	.incbin "baserom.gba", 0xE6E18, 0x8
	.4byte DestroyScheduledNpc15
	.incbin "baserom.gba", 0xE6E24, 0x34

	.global vtable_unk_080E6E58
vtable_unk_080E6E58:
	.incbin "baserom.gba", 0xE6E58, 0x8
	.4byte DestroyScheduledNpc14
	.incbin "baserom.gba", 0xE6E64, 0x34

	.global vtable_unk_080E6E98
vtable_unk_080E6E98:
	.incbin "baserom.gba", 0xE6E98, 0x8
	.4byte DestroyScheduledNpc13
	.incbin "baserom.gba", 0xE6EA4, 0x34

	.global vtable_unk_080E6ED8
vtable_unk_080E6ED8:
	.incbin "baserom.gba", 0xE6ED8, 0x8
	.4byte DestroyScheduledNpc12
	.incbin "baserom.gba", 0xE6EE4, 0x34

	.global vtable_unk_080E6F18
vtable_unk_080E6F18:
	.incbin "baserom.gba", 0xE6F18, 0x8
	.4byte DestroyScheduledNpc11
	.incbin "baserom.gba", 0xE6F24, 0x34

	.global vtable_unk_080E6F58
vtable_unk_080E6F58:
	.incbin "baserom.gba", 0xE6F58, 0x8
	.4byte DestroyScheduledNpc10
	.incbin "baserom.gba", 0xE6F64, 0x34

	.global vtable_unk_080E6F98
vtable_unk_080E6F98:
	.incbin "baserom.gba", 0xE6F98, 0x8
	.4byte DestroyScheduledNpc09
	.incbin "baserom.gba", 0xE6FA4, 0x34

	.global vtable_unk_080E6FD8
vtable_unk_080E6FD8:
	.incbin "baserom.gba", 0xE6FD8, 0x8
	.4byte DestroyScheduledNpc08
	.incbin "baserom.gba", 0xE6FE4, 0x34

	.global vtable_unk_080E7018
vtable_unk_080E7018:
	.incbin "baserom.gba", 0xE7018, 0x8
	.4byte DestroyScheduledNpc07
	.incbin "baserom.gba", 0xE7024, 0x34

	.global vtable_unk_080E7058
vtable_unk_080E7058:
	.incbin "baserom.gba", 0xE7058, 0x8
	.4byte DestroyScheduledNpc06
	.incbin "baserom.gba", 0xE7064, 0x34

	.global vtable_unk_080E7098
vtable_unk_080E7098:
	.incbin "baserom.gba", 0xE7098, 0x8
	.4byte DestroyScheduledNpc05
	.incbin "baserom.gba", 0xE70A4, 0x34

	.global vtable_unk_080E70D8
vtable_unk_080E70D8:
	.incbin "baserom.gba", 0xE70D8, 0x8
	.4byte DestroyScheduledNpc04
	.incbin "baserom.gba", 0xE70E4, 0x34

	.global vtable_unk_080E7118
vtable_unk_080E7118:
	.incbin "baserom.gba", 0xE7118, 0x8
	.4byte DestroyScheduledNpc03
	.incbin "baserom.gba", 0xE7124, 0x34

	.global vtable_unk_080E7158
vtable_unk_080E7158:
	.incbin "baserom.gba", 0xE7158, 0x8
	.4byte DestroyScheduledNpc02
	.incbin "baserom.gba", 0xE7164, 0x34

	.global vtable_unk_080E7198
vtable_unk_080E7198:
	.incbin "baserom.gba", 0xE7198, 0x8
	.4byte DestroyScheduledNpc01
	.incbin "baserom.gba", 0xE71A4, 0x34

	.global __vt_10ANpcEntity
__vt_10ANpcEntity:
	.incbin "baserom.gba", 0xE71D8, 0x40

	.global vtable_unk_080E7218
vtable_unk_080E7218:
	.incbin "baserom.gba", 0xE7218, 0x8
	.4byte DestroyMovingNpcVariantSix
	.incbin "baserom.gba", 0xE7224, 0x38

	.global vtable_unk_080E725C
vtable_unk_080E725C:
	.incbin "baserom.gba", 0xE725C, 0x8
	.4byte DestroyMovingNpcVariantSeven
	.incbin "baserom.gba", 0xE7268, 0x38

	.global vtable_unk_080E72A0
vtable_unk_080E72A0:
	.incbin "baserom.gba", 0xE72A0, 0x8
	.4byte DestroyDirectedMovingNpcOne
	.incbin "baserom.gba", 0xE72AC, 0x38

	.global vtable_unk_080E72E4
vtable_unk_080E72E4:
	.incbin "baserom.gba", 0xE72E4, 0x8
	.4byte DestroyDirectedMovingNpcTwo
	.incbin "baserom.gba", 0xE72F0, 0x38

	.global vtable_unk_080E7328
vtable_unk_080E7328:
	.incbin "baserom.gba", 0xE7328, 0x44

	.global vtable_unk_080E736C
vtable_unk_080E736C:
	.incbin "baserom.gba", 0xE736C, 0x8
	.4byte DestroyNpcSpriteResourceCollections
	.incbin "baserom.gba", 0xE7378, 0x8

	.global vtable_unk_080E7380
vtable_unk_080E7380:
	.incbin "baserom.gba", 0xE7380, 0x8
	.4byte DestroyNpcTransitionEntity
	.incbin "baserom.gba", 0xE738C, 0x28

	.global vtable_unk_080E73B4
vtable_unk_080E73B4:
	.incbin "baserom.gba", 0xE73B4, 0x34

	.global vtable_unk_080E73E8
vtable_unk_080E73E8:
	.incbin "baserom.gba", 0xE73E8, 0x8
	.4byte DestroyNpcTransitionEffectSprite
	.incbin "baserom.gba", 0xE73F4, 0x8

	.global vtable_unk_080E73FC
vtable_unk_080E73FC:
	.incbin "baserom.gba", 0xE73FC, 0x34

	.global vtable_unk_080E7430
vtable_unk_080E7430:
	.incbin "baserom.gba", 0xE7430, 0x8
	.4byte DestroyNpcReactionTimerSprite
	.incbin "baserom.gba", 0xE743C, 0x8

	.global vtable_unk_080E7444
vtable_unk_080E7444:
	.incbin "baserom.gba", 0xE7444, 0x8
	.4byte DestroyNpcReactionEntity
	.incbin "baserom.gba", 0xE7450, 0x28

	.global vtable_unk_080E7478
vtable_unk_080E7478:
	.incbin "baserom.gba", 0xE7478, 0x8
	.4byte DestroyNpcReactionEffectSprite
	.incbin "baserom.gba", 0xE7484, 0x8

	.global vtable_unk_080E748C
vtable_unk_080E748C:
	.incbin "baserom.gba", 0xE748C, 0x10

	.global vtable_unk_080E749C
vtable_unk_080E749C:
	.incbin "baserom.gba", 0xE749C, 0x10

	.global vtable_unk_080E74AC
vtable_unk_080E74AC:
	.incbin "baserom.gba", 0xE74AC, 0x10

	.global vtable_unk_080E74BC
vtable_unk_080E74BC:
	.incbin "baserom.gba", 0xE74BC, 0x10

	.global vtable_unk_080E74CC
vtable_unk_080E74CC:
	.incbin "baserom.gba", 0xE74CC, 0x10

	.global vtable_unk_080E74DC
vtable_unk_080E74DC:
	.incbin "baserom.gba", 0xE74DC, 0x8C

	.global vtable_unk_080E7568
vtable_unk_080E7568:
	.incbin "baserom.gba", 0xE7568, 0x8
	.4byte DestroyNpcSpriteLayerController
	.incbin "baserom.gba", 0xE7574, 0x8
	.4byte ClearNpcReactionEffect
	.incbin "baserom.gba", 0xE7580, 0x1C

	.global vtable_unk_080E759C
vtable_unk_080E759C:
	.incbin "baserom.gba", 0xE759C, 0x8
	.4byte DestroyPairedActivitySprite
	.4byte UpdatePairedActivityAnimation
	.4byte DrawPairedActivitySprite
	.4byte SaveActivitySpriteVariant12

	.global vtable_unk_080E75B4
vtable_unk_080E75B4:
	.incbin "baserom.gba", 0xE75B4, 0x8
	.4byte DestroyWalkingActivitySpriteVariant11
	.4byte UpdateSingingActivitySpriteVariant11
	.4byte DrawWalkingActivitySpriteVariant11
	.4byte SaveActivitySpriteVariant11

	.global vtable_unk_080E75CC
vtable_unk_080E75CC:
	.incbin "baserom.gba", 0xE75CC, 0x8
	.4byte DestroyWalkingActivitySpriteVariant10
	.4byte UpdateActivitySpriteWanderingVariant10
	.4byte DrawWalkingActivitySpriteVariant10
	.4byte SaveActivitySpriteVariant10

	.global vtable_unk_080E75E4
vtable_unk_080E75E4:
	.incbin "baserom.gba", 0xE75E4, 0x8
	.4byte DestroyWalkingActivitySpriteVariant9
	.incbin "baserom.gba", 0xE75F0, 0x4
	.4byte DrawWalkingActivitySpriteVariant9
	.4byte SaveActivitySpriteVariant9

	.global vtable_unk_080E75FC
vtable_unk_080E75FC:
	.incbin "baserom.gba", 0xE75FC, 0x8
	.4byte DestroyWalkingActivitySpriteVariant8
	.4byte UpdateActivitySpriteWanderingVariant8
	.4byte DrawWalkingActivitySpriteVariant8
	.4byte SaveActivitySpriteVariant8

	.global vtable_unk_080E7614
vtable_unk_080E7614:
	.incbin "baserom.gba", 0xE7614, 0x8
	.4byte DestroyWalkingActivitySpriteVariant7
	.4byte UpdateActivitySpriteWanderingVariant7
	.4byte DrawWalkingActivitySpriteVariant7
	.4byte SaveActivitySpriteVariant7

	.global vtable_unk_080E762C
vtable_unk_080E762C:
	.incbin "baserom.gba", 0xE762C, 0x8
	.4byte DestroyRandomizedActivitySprite
	.incbin "baserom.gba", 0xE7638, 0x4
	.4byte DrawActivitySpriteVariant6
	.4byte SaveActivitySpriteVariant6

	.global vtable_unk_080E7644
vtable_unk_080E7644:
	.incbin "baserom.gba", 0xE7644, 0x8
	.4byte DestroyTimedActivitySprite
	.incbin "baserom.gba", 0xE7650, 0x4
	.4byte DrawWalkingActivitySpriteVariant5
	.4byte SaveActivitySpriteVariant5

	.global vtable_unk_080E765C
vtable_unk_080E765C:
	.incbin "baserom.gba", 0xE765C, 0x8
	.4byte DestroyWalkingActivitySpriteVariant4
	.4byte UpdateActivitySpriteWanderingVariant4
	.4byte DrawTimedActivitySprite
	.4byte SaveActivitySpriteVariant4

	.global vtable_unk_080E7674
vtable_unk_080E7674:
	.incbin "baserom.gba", 0xE7674, 0x8
	.4byte DestroyWalkingActivitySpriteVariant3
	.4byte UpdateActivitySpriteWanderingVariant3
	.4byte DrawWalkingActivitySpriteVariant4
	.4byte SaveActivitySpriteVariant3

	.global vtable_unk_080E768C
vtable_unk_080E768C:
	.incbin "baserom.gba", 0xE768C, 0x8
	.4byte DestroyWalkingActivitySpriteVariant2
	.4byte UpdateActivitySpriteWanderingVariant2
	.4byte DrawWalkingActivitySpriteVariant3
	.4byte SaveActivitySpriteVariant2

	.global vtable_unk_080E76A4
vtable_unk_080E76A4:
	.incbin "baserom.gba", 0xE76A4, 0x8
	.4byte DestroyWalkingActivitySpriteVariant1
	.4byte UpdateActivitySpriteWanderingVariant1
	.4byte DrawWalkingActivitySpriteVariant1
	.4byte SaveActivitySpriteVariant1

	.global vtable_unk_080E76BC
vtable_unk_080E76BC:
	.incbin "baserom.gba", 0xE76BC, 0x18

	.global vtable_unk_080E76D4
vtable_unk_080E76D4:
	.incbin "baserom.gba", 0xE76D4, 0x8
	.4byte DestroyScriptSpriteLayers
	.4byte UpdateAllScriptSpriteLayers
	.4byte DispatchScriptSpriteLayerUpdates

	.global gGameScriptTextVariablesVTable
gGameScriptTextVariablesVTable:
	.4byte 0, 0
	.4byte DestroyGameScriptTextVariables
	.4byte ResolveGameScriptTextVariable

	.global vtable_unk_080E76F8
vtable_unk_080E76F8:
	.incbin "baserom.gba", 0xE76F8, 0x8
	.4byte DestroyScriptValueSubstitutionsBase
	.4byte ClearScriptTextValue

	.global vtable_unk_080E7708
vtable_unk_080E7708:
	.incbin "baserom.gba", 0xE7708, 0x8
	.4byte DestroyScriptSceneFromPrimaryInterface

	.global vtable_unk_080E7714
vtable_unk_080E7714:
	.incbin "baserom.gba", 0xE7714, 0x8
	.4byte DestroyScriptSceneFromSecondaryInterface
	.incbin "baserom.gba", 0xE7720, 0x8

	.global vtable_unk_080E7728
vtable_unk_080E7728:
	.incbin "baserom.gba", 0xE7728, 0x8
	.4byte DestroyScriptSceneBase
	.incbin "baserom.gba", 0xE7734, 0x4

	.global vtable_unk_080E7738
vtable_unk_080E7738:
	.incbin "baserom.gba", 0xE7738, 0x8
	.4byte DestroySceneWithHardware
	.incbin "baserom.gba", 0xE7744, 0x4

	.global gScriptSceneFactoryVTable
gScriptSceneFactoryVTable:
	.4byte 0, 0
	.4byte DestroyScriptSceneFactory
	.4byte CreateScriptScene

	.global gDialogWindowTilemapTaskVtable
gDialogWindowTilemapTaskVtable:
	.4byte 0, 0
	.4byte RunDialogWindowTilemapTask
	.4byte DestroyDialogWindowTilemapTask

	.global vtable_unk_080E7768
vtable_unk_080E7768:
	.incbin "baserom.gba", 0xE7768, 0x8
	.4byte UploadTilesWithOptionalInterleaving
	.4byte DestroyDialogFrameGraphicsTask

	.global vtable_unk_080E7778
vtable_unk_080E7778:
	.incbin "baserom.gba", 0xE7778, 0x2C

	.global gPauseMenuWindowVtable
gPauseMenuWindowVtable:
	.4byte 0, 0
	.4byte DestroyPauseMenuWindow
	.4byte OpenPauseMenuWindow
	.4byte OpenPauseMenuWindowImmediately
	.4byte func_0803BED4
	.4byte func_0803BEE0
	.4byte func_0803BEEC
	.4byte func_0803BEF4
	.4byte func_0803BEFC
	.4byte func_0803BF08

	.global vtable_unk_080E77D0
vtable_unk_080E77D0:
	.incbin "baserom.gba", 0xE77D0, 0x8
	.4byte RunClockUploadTask
	.4byte DestroyClockUploadTask

	.global gClockHudVTable
gClockHudVTable:
	.incbin "baserom.gba", 0xE77E0, 0x30

	.section .rodata.080E7824

	.global __vt_12ScriptEngine
__vt_12ScriptEngine:
	.word 0, 0
	.4byte DestroyScriptEngine @ ScriptEngine::~ScriptEngine
	.4byte method_0803EFD8__13AScriptEngine
	.4byte func_0803F8DC @ ScriptEngine::OnCall

	.global vtable_unk_080E7838
vtable_unk_080E7838:
	.incbin "baserom.gba", 0xE7838, 0x10

	.global vtable_unk_080E7848
vtable_unk_080E7848:
	.incbin "baserom.gba", 0xE7848, 0x10

	.global vtable_unk_080E7858
vtable_unk_080E7858:
	.incbin "baserom.gba", 0xE7858, 0x10

	.global vtable_unk_080E7868
vtable_unk_080E7868:
	.incbin "baserom.gba", 0xE7868, 0x10

	.global vtable_unk_080E7878
vtable_unk_080E7878:
	.incbin "baserom.gba", 0xE7878, 0xC
	.4byte DestroyMessageWindowGraphicsTask

	.global vtable_unk_080E7888
vtable_unk_080E7888:
	.incbin "baserom.gba", 0xE7888, 0x8
	.4byte UploadDirtyMessageCursorTiles
	.4byte DestroySpriteTileUploadTask

	.global vtable_unk_080E7898
vtable_unk_080E7898:
	.incbin "baserom.gba", 0xE7898, 0x8
	.4byte RunCpuDmaCommandArrayTask
	.4byte DestroyCpuDmaQueueTask

	.global vtable_unk_080E78A8
vtable_unk_080E78A8:
	.incbin "baserom.gba", 0xE78A8, 0x8
	.4byte DestroyMessageWindowPrintContext
	.incbin "baserom.gba", 0xE78B4, 0xC

	.global vtable_unk_080E78C0
vtable_unk_080E78C0:
	.incbin "baserom.gba", 0xE78C0, 0x8
	.4byte DestroyMessageCursorTiles
	.incbin "baserom.gba", 0xE78CC, 0x14

	.global vtable_unk_080E78E0
vtable_unk_080E78E0:
	.incbin "baserom.gba", 0xE78E0, 0xC
	.4byte DestroyMessageTileCopyTask

	.global vtable_unk_080E78F0
vtable_unk_080E78F0:
	.incbin "baserom.gba", 0xE78F0, 0x8
	.4byte DestroyMessageChoicePrintContext
	.4byte MessageChoicePrintContext_NoPrimaryResult
	.4byte MessageChoicePrintContext_NoSecondaryResult
	.4byte MessageChoicePrintContext_AlwaysReady

	.global vtable_unk_080E7908
vtable_unk_080E7908:
	.incbin "baserom.gba", 0xE7908, 0x8
	.4byte DestroyBaseMessagePrintContext
	.incbin "baserom.gba", 0xE7914, 0x4
	.4byte MessagePrintContext_IgnoreThirdEvent
	.4byte MessagePrintContext_IgnoreSecondEvent
	.4byte MessagePrintContext_IgnoreFirstEvent
	.4byte MessagePrintContext_NoResult

	.global vtable_unk_080E7928
vtable_unk_080E7928:
	.incbin "baserom.gba", 0xE7928, 0x8
	.4byte DestroyPortraitPrintContext

	.global vtable_unk_080E7934
vtable_unk_080E7934:
	.incbin "baserom.gba", 0xE7934, 0x10

	.global vtable_unk_080E7944
vtable_unk_080E7944:
	.incbin "baserom.gba", 0xE7944, 0x8
	.4byte DestroyFrisbeeDialogue

	.global vtable_unk_080E7950
vtable_unk_080E7950:
	.incbin "baserom.gba", 0xE7950, 0x8
	.4byte DestroyArticleNameSubstitutions
	.4byte BuildMessageArticleSubstitution

	.global vtable_unk_080E7960
vtable_unk_080E7960:
	.incbin "baserom.gba", 0xE7960, 0x10

	.global vtable_unk_080E7970
vtable_unk_080E7970:
	.incbin "baserom.gba", 0xE7970, 0x8
	.4byte DestroyHorseRaceDialogue

	.global vtable_unk_080E797C
vtable_unk_080E797C:
	.incbin "baserom.gba", 0xE797C, 0x8
	.4byte DestroyHorseRaceTextSubstitutions
	.incbin "baserom.gba", 0xE7988, 0x4

	.global gHorseRaceSceneVTable
gHorseRaceSceneVTable:
	.4byte 0, 0
	.4byte DestroyHorseRaceScene
	.4byte RunHorseRaceScene

	.global vtable_unk_080E799C
vtable_unk_080E799C:
	.incbin "baserom.gba", 0xE799C, 0x8
	.4byte DestroyChildhoodMemoryResourceScene

	.global gMedalExchangeTextSubstitutionsVTable
gMedalExchangeTextSubstitutionsVTable:
	.4byte 0, 0
	.4byte DestroyMedalExchangeTextSubstitutions
	.4byte ResolveMedalExchangePrizeName

	.global gMedalExchangeSceneVTable
gMedalExchangeSceneVTable:
	.incbin "baserom.gba", 0xE79B8, 0x10

	.global gSpriteAnimationDataVTable
gSpriteAnimationDataVTable:
	.4byte 0, 0
	.4byte DestroySpriteAnimationData
	.4byte GetSpriteAnimationDataClip
	.4byte GetSpriteAnimationDataFrame

	.global vtable_unk_080E79DC
vtable_unk_080E79DC:
	.incbin "baserom.gba", 0xE79DC, 0x8
	.4byte DestroyChildhoodMemoryDialogue

	.global gChildhoodMemoryFarmerNameVTable
gChildhoodMemoryFarmerNameVTable:
	.4byte 0, 0
	.4byte DestroyChildhoodMemoryFarmerNameSubstitutions
	.4byte ResolveChildhoodMemoryFarmerName

	.global gChildhoodMemorySceneVTable
gChildhoodMemorySceneVTable:
	.incbin "baserom.gba", 0xE79F8, 0x10

	.global vtable_unk_080E7A08
vtable_unk_080E7A08:
	.incbin "baserom.gba", 0xE7A08, 0x8
	.4byte DestroyToolLevelReportPanel
	.4byte RunToolLevelReportPanel

	.global vtable_unk_080E7A18
vtable_unk_080E7A18:
	.incbin "baserom.gba", 0xE7A18, 0x8
	.4byte DestroyDoubleQueueFarmReportPanel
	.4byte DrawFarmReportSupplementalRows

	.global gHarvestSpriteReportVTable
gHarvestSpriteReportVTable:
	.incbin "baserom.gba", 0xE7A28, 0x8
	.4byte DestroySingleQueueFarmReportPanel
	.4byte DrawHarvestSpriteReportRows

	.global gSheepReportVTable
gSheepReportVTable:
	.4byte 0, 0
	.4byte DestroySheepReport
	.4byte DrawLivestockReport

	.global gCowReportVTable
gCowReportVTable:
	.4byte 0, 0
	.4byte DestroyCowReport
	.4byte DrawLivestockReport

	.global gChickenReportVTable
gChickenReportVTable:
	.4byte 0, 0
	.4byte DestroyChickenReport
	.4byte DrawLivestockReport

	.global gLivestockReportVTable
gLivestockReportVTable:
	.4byte 0, 0
	.4byte DestroyLivestockReport
	.4byte DrawLivestockReport

	.global gFarmOverviewReportVTable
gFarmOverviewReportVTable:
	.4byte 0, 0
	.4byte DestroyFarmOverviewReport
	.4byte DrawFarmOverviewReport

	.global gFarmReportMenuVTable
gFarmReportMenuVTable:
	.incbin "baserom.gba", 0xE7A88, 0x8
	.4byte DestroyFirstIndexedFarmReportPanel
	.incbin "baserom.gba", 0xE7A94, 0x4

	.global vtable_unk_080E7A98
vtable_unk_080E7A98:
	.incbin "baserom.gba", 0xE7A98, 0x10

	.global vtable_unk_080E7AA8
vtable_unk_080E7AA8:
	.incbin "baserom.gba", 0xE7AA8, 0x8
	.4byte DestroyFarmReportSceneResources

	.global vtable_unk_080E7AB4
vtable_unk_080E7AB4:
	.incbin "baserom.gba", 0xE7AB4, 0x10

	.global vtable_unk_080E7AC4
vtable_unk_080E7AC4:
	.incbin "baserom.gba", 0xE7AC4, 0x8
	.4byte DestroyFarmReportWindowResourcePairs

	.global vtable_unk_080E7AD0
vtable_unk_080E7AD0:
	.incbin "baserom.gba", 0xE7AD0, 0x10

	.global vtable_unk_080E7AE0
vtable_unk_080E7AE0:
	.incbin "baserom.gba", 0xE7AE0, 0x8
	.4byte DestroyFarmReportBufferScene

	.global vtable_unk_080E7AEC
vtable_unk_080E7AEC:
	.incbin "baserom.gba", 0xE7AEC, 0x10

	.global vtable_unk_080E7AFC
vtable_unk_080E7AFC:
	.incbin "baserom.gba", 0xE7AFC, 0x8
	.4byte DestroyOtherRecordsReportPanel
	.incbin "baserom.gba", 0xE7B08, 0x4

	.global vtable_unk_080E7B0C
vtable_unk_080E7B0C:
	.incbin "baserom.gba", 0xE7B0C, 0x8
	.4byte DestroyFishingReportPanel
	.incbin "baserom.gba", 0xE7B18, 0x4

	.global vtable_unk_080E7B1C
vtable_unk_080E7B1C:
	.incbin "baserom.gba", 0xE7B1C, 0x8
	.4byte DestroyShippingReportPanel
	.incbin "baserom.gba", 0xE7B28, 0x4

	.global vtable_unk_080E7B2C
vtable_unk_080E7B2C:
	.incbin "baserom.gba", 0xE7B2C, 0x10

	.global vtable_unk_080E7B3C
vtable_unk_080E7B3C:
	.incbin "baserom.gba", 0xE7B3C, 0x8
	.4byte DestroySecondIndexedFarmReportPanel
	.incbin "baserom.gba", 0xE7B48, 0x4

	.global vtable_unk_080E7B4C
vtable_unk_080E7B4C:
	.incbin "baserom.gba", 0xE7B4C, 0x10

	.global vtable_unk_080E7B5C
vtable_unk_080E7B5C:
	.incbin "baserom.gba", 0xE7B5C, 0xC

	.global vtable_unk_080E7B68
vtable_unk_080E7B68:
	.incbin "baserom.gba", 0xE7B68, 0x10

	.global vtable_unk_080E7B78
vtable_unk_080E7B78:
	.incbin "baserom.gba", 0xE7B78, 0x8
	.4byte DestroyFarmReportResourcePanel
	.incbin "baserom.gba", 0xE7B84, 0x4

	.global vtable_unk_080E7B88
vtable_unk_080E7B88:
	.incbin "baserom.gba", 0xE7B88, 0x10

	.global vtable_unk_080E7B98
vtable_unk_080E7B98:
	.incbin "baserom.gba", 0xE7B98, 0x8
	.4byte DestroyFarmReportHardwareContext

	.global vtable_unk_080E7BA4
vtable_unk_080E7BA4:
	.incbin "baserom.gba", 0xE7BA4, 0x10

	.global vtable_unk_080E7BB4
vtable_unk_080E7BB4:
	.incbin "baserom.gba", 0xE7BB4, 0x8
	.4byte DestroyFarmReportClockAndIndexScene

	.global vtable_unk_080E7BC0
vtable_unk_080E7BC0:
	.incbin "baserom.gba", 0xE7BC0, 0x10

	.global vtable_unk_080E7BD0
vtable_unk_080E7BD0:
	.incbin "baserom.gba", 0xE7BD0, 0x8
	.4byte DestroyMenuPanelWithTileResources

	.global vtable_unk_080E7BDC
vtable_unk_080E7BDC:
	.incbin "baserom.gba", 0xE7BDC, 0x10

	.global vtable_unk_080E7BEC
vtable_unk_080E7BEC:
	.incbin "baserom.gba", 0xE7BEC, 0xC

	.global vtable_unk_080E7BF8
vtable_unk_080E7BF8:
	.incbin "baserom.gba", 0xE7BF8, 0x10

	.global vtable_unk_080E7C08
vtable_unk_080E7C08:
	.incbin "baserom.gba", 0xE7C08, 0xC

	.global vtable_unk_080E7C14
vtable_unk_080E7C14:
	.incbin "baserom.gba", 0xE7C14, 0xC

	.global vtable_unk_080E7C20
vtable_unk_080E7C20:
	.incbin "baserom.gba", 0xE7C20, 0x10

	.global vtable_unk_080E7C30
vtable_unk_080E7C30:
	.incbin "baserom.gba", 0xE7C30, 0x10

	.global vtable_unk_080E7C40
vtable_unk_080E7C40:
	.incbin "baserom.gba", 0xE7C40, 0xC

	.global vtable_unk_080E7C4C
vtable_unk_080E7C4C:
	.incbin "baserom.gba", 0xE7C4C, 0x10

	.global vtable_unk_080E7C5C
vtable_unk_080E7C5C:
	.incbin "baserom.gba", 0xE7C5C, 0xC

	.global vtable_unk_080E7C68
vtable_unk_080E7C68:
	.incbin "baserom.gba", 0xE7C68, 0x10

	.global vtable_unk_080E7C78
vtable_unk_080E7C78:
	.incbin "baserom.gba", 0xE7C78, 0xC

	.global vtable_unk_080E7C84
vtable_unk_080E7C84:
	.incbin "baserom.gba", 0xE7C84, 0x10

	.global vtable_unk_080E7C94
vtable_unk_080E7C94:
	.incbin "baserom.gba", 0xE7C94, 0xC

	.global vtable_unk_080E7CA0
vtable_unk_080E7CA0:
	.incbin "baserom.gba", 0xE7CA0, 0x10

	.global vtable_unk_080E7CB0
vtable_unk_080E7CB0:
	.incbin "baserom.gba", 0xE7CB0, 0xC

	.global vtable_unk_080E7CBC
vtable_unk_080E7CBC:
	.incbin "baserom.gba", 0xE7CBC, 0x10

	.global vtable_unk_080E7CCC
vtable_unk_080E7CCC:
	.incbin "baserom.gba", 0xE7CCC, 0xC

	.global vtable_unk_080E7CD8
vtable_unk_080E7CD8:
	.incbin "baserom.gba", 0xE7CD8, 0x10

	.global vtable_unk_080E7CE8
vtable_unk_080E7CE8:
	.incbin "baserom.gba", 0xE7CE8, 0xC

	.global vtable_unk_080E7CF4
vtable_unk_080E7CF4:
	.incbin "baserom.gba", 0xE7CF4, 0x8
	.4byte DestroyMenuSceneFactory080E7CF4
	.4byte CreateMenuScene080E7CF4

	.global vtable_unk_080E7D04
vtable_unk_080E7D04:
	.incbin "baserom.gba", 0xE7D04, 0x10

	.global vtable_unk_080E7D14
vtable_unk_080E7D14:
	.incbin "baserom.gba", 0xE7D14, 0xC

	.global vtable_unk_080E7D20
vtable_unk_080E7D20:
	.incbin "baserom.gba", 0xE7D20, 0x10

	.global vtable_unk_080E7D30
vtable_unk_080E7D30:
	.incbin "baserom.gba", 0xE7D30, 0xC

	.global vtable_unk_080E7D3C
vtable_unk_080E7D3C:
	.incbin "baserom.gba", 0xE7D3C, 0x10

	.global vtable_unk_080E7D4C
vtable_unk_080E7D4C:
	.incbin "baserom.gba", 0xE7D4C, 0xC

	.global vtable_unk_080E7D58
vtable_unk_080E7D58:
	.incbin "baserom.gba", 0xE7D58, 0x10

	.global vtable_unk_080E7D68
vtable_unk_080E7D68:
	.incbin "baserom.gba", 0xE7D68, 0xC

	.global vtable_unk_080E7D74
vtable_unk_080E7D74:
	.incbin "baserom.gba", 0xE7D74, 0x10

	.global vtable_unk_080E7D84
vtable_unk_080E7D84:
	.incbin "baserom.gba", 0xE7D84, 0xC

	.global vtable_unk_080E7D90
vtable_unk_080E7D90:
	.incbin "baserom.gba", 0xE7D90, 0x10

	.global vtable_unk_080E7DA0
vtable_unk_080E7DA0:
	.incbin "baserom.gba", 0xE7DA0, 0xC

	.global vtable_unk_080E7DAC
vtable_unk_080E7DAC:
	.incbin "baserom.gba", 0xE7DAC, 0x10

	.global vtable_unk_080E7DBC
vtable_unk_080E7DBC:
	.incbin "baserom.gba", 0xE7DBC, 0xC

	.global vtable_unk_080E7DC8
vtable_unk_080E7DC8:
	.incbin "baserom.gba", 0xE7DC8, 0x10

	.global vtable_unk_080E7DD8
vtable_unk_080E7DD8:
	.incbin "baserom.gba", 0xE7DD8, 0xC

	.global vtable_unk_080E7DE4
vtable_unk_080E7DE4:
	.incbin "baserom.gba", 0xE7DE4, 0x10

	.global vtable_unk_080E7DF4
vtable_unk_080E7DF4:
	.incbin "baserom.gba", 0xE7DF4, 0x20
	.4byte SetJoybusSceneHandshakeWords
	.4byte UpdateJoybusSceneTransfers
	.4byte StartJoybusSceneTransfers
	.4byte StopJoybusSceneTransfers
	.4byte RequestJoybusSceneHandshakeState
	.4byte QueueJoybusSceneBufferExchange
	.4byte QueueJoybusSceneWordExchange
	.4byte SetBusyJoybusSceneStatus
	.4byte HasAlternateJoybusStatus
	.4byte IsAlternateJoybusStatusCancel
	.4byte IsJoybusStatusOtherThanCancel
	.4byte ReadJoybusSceneHandshakeResult
	.4byte JoybusScene_IsReady
	.4byte JoybusSceneTransferIsReady
	.4byte JoybusSceneHasUnexpectedTransferWord
	.4byte JoybusSceneTransferCanContinue
	.4byte DestroyJoybusSceneFromLinkInterface
	.incbin "baserom.gba", 0xE7E58, 0x8
	.4byte ShowJoybusFirstPrompt
	.4byte WasJoybusSceneCancelPressed
	.incbin "baserom.gba", 0xE7E68, 0xC
	.4byte ShowJoybusSecondPrompt
	.incbin "baserom.gba", 0xE7E78, 0x10
	.4byte ShowJoybusThirdPrompt
	.incbin "baserom.gba", 0xE7E8C, 0x10
	.4byte ShowJoybusTransferPrompt
	.4byte PollJoybusTransferPrompt
	.4byte IgnoreJoybusSceneIdleTick
	.incbin "baserom.gba", 0xE7EA8, 0x8
	.4byte ShowAlternateJoybusFirstPrompt
	.4byte WasAlternateJoybusSceneCancelPressed
	.incbin "baserom.gba", 0xE7EB8, 0xC
	.4byte ShowAlternateJoybusSecondPrompt
	.incbin "baserom.gba", 0xE7EC8, 0x4
	.4byte IgnoreAlternateJoybusSceneTransferTick
	.incbin "baserom.gba", 0xE7ED0, 0x1C
	.4byte ShowAlternateJoybusTransferPrompt
	.4byte PollAlternateJoybusTransferPrompt
	.4byte IgnoreAlternateJoybusSceneIdleTick
	.4byte ReadJoybusSceneHeldKeys
	.4byte ReadJoybusScenePressedKeys

	.global vtable_unk_080E7F00
vtable_unk_080E7F00:
	.incbin "baserom.gba", 0xE7F00, 0xC

	.global vtable_unk_080E7F0C
vtable_unk_080E7F0C:
	.incbin "baserom.gba", 0xE7F0C, 0x20
	.4byte SetJoybusSceneHandshakeWords
	.4byte UpdateJoybusSceneTransfers
	.4byte StartJoybusSceneTransfers
	.4byte StopJoybusSceneTransfers
	.4byte RequestJoybusSceneHandshakeState
	.4byte QueueJoybusSceneBufferExchange
	.4byte QueueJoybusSceneWordExchange
	.4byte SetBusyJoybusSceneStatus
	.4byte HasAlternateJoybusStatus
	.4byte IsAlternateJoybusStatusCancel
	.4byte IsJoybusStatusOtherThanCancel
	.4byte ReadJoybusSceneHandshakeResult
	.4byte JoybusScene_IsReady
	.4byte JoybusSceneTransferIsReady
	.4byte JoybusSceneHasUnexpectedTransferWord
	.4byte JoybusSceneTransferCanContinue
	.4byte DestroyJoybusLink
	.incbin "baserom.gba", 0xE7F70, 0xA8

	.global vtable_unk_080E8018
vtable_unk_080E8018:
	.incbin "baserom.gba", 0xE8018, 0x10

	.global vtable_unk_080E8028
vtable_unk_080E8028:
	.incbin "baserom.gba", 0xE8028, 0x104

	.global vtable_unk_080E812C
vtable_unk_080E812C:
	.incbin "baserom.gba", 0xE812C, 0x104

	.global vtable_unk_080E8230
vtable_unk_080E8230:
	.incbin "baserom.gba", 0xE8230, 0x8
	.4byte DestroyJoybusItemExchangeScene

	.global vtable_unk_080E823C
vtable_unk_080E823C:
	.incbin "baserom.gba", 0xE823C, 0x8
	.4byte DestroyItemEffectTextSubstitutions
	.4byte BuildJoybusItemNameSubstitution

	.global vtable_unk_080E824C
vtable_unk_080E824C:
	.incbin "baserom.gba", 0xE824C, 0x10

	.global vtable_unk_080E825C
vtable_unk_080E825C:
	.incbin "baserom.gba", 0xE825C, 0x8
	.4byte DestroyResourceSelectionScene

	.global vtable_unk_080E8268
vtable_unk_080E8268:
	.incbin "baserom.gba", 0xE8268, 0x8
	.4byte DestroyNpcCalendarTextSubstitutions
	.4byte BuildNpcCalendarTextSubstitution

	.global vtable_unk_080E8278
vtable_unk_080E8278:
	.incbin "baserom.gba", 0xE8278, 0x8
	.4byte DestroySceneWithOwnedSceneAndResource
	.incbin "baserom.gba", 0xE8284, 0x4

	.global vtable_unk_080E8288
vtable_unk_080E8288:
	.incbin "baserom.gba", 0xE8288, 0x10

	.global vtable_unk_080E8298
vtable_unk_080E8298:
	.incbin "baserom.gba", 0xE8298, 0x10

	.global vtable_unk_080E82A8
vtable_unk_080E82A8:
	.incbin "baserom.gba", 0xE82A8, 0x10

	.global vtable_unk_080E82B8
vtable_unk_080E82B8:
	.incbin "baserom.gba", 0xE82B8, 0x8
	.4byte DestroyChickenFestivalScene
	.incbin "baserom.gba", 0xE82C4, 0xC
	.4byte DestroyAnimalNamingScene
	.incbin "baserom.gba", 0xE82D4, 0x4

	.global vtable_unk_080E82D8
vtable_unk_080E82D8:
	.incbin "baserom.gba", 0xE82D8, 0xC

	.global vtable_unk_080E82E4
vtable_unk_080E82E4:
	.incbin "baserom.gba", 0xE82E4, 0x28

	.global vtable_unk_080E830C
vtable_unk_080E830C:
	.incbin "baserom.gba", 0xE830C, 0xC
	.4byte DestroyMapTilemapDmaTask

	.global vtable_unk_080E831C
vtable_unk_080E831C:
	.incbin "baserom.gba", 0xE831C, 0x8
	.4byte DestroyMapBuffersWithTileCache
	.incbin "baserom.gba", 0xE8328, 0x1C

	.global vtable_unk_080E8344
vtable_unk_080E8344:
	.incbin "baserom.gba", 0xE8344, 0x8
	.4byte DestroyMapSceneWithContents
	.incbin "baserom.gba", 0xE8350, 0xB4

	.global vtable_unk_080E8404
vtable_unk_080E8404:
	.incbin "baserom.gba", 0xE8404, 0x8
	.4byte DestroyMapSceneReactionEntity
	.incbin "baserom.gba", 0xE8410, 0x24
	.4byte CreateMapSceneActorGraphics
	.incbin "baserom.gba", 0xE8438, 0x8

	.global vtable_unk_080E8440
vtable_unk_080E8440:
	.incbin "baserom.gba", 0xE8440, 0x8
	.4byte DestroyMapSceneObject
	.incbin "baserom.gba", 0xE844C, 0xB4

	.global vtable_unk_080E8500
vtable_unk_080E8500:
	.incbin "baserom.gba", 0xE8500, 0x8
	.4byte DestroyResourcePack11Scene

	.global vtable_unk_080E850C
vtable_unk_080E850C:
	.incbin "baserom.gba", 0xE850C, 0x10

	.global vtable_unk_080E851C
	.global __vt_20ChickenFestivalScene
__vt_20ChickenFestivalScene:
vtable_unk_080E851C:
	.incbin "baserom.gba", 0xE851C, 0x8
	.4byte DestroyChickenFestivalHardwareScene

	.global vtable_unk_080E8528
vtable_unk_080E8528:
	.incbin "baserom.gba", 0xE8528, 0x10

	.global vtable_unk_080E8538
	.global __vt_21SpriteHarvestingScene
__vt_21SpriteHarvestingScene:
vtable_unk_080E8538:
	.incbin "baserom.gba", 0xE8538, 0x8
	.4byte DestroyResourcePack9Scene

	.global vtable_unk_080E8544
vtable_unk_080E8544:
	.incbin "baserom.gba", 0xE8544, 0x10

	.global vtable_unk_080E8554
vtable_unk_080E8554:
	.incbin "baserom.gba", 0xE8554, 0x8
	.4byte DestroyResourcePack12Scene

	.global vtable_unk_080E8560
vtable_unk_080E8560:
	.incbin "baserom.gba", 0xE8560, 0x10

	.global vtable_unk_080E8570
vtable_unk_080E8570:
	.incbin "baserom.gba", 0xE8570, 0xC

	.global vtable_unk_080E857C
vtable_unk_080E857C:
	.incbin "baserom.gba", 0xE857C, 0x8
	.4byte DestroyMenuIrqRegistration

	.global vtable_unk_080E8588
vtable_unk_080E8588:
	.incbin "baserom.gba", 0xE8588, 0x8
	.4byte DestroyMenuScanlineHandler

	.global vtable_unk_080E8594
vtable_unk_080E8594:
	.incbin "baserom.gba", 0xE8594, 0x8
	.4byte DestroyBaseMenuScanlineHandler

	.global vtable_unk_080E85A0
vtable_unk_080E85A0:
	.incbin "baserom.gba", 0xE85A0, 0x8
	.4byte DestroyTextMenuWithResources

	.global vtable_unk_080E85AC
vtable_unk_080E85AC:
	.incbin "baserom.gba", 0xE85AC, 0x8
	.4byte DestroyPanelTileAndDrawBuffers
	.incbin "baserom.gba", 0xE85B8, 0x4

	.global vtable_unk_080E85BC
vtable_unk_080E85BC:
	.incbin "baserom.gba", 0xE85BC, 0x10

	.global vtable_unk_080E85CC
vtable_unk_080E85CC:
	.incbin "baserom.gba", 0xE85CC, 0x10

	.global vtable_unk_080E85DC
vtable_unk_080E85DC:
	.incbin "baserom.gba", 0xE85DC, 0x8
	.4byte DestroyPagedPanelWithOwnedDrawCommands

	.global vtable_unk_080E85E8
vtable_unk_080E85E8:
	.incbin "baserom.gba", 0xE85E8, 0x8
	.4byte DestroyFarmMapBuffers
	.incbin "baserom.gba", 0xE85F4, 0x1C
