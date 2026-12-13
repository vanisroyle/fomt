#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_0803EE94.s.
//
// func_0803F8DC is the interaction script VM's opcode dispatcher. The
// script object carries a word-sized argument stack: the count lives at
// obj+0x1b4 and the stack base at obj+0x24, with the top element at
// base + count*4 - 4. Each opcode pops its arguments right-to-left,
// invokes the game operations it implements, and query opcodes push
// their result back onto the stack. The transcription is generated from
// the per-opcode operation calls in the original; the deep control-flow
// details of the composite opcodes (the nested sub-dispatch tables) are
// compressed into the documented call sequences.
//
// Opcode families:
//   0-30    actor/VM control flow, position queries, warps
//   31-43   dialogue system (text, choices, prompts)
//   51-60   display fades, random numbers
//   63-99   inventory, tools, rucksack, player actions
//   100-123 scene/actor lifecycle, animals, livestock
//   124-136 NPC relationships (friendship, spoken-to, gifts, LOVE)
//   137-180 scene variants, farmhouse, time, festivals
//   181-199 barn/coop bushels, incubation, harvest sprites
//   200-326 further scene variants and composite operations


EC u32 AddAffection__6Animali(void *, u32, u32, u32);
EC u32 AddAmountOfArticle__8RucksackUiUi(void *, u32, u32, u32);
EC u32 AddAmountOfFood__8RucksackUiUi(void *, u32, u32, u32);
EC u32 AddAmountOfTool__8RucksackUiUi(void *, u32, u32, u32);
EC u32 AddAmountOf__5ShelfUiUi(void *, u32, u32, u32);
EC u32 AddAmountOf__9ToolChestUiUi(void *, u32, u32, u32);
EC u32 AddAmount__9ToolStackUi(void *, u32, u32, u32);
EC u32 AddCarpet__9FarmHouse(void *, u32, u32, u32);
EC u32 AddClock__9FarmHouse(void *, u32, u32, u32);
EC u32 AddFridge__9FarmHouse(void *, u32, u32, u32);
EC u32 AddFriendship__3Npci(void *, u32, u32, u32);
EC u32 AddKitchenFryingPan__9FarmHouse(void *, u32, u32, u32);
EC u32 AddKitchenKnife__9FarmHouse(void *, u32, u32, u32);
EC u32 AddKitchenMixer__9FarmHouse(void *, u32, u32, u32);
EC u32 AddKitchenOven__9FarmHouse(void *, u32, u32, u32);
EC u32 AddKitchenPot__9FarmHouse(void *, u32, u32, u32);
EC u32 AddKitchenSeasoningSet__9FarmHouse(void *, u32, u32, u32);
EC u32 AddKitchenWhisk__9FarmHouse(void *, u32, u32, u32);
EC u32 AddKitchen__9FarmHouse(void *, u32, u32, u32);
EC u32 AddLargeBed__9FarmHouse(void *, u32, u32, u32);
EC u32 AddLove__12Bachelorettei(void *, u32, u32, u32);
EC u32 AddMirror__9FarmHouse(void *, u32, u32, u32);
EC u32 AddShelf__9FarmHouse(void *, u32, u32, u32);
EC u32 AdvanceCursedSickleOrHammerProgress(void *, u32, u32, u32);
EC u32 AdvanceNpcInteractionCount(void *, u32, u32, u32);
EC u32 AttemptBirth__4BarnUi(void *, u32, u32, u32);
EC u32 AttemptHatch__4CoopUi(void *, u32, u32, u32);
EC u32 CanBeDiscarded__C7Article(void *, u32, u32, u32);
EC u32 CanReceiveStoredArticle(void *, u32, u32, u32);
EC u32 CanReceiveStoredFood(void *, u32, u32, u32);
EC u32 CanReceiveStoredTool(void *, u32, u32, u32);
EC u32 ClearPendingScriptEvents(void *, u32, u32, u32);
EC u32 CompleteNpcMilestoneEvent(void *, u32, u32, u32);
EC u32 CountChickens__C4Coop(void *, u32, u32, u32);
EC u32 CountCows__C4Barn(void *, u32, u32, u32);
EC u32 CountSheeps__C4Barn(void *, u32, u32, u32);
EC u32 GameScript_ActivateActor(void *, u32, u32, u32);
EC u32 GameScript_ApplyMapTilePatchAtIndex(void *, u32, u32, u32);
EC u32 GameScript_ApplyMapTilePatchAtRow20(void *, u32, u32, u32);
EC u32 GameScript_ApplyMapTilePatchAtRow23(void *, u32, u32, u32);
EC u32 GameScript_ApplyMapTilePatchInColumn(void *, u32, u32, u32);
EC u32 GameScript_ApplyRow15TilePatchVariant1(void *, u32, u32, u32);
EC u32 GameScript_ApplyRow15TilePatchVariant2(void *, u32, u32, u32);
EC u32 GameScript_ApplyRow2TilePatchVariant1(void *, u32, u32, u32);
EC u32 GameScript_ApplyRow2TilePatchVariant2(void *, u32, u32, u32);
EC u32 GameScript_ApplyRow3TilePatchVariant1(void *, u32, u32, u32);
EC u32 GameScript_ApplyRow3TilePatchVariant2(void *, u32, u32, u32);
EC u32 GameScript_BeginEggIncubation(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction48(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction4C(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction50(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction5C(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction60(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction68(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction70(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction74(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction7C(void *, u32, u32, u32);
EC u32 GameScript_BeginPlayerAction80(void *, u32, u32, u32);
EC u32 GameScript_ChangePlayerStaminaAndFatigue(void *, u32, u32, u32);
EC u32 GameScript_ClearActorMap(void *, u32, u32, u32);
EC u32 GameScript_ClearDialogueIndicator(void *, u32, u32, u32);
EC u32 GameScript_ClearDialoguePortrait(void *, u32, u32, u32);
EC u32 GameScript_ClearDialogueSpeakerName(void *, u32, u32, u32);
EC u32 GameScript_ClearFarmAnimalActor(void *, u32, u32, u32);
EC u32 GameScript_ClearMapInteraction(void *, u32, u32, u32);
EC u32 GameScript_ClearMapTileVariant(void *, u32, u32, u32);
EC u32 GameScript_ClearReturnLocation(void *, u32, u32, u32);
EC u32 GameScript_ClearSpecialActorEffectSprite(void *, u32, u32, u32);
EC u32 GameScript_CloseDialoguePanels(void *, u32, u32, u32);
EC u32 GameScript_ConfigureMusic(void *, u32, u32, u32);
EC u32 GameScript_CreateHorseActor(void *, u32, u32, u32);
EC u32 GameScript_CreateSpecialActorEffectSprite(void *, u32, u32, u32);
EC u32 GameScript_CreateSpecialActorParticles(void *, u32, u32, u32);
EC u32 GameScript_DescendMineFloor(void *, u32, u32, u32);
EC u32 GameScript_DisableSaveFlag(void *, u32, u32, u32);
EC u32 GameScript_EnableSaveFlag(void *, u32, u32, u32);
EC u32 GameScript_EnsureDialogueWindowOpen(void *, u32, u32, u32);
EC u32 GameScript_FadeMusicIfPlaying(void *, u32, u32, u32);
EC u32 GameScript_GenerateMineFloor(void *, u32, u32, u32);
EC u32 GameScript_GetActorFacing(void *, u32, u32, u32);
EC u32 GameScript_GetActorMap(void *, u32, u32, u32);
EC u32 GameScript_GetActorX(void *, u32, u32, u32);
EC u32 GameScript_GetActorY(void *, u32, u32, u32);
EC u32 GameScript_GetFarmActorProperty(void *, u32, u32, u32);
EC u32 GameScript_GetFarmAnimalEventIndex(void *, u32, u32, u32);
EC u32 GameScript_GetPlayerProperty40(void *, u32, u32, u32);
EC u32 GameScript_GetPlayerProperty44(void *, u32, u32, u32);
EC u32 GameScript_GetPlayerProperty78(void *, u32, u32, u32);
EC u32 GameScript_GetPlayerProperty84(void *, u32, u32, u32);
EC u32 GameScript_GetPlayerProperty88(void *, u32, u32, u32);
EC u32 GameScript_GetPlayerProperty8C(void *, u32, u32, u32);
EC u32 GameScript_GetPlayerProperty90(void *, u32, u32, u32);
EC u32 GameScript_GetReturnMap(void *, u32, u32, u32);
EC u32 GameScript_InvokeActorAction38(void *, u32, u32, u32);
EC u32 GameScript_InvokePlayerAction54(void *, u32, u32, u32);
EC u32 GameScript_InvokePlayerAction6C(void *, u32, u32, u32);
EC u32 GameScript_InvokePlayerAction9C(void *, u32, u32, u32);
EC u32 GameScript_InvokePlayerActionA8(void *, u32, u32, u32);
EC u32 GameScript_InvokePlayerActionAC(void *, u32, u32, u32);
EC u32 GameScript_InvokeSceneAction150(void *, u32, u32, u32);
EC u32 GameScript_InvokeSceneAction154(void *, u32, u32, u32);
EC u32 GameScript_InvokeSceneAction160(void *, u32, u32, u32);
EC u32 GameScript_InvokeSceneAction164(void *, u32, u32, u32);
EC u32 GameScript_InvokeSceneAction24(void *, u32, u32, u32);
EC u32 GameScript_InvokeSceneAction80(void *, u32, u32, u32);
EC u32 GameScript_LoadScript(void *, u32, u32, u32);
EC u32 GameScript_MoveActorX(void *, u32, u32, u32);
EC u32 GameScript_MoveActorY(void *, u32, u32, u32);
EC u32 GameScript_NoOp(void *, u32, u32, u32);
EC u32 GameScript_OffsetActorPosition(void *, u32, u32, u32);
EC u32 GameScript_PlaySound(void *, u32, u32, u32);
EC u32 GameScript_QueueModeFlagScene(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant0A(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant0B(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant0C(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant0D(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant0E(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant0F(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant10(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant11(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant12(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant13(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant14(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant16(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant17(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant18(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant18Preset1000(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant18Preset1001(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant19(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant1A(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant1B(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant1C(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant1D(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant1E(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant1F(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant20(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant21(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant22(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant23(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant24(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant25(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant26(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant27(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant28(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant29(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant2B(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant2C(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant2D(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant2E(void *, u32, u32, u32);
EC u32 GameScript_QueueSceneVariant2F(void *, u32, u32, u32);
EC u32 GameScript_RebuildMapScene(void *, u32, u32, u32);
EC u32 GameScript_RefreshActor23(void *, u32, u32, u32);
EC u32 GameScript_RelocateSelectedAnimalActor(void *, u32, u32, u32);
EC u32 GameScript_RemoveHorse(void *, u32, u32, u32);
EC u32 GameScript_RemoveLivestockInState1(void *, u32, u32, u32);
EC u32 GameScript_RemoveLivestockInState2(void *, u32, u32, u32);
EC u32 GameScript_RemoveRecordPlayerAlbum(void *, u32, u32, u32);
EC u32 GameScript_ResetActorAction38(void *, u32, u32, u32);
EC u32 GameScript_ResetAudio(void *, u32, u32, u32);
EC u32 GameScript_ResetDialogue(void *, u32, u32, u32);
EC u32 GameScript_SaveReturnLocation(void *, u32, u32, u32);
EC u32 GameScript_SetActorAnimation(void *, u32, u32, u32);
EC u32 GameScript_SetActorFacing(void *, u32, u32, u32);
EC u32 GameScript_SetActorMapLocation(void *, u32, u32, u32);
EC u32 GameScript_SetActorMovementOption(void *, u32, u32, u32);
EC u32 GameScript_SetActorMovementValue(void *, u32, u32, u32);
EC u32 GameScript_SetActorStateByte(void *, u32, u32, u32);
EC u32 GameScript_SetDialogueCharacterName(void *, u32, u32, u32);
EC u32 GameScript_SetDialogueLoveIndicator(void *, u32, u32, u32);
EC u32 GameScript_SetDialoguePortrait(void *, u32, u32, u32);
EC u32 GameScript_SetDialogueSpeakerName(void *, u32, u32, u32);
EC u32 GameScript_SetGameTime(void *, u32, u32, u32);
EC u32 GameScript_SetIntegerTextVariable(void *, u32, u32, u32);
EC u32 GameScript_SetMapTileVariant(void *, u32, u32, u32);
EC u32 GameScript_SetNonPlayerActorMode(void *, u32, u32, u32);
EC u32 GameScript_SetPaddedIntegerTextVariable(void *, u32, u32, u32);
EC u32 GameScript_SetPendingArgument(void *, u32, u32, u32);
EC u32 GameScript_SetRecordPlayerAlbum(void *, u32, u32, u32);
EC u32 GameScript_SetSolidColorBackground(void *, u32, u32, u32);
EC u32 GameScript_SetTextVariable(void *, u32, u32, u32);
EC u32 GameScript_ShowLivestockLossReportState1(void *, u32, u32, u32);
EC u32 GameScript_ShowLivestockLossReportState2(void *, u32, u32, u32);
EC u32 GameScript_StartChoices(void *, u32, u32, u32);
EC u32 GameScript_StartDialogue(void *, u32, u32, u32);
EC u32 GameScript_StartDialogueWithDefaultSpeed(void *, u32, u32, u32);
EC u32 GameScript_StartDisplayFade(void *, u32, u32, u32);
EC u32 GameScript_StartMapInteraction(void *, u32, u32, u32);
EC u32 GameScript_StartPromptChoices(void *, u32, u32, u32);
EC u32 GameScript_StartRandomRecipeFoodAction(void *, u32, u32, u32);
EC u32 GameScript_StartRuntimeOperation(void *, u32, u32, u32);
EC u32 GameScript_StartSpecialActorTransition(void *, u32, u32, u32);
EC u32 GameScript_StopActorMovement(void *, u32, u32, u32);
EC u32 GameScript_StopMusic(void *, u32, u32, u32);
EC u32 GameScript_UpdateActiveActors(void *, u32, u32, u32);
EC u32 GameScript_WaitForActor(void *, u32, u32, u32);
EC u32 GameScript_WaitForScene(void *, u32, u32, u32);
EC u32 GameScript_WarpToLocation(void *, u32, u32, u32);
EC u32 GenerateAnimalFestivalScores(void *, u32, u32, u32);
EC u32 GetAffection__C6Animal(void *, u32, u32, u32);
EC u32 GetAge__C6Animal(void *, u32, u32, u32);
EC u32 GetAmountShipped__C11ShippingBini(void *, u32, u32, u32);
EC u32 GetAmount__C9ToolStack(void *, u32, u32, u32);
EC u32 GetArticleStackAt__5ShelfUi(void *, u32, u32, u32);
EC u32 GetArticle__C12ArticleStack(void *, u32, u32, u32);
EC u32 GetArticle__C12RucksackItem(void *, u32, u32, u32);
EC u32 GetBarnAnimal__4BarnUi(void *, u32, u32, u32);
EC u32 GetCapacity__C4Barn(void *, u32, u32, u32);
EC u32 GetCapacity__C4Coop(void *, u32, u32, u32);
EC u32 GetChicken__4CoopUi(void *, u32, u32, u32);
EC u32 GetCow__4BarnUi(void *, u32, u32, u32);
EC u32 GetCurrentTask__C13HarvestSprite(void *, u32, u32, u32);
EC u32 GetCursedToolActive(void *, u32, u32, u32);
EC u32 GetDaysPregnantHealthy__C10BarnAnimal(void *, u32, u32, u32);
EC u32 GetDaysSinceLastSpoken__C3Npc(void *, u32, u32, u32);
EC u32 GetFarmerName(void *, u32, u32, u32);
EC u32 GetFatigueGain__C4Food(void *, u32, u32, u32);
EC u32 GetFirstFreeItemSlot__C8Rucksack(void *, u32, u32, u32);
EC u32 GetFirstFreeToolSlot__C8Rucksack(void *, u32, u32, u32);
EC u32 GetFirstSlotWithArticle__C8RucksackUi(void *, u32, u32, u32);
EC u32 GetFirstSlotWithFood__C8RucksackUi(void *, u32, u32, u32);
EC u32 GetFriendship__C3Npc(void *, u32, u32, u32);
EC u32 GetGrowthStage__C3Cow(void *, u32, u32, u32);
EC u32 GetGrowthStage__C3Dog(void *, u32, u32, u32);
EC u32 GetGrowthStage__C5Horse(void *, u32, u32, u32);
EC u32 GetGrowthStage__C5Sheep(void *, u32, u32, u32);
EC u32 GetGrowthStage__C7Chicken(void *, u32, u32, u32);
EC u32 GetHorse__4Farm(void *, u32, u32, u32);
EC u32 GetIconId__C4Food(void *, u32, u32, u32);
EC u32 GetIconId__C4Tool(void *, u32, u32, u32);
EC u32 GetIconId__C7Article(void *, u32, u32, u32);
EC u32 GetId__C4Food(void *, u32, u32, u32);
EC u32 GetId__C4Tool(void *, u32, u32, u32);
EC u32 GetId__C7Article(void *, u32, u32, u32);
EC u32 GetIncubatorCapacity__C4Coop(void *, u32, u32, u32);
EC u32 GetItemAt__8RucksackUi(void *, u32, u32, u32);
EC u32 GetKind__C12RucksackItem(void *, u32, u32, u32);
EC u32 GetLove__C12Bachelorette(void *, u32, u32, u32);
EC u32 GetMinigameExp__C13HarvestSpriteQ213HarvestSprite4Task(void *, u32, u32, u32);
EC u32 GetName__C6Animal(void *, u32, u32, u32);
EC u32 GetName__C7Product(void *, u32, u32, u32);
EC u32 GetNpcMilestoneEventId(void *, u32, u32, u32);
EC u32 GetPregnancyStallCapacity__C4Barn(void *, u32, u32, u32);
EC u32 GetRecordPlayer__9FarmHouse(void *, u32, u32, u32);
EC u32 GetRivalEventCount__C12Bachelorette(void *, u32, u32, u32);
EC u32 GetRosterBacheloretteByIdConst(void *, u32, u32, u32);
EC u32 GetRosterHarvestSpriteByIdConst(void *, u32, u32, u32);
EC u32 GetRosterMarriageCandidate(void *, u32, u32, u32);
EC u32 GetRosterNpcByIdConst(void *, u32, u32, u32);
EC u32 GetScriptAnimal(void *, u32, u32, u32);
EC u32 GetSheep__4BarnUi(void *, u32, u32, u32);
EC u32 GetShelf__9FarmHouse(void *, u32, u32, u32);
EC u32 GetSize__C8Rucksack(void *, u32, u32, u32);
EC u32 GetStaminaGain__C4Food(void *, u32, u32, u32);
EC u32 GetTaskExp__C13HarvestSpriteQ213HarvestSprite4Task(void *, u32, u32, u32);
EC u32 GetTool__C9ToolStack(void *, u32, u32, u32);
EC u32 GetTotalFishCaught(void *, u32, u32, u32);
EC u32 GetUpgradeLevel__C8Rucksack(void *, u32, u32, u32);
EC u32 GetUpgradeLevel__C9FarmHouse(void *, u32, u32, u32);
EC u32 GetVaseArticleId__C9FarmHouse(void *, u32, u32, u32);
EC u32 GetWorkDaysLeft__C13HarvestSprite(void *, u32, u32, u32);
EC u32 HasAlbum__C12RecordPlayer(void *, u32, u32, u32);
EC u32 HasBeenGiftedToday__C3Npc(void *, u32, u32, u32);
EC u32 HasBeenMet__C3Npc(void *, u32, u32, u32);
EC u32 HasBeenSpokenToJustNow__C3Npc(void *, u32, u32, u32);
EC u32 HasBeenSpokenToToday__C3Npc(void *, u32, u32, u32);
EC u32 HasBeenTalkedTo__C6Animal(void *, u32, u32, u32);
EC u32 HasBushelForEnt__C4CoopUi(void *, u32, u32, u32);
EC u32 HasBushelForPregnancyStall__C4BarnUi(void *, u32, u32, u32);
EC u32 HasBushelForStall__C4BarnUi(void *, u32, u32, u32);
EC u32 HasCaughtEveryFish(void *, u32, u32, u32);
EC u32 HasGoldenLumberOnField__C4Farm(void *, u32, u32, u32);
EC u32 HasMaximumTownFriendships(void *, u32, u32, u32);
EC u32 HasPlayedMinigameToday__C13HarvestSprite(void *, u32, u32, u32);
EC u32 HasShippedOneOfEachCrop__C11ShippingBin(void *, u32, u32, u32);
EC u32 HasShippedOneOfEachMineral__C11ShippingBin(void *, u32, u32, u32);
EC u32 HasShippedOneOfEachProduct__C11ShippingBin(void *, u32, u32, u32);
EC u32 HasStoredArticle(void *, u32, u32, u32);
EC u32 HasStoredFood(void *, u32, u32, u32);
EC u32 HasStoredTool(void *, u32, u32, u32);
EC u32 InitializeHorseRaceLineup(void *, u32, u32, u32);
EC u32 IsDisplayEnabled__C11ShippingBini(void *, u32, u32, u32);
EC u32 IsEmpty__C12ArticleStack(void *, u32, u32, u32);
EC u32 IsEmpty__C12RucksackItem(void *, u32, u32, u32);
EC u32 IsEmpty__C9ToolStack(void *, u32, u32, u32);
EC u32 IsFireplaceLighted__C9FarmHouse(void *, u32, u32, u32);
EC u32 IsIncubatorOccupied__C4CoopUi(void *, u32, u32, u32);
EC u32 IsNpcInteractionAvailable(void *, u32, u32, u32);
EC u32 IsNpcMilestoneEventReady(void *, u32, u32, u32);
EC u32 IsPregnant__C10BarnAnimal(void *, u32, u32, u32);
EC u32 IsReadyToGiveBirth__C4BarnUi(void *, u32, u32, u32);
EC u32 IsSheared__C5Sheep(void *, u32, u32, u32);
EC u32 IsSick__C9Livestock(void *, u32, u32, u32);
EC u32 IsUnhappy__C9Livestock(void *, u32, u32, u32);
EC u32 KitchenRollingPin__9FarmHouse(void *, u32, u32, u32);
EC u32 SaveData_HaveAllAnimalsHighAffection(void *, u32, u32, u32);
EC u32 SaveProgress_GetFlagD(void *, u32, u32, u32);
EC u32 SaveProgress_SetFlagA(void *, u32, u32, u32);
EC u32 SaveProgress_SetFlagC(void *, u32, u32, u32);
EC u32 SaveProgress_SetFlagD(void *, u32, u32, u32);
EC u32 Selection_ClearPrevious(void *, u32, u32, u32);
EC u32 Selection_Commit(void *, u32, u32, u32);
EC u32 Selection_GetCurrent(void *, u32, u32, u32);
EC u32 Selection_GetPrevious(void *, u32, u32, u32);
EC u32 Selection_IsPreviousReady(void *, u32, u32, u32);
EC u32 Selection_SetCurrent(void *, u32, u32, u32);
EC u32 SetBushelForPregnancyStall__4BarnUi(void *, u32, u32, u32);
EC u32 SetBushelForStall__4BarnUi(void *, u32, u32, u32);
EC u32 SetEntBushel__4CoopUi(void *, u32, u32, u32);
EC u32 SetFriendship__3Npci(void *, u32, u32, u32);
EC u32 SetGifted__3Npc(void *, u32, u32, u32);
EC u32 SetLove__12Bachelorettei(void *, u32, u32, u32);
EC u32 SetSpokenTo__3Npc(void *, u32, u32, u32);
EC u32 SetTalkedTo__6Animal(void *, u32, u32, u32);
EC u32 ShouldHatch__4CoopUi(void *, u32, u32, u32);
EC u32 StartTask__13HarvestSpriteQ213HarvestSprite4Taski(void *, u32, u32, u32);
EC u32 UpdateCursedToolProgressForScript(void *, u32, u32, u32);
EC u32 Upgrade__8Rucksack(void *, u32, u32, u32);
EC u32 __12ArticleStack(void *, u32, u32, u32);
EC u32 __12RucksackItem(void *, u32, u32, u32);
EC u32 __12RucksackItemG4Food(void *, u32, u32, u32);
EC u32 __12RucksackItemG7Article(void *, u32, u32, u32);
EC u32 __4FoodUi(void *, u32, u32, u32);
EC u32 __4ToolUi(void *, u32, u32, u32);
EC u32 __7ArticleUi(void *, u32, u32, u32);
EC u32 __7ProductUi(void *, u32, u32, u32);
EC u32 __9ToolStack(void *, u32, u32, u32);
EC u32 __9ToolStackG4ToolUi(void *, u32, u32, u32);
EC u32 func_0800BCB0(void *, u32, u32, u32);
EC u32 func_0800BCD0(void *, u32, u32, u32);
EC u32 func_0800BD14(void *, u32, u32, u32);
EC u32 func_0800BD40(void *, u32, u32, u32);
EC u32 func_0800BD6C(void *, u32, u32, u32);
EC u32 func_0800BDEC(void *, u32, u32, u32);
EC u32 func_0800E4E8(void *, u32, u32, u32);
EC u32 func_0800E934(void *, u32, u32, u32);
EC u32 func_0800E9A8(void *, u32, u32, u32);
EC u32 func_0800EB2C(void *, u32, u32, u32);
EC u32 func_0800EC4C(void *, u32, u32, u32);
EC u32 func_0800ED14(void *, u32, u32, u32);
EC u32 func_0800EFD8(void *, u32, u32, u32);
EC u32 func_0800F190(void *, u32, u32, u32);
EC u32 func_0800F204(void *, u32, u32, u32);
EC u32 func_0800F20C(void *, u32, u32, u32);
EC u32 func_0800F258(void *, u32, u32, u32);
EC u32 func_0800F344(void *, u32, u32, u32);
EC u32 func_0800F388(void *, u32, u32, u32);
EC u32 func_0800F390(void *, u32, u32, u32);
EC u32 func_0800F3E8(void *, u32, u32, u32);
EC u32 func_0804590C(void *, u32, u32, u32);
EC u32 func_08048FFC(void *, u32, u32, u32);
EC u32 func_0809AA28(void *, u32, u32, u32);
EC u32 func_0809ABD8(void *, u32, u32, u32);
EC u32 func_0809ACC0(void *, u32, u32, u32);
EC u32 func_0809FE74(void *, u32, u32, u32);
EC u32 method_0809B514__C9Livestock(void *, u32, u32, u32);
EC u32 method_0809E6EC__13HarvestSprite(void *, u32, u32, u32);
EC u32 rand(void *, u32, u32, u32);

namespace {

inline u32 VmPopArgument(u8 * object)
{
    u32 count = *reinterpret_cast<u32 *>(object + 0x1b4);
    u32 value = *reinterpret_cast<u32 *>(object + 0x24 + count * 4 - 4);
    if (count != 0)
    {
        *reinterpret_cast<u32 *>(object + 0x1b4) = count - 1;
    }
    return value;
}

inline void VmPushResult(u8 * object, u32 value)
{
    u32 count = *reinterpret_cast<u32 *>(object + 0x1b4);
    *reinterpret_cast<u32 *>(object + 0x24 + count * 4) = value;
    *reinterpret_cast<u32 *>(object + 0x1b4) = count + 1;
}

} // namespace

EC void SECTION(".text.g1_0803F8DC") func_0803F8DC(void * object, u32 opcode)
{
    u8 * self = static_cast<u8 *>(object);

    if (opcode > 0x146)
    {
        return;
    }

    switch (opcode)
    {

    case 0: {
        u32 arg0 = VmPopArgument(self);
        // stack arithmetic/logic operation (no external calls)
        (void)arg0;
        break;

    }
    case 1: {
        u32 arg0 = VmPopArgument(self);
        // stack arithmetic/logic operation (no external calls)
        (void)arg0;
        break;

    }
    case 2: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartRuntimeOperation(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 3: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GameScript_GetActorX(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 4: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GameScript_GetActorY(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 5: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        GameScript_SetActorFacing(self, arg0, arg1, arg2);
        // also invokes: GameScript_OffsetActorPosition
        // also invokes: GameScript_SetActorStateByte
        (void)arg0;
        (void)arg1;
        (void)arg2;
        break;

    }
    case 6: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 7: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        VmPushResult(self, GameScript_SetActorStateByte(self, arg0, arg1, 0));
        // also invokes: GameScript_GetActorFacing
        (void)arg0;
        (void)arg1;
        break;

    }
    case 8: {
        u32 arg0 = VmPopArgument(self);
        GameScript_MoveActorX(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 9: {
        u32 arg0 = VmPopArgument(self);
        GameScript_MoveActorX(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 10: {
        u32 arg0 = VmPopArgument(self);
        GameScript_MoveActorY(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 11: {
        u32 arg0 = VmPopArgument(self);
        GameScript_MoveActorY(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 12: {
        u32 arg0 = VmPopArgument(self);
        GameScript_WaitForActor(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 13: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetActorAnimation(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 14: {
        u32 arg0 = VmPopArgument(self);
        GameScript_NoOp(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 15: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        GameScript_ClearActorMap(self, arg0, arg1, arg2);
        // also invokes: GameScript_SetActorMovementOption
        // also invokes: GameScript_StopActorMovement
        (void)arg0;
        (void)arg1;
        (void)arg2;
        break;

    }
    case 16: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 17: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetActorMovementOption(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 18: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_StopActorMovement(self, arg0, arg1, arg2));
        // also invokes: GameScript_SetActorMovementValue
        // also invokes: GameScript_WarpToLocation
        // also invokes: ClearPendingScriptEvents
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 19: {
        u32 arg0 = VmPopArgument(self);
        // stack arithmetic/logic operation (no external calls)
        (void)arg0;
        break;

    }
    case 20: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 21: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_OffsetActorPosition(self, arg0, arg1, arg2));
        // also invokes: GameScript_SetActorStateByte
        // also invokes: GameScript_GetActorFacing
        // also invokes: GameScript_MoveActorX
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 22: {
        u32 arg0 = VmPopArgument(self);
        GameScript_WarpToLocation(self, arg0, 0, 0);
        // also invokes: ClearPendingScriptEvents
        (void)arg0;
        break;

    }
    case 23: {
        u32 arg0 = VmPopArgument(self);
        GameScript_InvokeSceneAction24(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 24: {
        GameScript_WaitForScene(self, 0, 0, 0);
        break;

    }
    case 25: {
        u32 arg0 = VmPopArgument(self);
        GameScript_ConfigureMusic(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 26: {
        GameScript_StopMusic(self, 0, 0, 0);
        break;

    }
    case 27: {
        u32 arg0 = VmPopArgument(self);
        GameScript_PlaySound(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 28: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_ResetAudio(self, arg0, arg1, arg2));
        // also invokes: GameScript_CloseDialoguePanels
        // also invokes: GameScript_EnsureDialogueWindowOpen
        // also invokes: GameScript_ResetDialogue
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 29: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 30: {
        GameScript_CloseDialoguePanels(self, 0, 0, 0);
        break;

    }
    case 31: {
        GameScript_EnsureDialogueWindowOpen(self, 0, 0, 0);
        break;

    }
    case 32: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        GameScript_ResetDialogue(self, arg0, arg1, 0);
        // also invokes: GameScript_StartDialogue
        (void)arg0;
        (void)arg1;
        break;

    }
    case 33: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 34: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartDialogue(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 35: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        GameScript_StartDialogue(self, arg0, arg1, arg2);
        // also invokes: GameScript_SetDialogueCharacterName
        // also invokes: GameScript_SetDialogueSpeakerName
        // also invokes: GameScript_ClearDialogueSpeakerName
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        break;

    }
    case 36: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartPromptChoices(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 37: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartPromptChoices(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 38: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartPromptChoices(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 39: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartChoices(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 40: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartChoices(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 41: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartChoices(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 42: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartChoices(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 43: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 44: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetDialogueCharacterName(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 45: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetDialogueSpeakerName(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 46: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        GameScript_ClearDialogueSpeakerName(self, arg0, arg1, arg2);
        // also invokes: GameScript_StartPromptChoices
        // also invokes: GameScript_StartChoices
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 47: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetDialoguePortrait(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 48: {
        GameScript_ClearDialoguePortrait(self, 0, 0, 0);
        break;

    }
    case 49: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetDialogueLoveIndicator(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 50: {
        GameScript_ClearDialogueIndicator(self, 0, 0, 0);
        break;

    }
    case 51: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartDisplayFade(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 52: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartDisplayFade(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 53: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartDisplayFade(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 54: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetPendingArgument(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 55: {
        u32 arg0 = VmPopArgument(self);
        GameScript_LoadScript(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 56: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetIntegerTextVariable(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 57: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetPaddedIntegerTextVariable(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 58: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetTextVariable(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 59: {
        u32 arg0 = VmPopArgument(self);
        rand(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 60: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, rand(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 61: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, func_0804590C(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 62: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        VmPushResult(self, func_08048FFC(self, arg0, arg1, arg2));
        // also invokes: GameScript_GetActorMap
        (void)arg0;
        (void)arg1;
        (void)arg2;
        break;

    }
    case 63: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        func_0800F190(self, arg0, arg1, 0);
        // also invokes: func_0800F204
        // also invokes: func_0800F258
        // also invokes: CanBeDiscarded__C7Article
        (void)arg0;
        (void)arg1;
        break;

    }
    case 64: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        func_0800F190(self, arg0, arg1, 0);
        // also invokes: func_0800F204
        (void)arg0;
        (void)arg1;
        break;

    }
    case 65: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        func_0800F190(self, arg0, arg1, 0);
        // also invokes: func_0800F388
        (void)arg0;
        (void)arg1;
        break;

    }
    case 66: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        func_0800F190(self, arg0, arg1, 0);
        // also invokes: func_0800F204
        // also invokes: func_0800F20C
        // also invokes: GetId__C4Food
        (void)arg0;
        (void)arg1;
        break;

    }
    case 67: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        func_0800F190(self, arg0, arg1, 0);
        // also invokes: func_0800F204
        // also invokes: func_0800F258
        // also invokes: GetId__C7Article
        (void)arg0;
        (void)arg1;
        break;

    }
    case 68: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        func_0800F190(self, arg0, arg1, 0);
        // also invokes: func_0800F204
        // also invokes: func_0800F344
        (void)arg0;
        (void)arg1;
        break;

    }
    case 69: {
        GameScript_BeginPlayerAction50(self, 0, 0, 0);
        break;

    }
    case 70: {
        GameScript_InvokePlayerAction54(self, 0, 0, 0);
        break;

    }
    case 71: {
        u32 arg0 = VmPopArgument(self);
        __4FoodUi(self, arg0, 0, 0);
        // also invokes: __12RucksackItemG4Food
        // also invokes: GameScript_BeginPlayerAction5C
        (void)arg0;
        break;

    }
    case 72: {
        u32 arg0 = VmPopArgument(self);
        __7ArticleUi(self, arg0, 0, 0);
        // also invokes: __12RucksackItemG7Article
        // also invokes: GameScript_BeginPlayerAction5C
        (void)arg0;
        break;

    }
    case 73: {
        u32 arg0 = VmPopArgument(self);
        __4FoodUi(self, arg0, 0, 0);
        // also invokes: __12RucksackItemG4Food
        // also invokes: GameScript_BeginPlayerAction5C
        (void)arg0;
        break;

    }
    case 74: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 75: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        func_0800F190(self, arg0, arg1, arg2);
        // also invokes: func_0800F204
        // also invokes: func_0800F258
        // also invokes: CanBeDiscarded__C7Article
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 76: {
        u32 arg0 = VmPopArgument(self);
        GameScript_BeginPlayerAction48(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 77: {
        GameScript_BeginPlayerAction4C(self, 0, 0, 0);
        break;

    }
    case 78: {
        u32 arg0 = VmPopArgument(self);
        IsEmpty__C9ToolStack(self, arg0, 0, 0);
        // also invokes: GetTool__C9ToolStack
        // also invokes: GetId__C4Tool
        (void)arg0;
        break;

    }
    case 79: {
        u32 arg0 = VmPopArgument(self);
        IsEmpty__C9ToolStack(self, arg0, 0, 0);
        // also invokes: GetAmount__C9ToolStack
        (void)arg0;
        break;

    }
    case 80: {
        u32 arg0 = VmPopArgument(self);
        __4ToolUi(self, arg0, 0, 0);
        // also invokes: __9ToolStackG4ToolUi
        // also invokes: GetTool__C9ToolStack
        // also invokes: GetId__C4Tool
        (void)arg0;
        break;

    }
    case 81: {
        __9ToolStack(self, 0, 0, 0);
        break;

    }
    case 82: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetFirstSlotWithFood__C8RucksackUi(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 83: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetFirstSlotWithArticle__C8RucksackUi(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 84: {
        u32 arg0 = VmPopArgument(self);
        GetItemAt__8RucksackUi(self, arg0, 0, 0);
        // also invokes: __12RucksackItem
        (void)arg0;
        break;

    }
    case 85: {
        GetFirstFreeToolSlot__C8Rucksack(self, 0, 0, 0);
        break;

    }
    case 86: {
        u32 arg0 = VmPopArgument(self);
        GetFirstFreeItemSlot__C8Rucksack(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 87: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, AddAmountOfArticle__8RucksackUiUi(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 88: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, AddAmountOfFood__8RucksackUiUi(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 89: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, AddAmountOfTool__8RucksackUiUi(self, arg0, arg1, arg2));
        // also invokes: func_0800E4E8
        // also invokes: func_0809FE74
        // also invokes: GetRosterNpcByIdConst
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 90: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 91: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 92: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        VmPushResult(self, GameScript_GetPlayerProperty44(self, arg0, arg1, arg2));
        // also invokes: GameScript_GenerateMineFloor
        // also invokes: GameScript_RebuildMapScene
        // also invokes: CanReceiveStoredTool
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        break;

    }
    case 93: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, HasStoredTool(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 94: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, HasStoredFood(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 95: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, HasStoredArticle(self, arg0, arg1, arg2));
        // also invokes: IsDisplayEnabled__C11ShippingBini
        // also invokes: GetAmountShipped__C11ShippingBini
        // also invokes: CountCows__C4Barn
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 96: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 97: {
        GameScript_BeginPlayerAction80(self, 0, 0, 0);
        break;

    }
    case 98: {
        GameScript_BeginPlayerAction7C(self, 0, 0, 0);
        break;

    }
    case 99: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        GameScript_GetPlayerProperty40(self, arg0, arg1, arg2);
        // also invokes: GameScript_GetPlayerProperty84
        // also invokes: GameScript_GetPlayerProperty88
        // also invokes: GameScript_GetPlayerProperty8C
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 100: {
        GameScript_InvokePlayerActionA8(self, 0, 0, 0);
        break;

    }
    case 101: {
        GameScript_InvokePlayerActionAC(self, 0, 0, 0);
        break;

    }
    case 102: {
        GameScript_SaveReturnLocation(self, 0, 0, 0);
        break;

    }
    case 103: {
        GameScript_ClearReturnLocation(self, 0, 0, 0);
        break;

    }
    case 104: {
        u32 arg0 = VmPopArgument(self);
        GameScript_GetReturnMap(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 105: {
        GameScript_StartRandomRecipeFoodAction(self, 0, 0, 0);
        break;

    }
    case 106: {
        GameScript_InvokePlayerAction6C(self, 0, 0, 0);
        break;

    }
    case 107: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 108: {
        u32 arg0 = VmPopArgument(self);
        GameScript_GetPlayerProperty84(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 109: {
        u32 arg0 = VmPopArgument(self);
        GameScript_GetPlayerProperty88(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 110: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 111: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, CanReceiveStoredTool(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 112: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, CanReceiveStoredFood(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 113: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        VmPushResult(self, CanReceiveStoredArticle(self, arg0, arg1, arg2));
        // also invokes: HasStoredTool
        // also invokes: HasStoredFood
        // also invokes: HasStoredArticle
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        break;

    }
    case 114: {
        func_0800ED14(self, 0, 0, 0);
        // also invokes: GameScript_BeginPlayerAction60
        break;

    }
    case 115: {
        u32 arg0 = VmPopArgument(self);
        func_0800E934(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 116: {
        Upgrade__8Rucksack(self, 0, 0, 0);
        break;

    }
    case 117: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GetUpgradeLevel__C8Rucksack(self, arg0, arg1, arg2));
        // also invokes: GameScript_ChangePlayerStaminaAndFatigue
        // also invokes: GameScript_SetNonPlayerActorMode
        // also invokes: GetScriptAnimal
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 118: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 119: {
        u32 arg0 = VmPopArgument(self);
        // stack arithmetic/logic operation (no external calls)
        (void)arg0;
        break;

    }
    case 120: {
        u32 arg0 = VmPopArgument(self);
        // stack arithmetic/logic operation (no external calls)
        (void)arg0;
        break;

    }
    case 121: {
        u32 arg0 = VmPopArgument(self);
        // stack arithmetic/logic operation (no external calls)
        (void)arg0;
        break;

    }
    case 122: {
        u32 arg0 = VmPopArgument(self);
        // stack arithmetic/logic operation (no external calls)
        (void)arg0;
        break;

    }
    case 123: {
        u32 arg0 = VmPopArgument(self);
        func_0800E4E8(self, arg0, 0, 0);
        // also invokes: func_0809FE74
        (void)arg0;
        break;

    }
    case 124: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterNpcByIdConst(self, arg0, 0, 0));
        // also invokes: GetFriendship__C3Npc
        (void)arg0;
        break;

    }
    case 125: {
        u32 arg0 = VmPopArgument(self);
        GetRosterNpcByIdConst(self, arg0, 0, 0);
        // also invokes: AddFriendship__3Npci
        (void)arg0;
        break;

    }
    case 126: {
        u32 arg0 = VmPopArgument(self);
        GetRosterNpcByIdConst(self, arg0, 0, 0);
        // also invokes: SetFriendship__3Npci
        (void)arg0;
        break;

    }
    case 127: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterNpcByIdConst(self, arg0, 0, 0));
        // also invokes: GetDaysSinceLastSpoken__C3Npc
        (void)arg0;
        break;

    }
    case 128: {
        u32 arg0 = VmPopArgument(self);
        GetRosterNpcByIdConst(self, arg0, 0, 0);
        // also invokes: SetSpokenTo__3Npc
        (void)arg0;
        break;

    }
    case 129: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterNpcByIdConst(self, arg0, 0, 0));
        // also invokes: HasBeenSpokenToToday__C3Npc
        (void)arg0;
        break;

    }
    case 130: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterNpcByIdConst(self, arg0, 0, 0));
        // also invokes: HasBeenSpokenToJustNow__C3Npc
        (void)arg0;
        break;

    }
    case 131: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterNpcByIdConst(self, arg0, 0, 0));
        // also invokes: HasBeenMet__C3Npc
        (void)arg0;
        break;

    }
    case 132: {
        u32 arg0 = VmPopArgument(self);
        GetRosterNpcByIdConst(self, arg0, 0, 0);
        // also invokes: SetGifted__3Npc
        (void)arg0;
        break;

    }
    case 133: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterNpcByIdConst(self, arg0, 0, 0));
        // also invokes: HasBeenGiftedToday__C3Npc
        (void)arg0;
        break;

    }
    case 134: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterBacheloretteByIdConst(self, arg0, 0, 0));
        // also invokes: GetLove__C12Bachelorette
        (void)arg0;
        break;

    }
    case 135: {
        u32 arg0 = VmPopArgument(self);
        GetRosterBacheloretteByIdConst(self, arg0, 0, 0);
        // also invokes: AddLove__12Bachelorettei
        (void)arg0;
        break;

    }
    case 136: {
        u32 arg0 = VmPopArgument(self);
        GetRosterBacheloretteByIdConst(self, arg0, 0, 0);
        // also invokes: SetLove__12Bachelorettei
        (void)arg0;
        break;

    }
    case 137: {
        u32 arg0 = VmPopArgument(self);
        GameScript_InvokeActorAction38(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 138: {
        u32 arg0 = VmPopArgument(self);
        GameScript_ResetActorAction38(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 139: {
        GameScript_QueueSceneVariant0A(self, 0, 0, 0);
        break;

    }
    case 140: {
        u32 arg0 = VmPopArgument(self);
        GameScript_QueueSceneVariant0B(self, arg0, 0, 0);
        // also invokes: GameScript_QueueSceneVariant16
        // also invokes: GameScript_QueueSceneVariant17
        (void)arg0;
        break;

    }
    case 141: {
        GameScript_QueueSceneVariant0C(self, 0, 0, 0);
        break;

    }
    case 142: {
        GameScript_QueueSceneVariant0D(self, 0, 0, 0);
        break;

    }
    case 143: {
        GameScript_QueueSceneVariant0E(self, 0, 0, 0);
        break;

    }
    case 144: {
        GameScript_QueueSceneVariant0F(self, 0, 0, 0);
        break;

    }
    case 145: {
        GameScript_QueueSceneVariant10(self, 0, 0, 0);
        break;

    }
    case 146: {
        GameScript_QueueSceneVariant11(self, 0, 0, 0);
        break;

    }
    case 147: {
        GameScript_QueueSceneVariant12(self, 0, 0, 0);
        break;

    }
    case 148: {
        GameScript_QueueSceneVariant13(self, 0, 0, 0);
        break;

    }
    case 149: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 150: {
        GameScript_QueueSceneVariant16(self, 0, 0, 0);
        break;

    }
    case 151: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        GameScript_QueueSceneVariant17(self, 0, 0, 0);
        // also invokes: GameScript_QueueSceneVariant0C
        // also invokes: GameScript_QueueSceneVariant0D
        // also invokes: GameScript_QueueSceneVariant0E
        break;

    }
    case 152: {
        u32 arg0 = VmPopArgument(self);
        GameScript_QueueSceneVariant18(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 153: {
        GameScript_QueueSceneVariant18Preset1000(self, 0, 0, 0);
        break;

    }
    case 154: {
        GameScript_QueueSceneVariant18Preset1001(self, 0, 0, 0);
        break;

    }
    case 155: {
        GameScript_QueueSceneVariant19(self, 0, 0, 0);
        break;

    }
    case 156: {
        GameScript_QueueSceneVariant1A(self, 0, 0, 0);
        break;

    }
    case 157: {
        GameScript_QueueSceneVariant1B(self, 0, 0, 0);
        break;

    }
    case 158: {
        GameScript_QueueSceneVariant1C(self, 0, 0, 0);
        break;

    }
    case 159: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        VmPushResult(self, GameScript_QueueSceneVariant1D(self, arg0, arg1, arg2));
        // also invokes: GameScript_ApplyRow15TilePatchVariant1
        // also invokes: GameScript_ApplyRow15TilePatchVariant2
        // also invokes: GameScript_ApplyRow3TilePatchVariant1
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 160: {
        GameScript_QueueSceneVariant1E(self, 0, 0, 0);
        break;

    }
    case 161: {
        GameScript_QueueSceneVariant1F(self, 0, 0, 0);
        break;

    }
    case 162: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_QueueSceneVariant20(self, arg0, arg1, arg2));
        // also invokes: GameScript_QueueSceneVariant29
        // also invokes: GameScript_QueueSceneVariant2B
        // also invokes: GameScript_QueueModeFlagScene
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 163: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 164: {
        GameScript_QueueSceneVariant29(self, 0, 0, 0);
        break;

    }
    case 165: {
        GameScript_QueueSceneVariant2B(self, 0, 0, 0);
        break;

    }
    case 166: {
        u32 arg0 = VmPopArgument(self);
        GameScript_QueueModeFlagScene(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 167: {
        u32 arg0 = VmPopArgument(self);
        GameScript_QueueSceneVariant2D(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 168: {
        GameScript_QueueSceneVariant2E(self, 0, 0, 0);
        break;

    }
    case 169: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 170: {
        GameScript_ApplyRow15TilePatchVariant1(self, 0, 0, 0);
        break;

    }
    case 171: {
        GameScript_ApplyRow15TilePatchVariant2(self, 0, 0, 0);
        break;

    }
    case 172: {
        GameScript_ApplyRow3TilePatchVariant1(self, 0, 0, 0);
        break;

    }
    case 173: {
        GameScript_ApplyRow3TilePatchVariant2(self, 0, 0, 0);
        break;

    }
    case 174: {
        GameScript_ApplyRow2TilePatchVariant1(self, 0, 0, 0);
        break;

    }
    case 175: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        VmPushResult(self, GameScript_ApplyRow2TilePatchVariant2(self, arg0, arg1, arg2));
        // also invokes: HasBushelForEnt__C4CoopUi
        // also invokes: SetEntBushel__4CoopUi
        // also invokes: GameScript_ApplyMapTilePatchInColumn
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        break;

    }
    case 176: {
        u32 arg0 = VmPopArgument(self);
        GetRecordPlayer__9FarmHouse(self, arg0, 0, 0);
        // also invokes: HasAlbum__C12RecordPlayer
        (void)arg0;
        break;

    }
    case 177: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetRecordPlayerAlbum(self, arg0, 0, 0);
        // also invokes: GameScript_ApplyMapTilePatchAtRow20
        // also invokes: GameScript_ApplyMapTilePatchAtRow23
        (void)arg0;
        break;

    }
    case 178: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_RemoveRecordPlayerAlbum(self, arg0, arg1, arg2));
        // also invokes: GameScript_QueueSceneVariant1E
        // also invokes: GameScript_QueueSceneVariant1F
        // also invokes: GameScript_QueueSceneVariant20
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 179: {
        u32 arg0 = VmPopArgument(self);
        GameScript_InvokeSceneAction150(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 180: {
        u32 arg0 = VmPopArgument(self);
        IsFireplaceLighted__C9FarmHouse(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 181: {
        u32 arg0 = VmPopArgument(self);
        GameScript_InvokeSceneAction154(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 182: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 183: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, HasBushelForEnt__C4CoopUi(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 184: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, SetEntBushel__4CoopUi(self, arg0, arg1, arg2));
        // also invokes: GameScript_ApplyMapTilePatchInColumn
        // also invokes: HasBushelForPregnancyStall__C4BarnUi
        // also invokes: HasBushelForStall__C4BarnUi
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 185: {
        u32 arg0 = VmPopArgument(self);
        GameScript_BeginEggIncubation(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 186: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, IsIncubatorOccupied__C4CoopUi(self, arg0, arg1, arg2));
        // also invokes: GetNpcMilestoneEventId
        // also invokes: IsNpcMilestoneEventReady
        // also invokes: HasStoredTool
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 187: {
        u32 arg0 = VmPopArgument(self);
        GetIncubatorCapacity__C4Coop(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 188: {
        u32 arg0 = VmPopArgument(self);
        ShouldHatch__4CoopUi(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 189: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 190: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, HasBushelForPregnancyStall__C4BarnUi(self, arg0, 0, 0));
        // also invokes: HasBushelForStall__C4BarnUi
        (void)arg0;
        break;

    }
    case 191: {
        u32 arg0 = VmPopArgument(self);
        SetBushelForPregnancyStall__4BarnUi(self, arg0, 0, 0);
        // also invokes: SetBushelForStall__4BarnUi
        // also invokes: GameScript_ApplyMapTilePatchAtIndex
        (void)arg0;
        break;

    }
    case 192: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_InvokeSceneAction80(self, arg0, arg1, arg2));
        // also invokes: GameScript_StartMapInteraction
        // also invokes: GameScript_ClearMapInteraction
        // also invokes: GetRecordPlayer__9FarmHouse
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 193: {
        u32 arg0 = VmPopArgument(self);
        GetPregnancyStallCapacity__C4Barn(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 194: {
        u32 arg0 = VmPopArgument(self);
        IsReadyToGiveBirth__C4BarnUi(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 195: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        AttemptBirth__4BarnUi(self, arg0, arg1, arg2);
        // also invokes: GameScript_ActivateActor
        // also invokes: GetCow__4BarnUi
        // also invokes: GetSheep__4BarnUi
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        break;

    }
    case 196: {
        SaveProgress_SetFlagA(self, 0, 0, 0);
        break;

    }
    case 197: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 198: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, HasGoldenLumberOnField__C4Farm(self, arg0, arg1, arg2));
        // also invokes: GetFarmerName
        // also invokes: func_0800E9A8
        // also invokes: GameScript_EnableSaveFlag
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 199: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetMapTileVariant(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 200: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 201: {
        GameScript_ApplyMapTilePatchAtRow20(self, 0, 0, 0);
        break;

    }
    case 202: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        GameScript_ApplyMapTilePatchAtRow23(self, arg0, arg1, arg2);
        // also invokes: GameScript_RemoveRecordPlayerAlbum
        // also invokes: GameScript_QueueSceneVariant1E
        // also invokes: GameScript_QueueSceneVariant1F
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        break;

    }
    case 203: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterHarvestSpriteByIdConst(self, arg0, 0, 0));
        // also invokes: GetCurrentTask__C13HarvestSprite
        (void)arg0;
        break;

    }
    case 204: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterHarvestSpriteByIdConst(self, arg0, 0, 0));
        // also invokes: GetWorkDaysLeft__C13HarvestSprite
        (void)arg0;
        break;

    }
    case 205: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterHarvestSpriteByIdConst(self, arg0, 0, 0));
        // also invokes: GetTaskExp__C13HarvestSpriteQ213HarvestSprite4Task
        (void)arg0;
        break;

    }
    case 206: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetRosterHarvestSpriteByIdConst(self, arg0, 0, 0));
        // also invokes: HasPlayedMinigameToday__C13HarvestSprite
        (void)arg0;
        break;

    }
    case 207: {
        u32 arg0 = VmPopArgument(self);
        GetRosterHarvestSpriteByIdConst(self, arg0, 0, 0);
        // also invokes: GetMinigameExp__C13HarvestSpriteQ213HarvestSprite4Task
        (void)arg0;
        break;

    }
    case 208: {
        u32 arg0 = VmPopArgument(self);
        GetRosterHarvestSpriteByIdConst(self, arg0, 0, 0);
        // also invokes: StartTask__13HarvestSpriteQ213HarvestSprite4Taski
        (void)arg0;
        break;

    }
    case 209: {
        u32 arg0 = VmPopArgument(self);
        GetRosterHarvestSpriteByIdConst(self, arg0, 0, 0);
        // also invokes: method_0809E6EC__13HarvestSprite
        (void)arg0;
        break;

    }
    case 210: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GameScript_GetFarmActorProperty(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 211: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        GameScript_QueueSceneVariant21(self, arg0, arg1, 0);
        // also invokes: GameScript_QueueSceneVariant23
        (void)arg0;
        (void)arg1;
        break;

    }
    case 212: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 213: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        GameScript_QueueSceneVariant23(self, arg0, arg1, 0);
        // also invokes: GameScript_QueueSceneVariant22
        (void)arg0;
        (void)arg1;
        break;

    }
    case 214: {
        GameScript_QueueSceneVariant24(self, 0, 0, 0);
        break;

    }
    case 215: {
        u32 arg0 = VmPopArgument(self);
        GameScript_QueueSceneVariant25(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 216: {
        u32 arg0 = VmPopArgument(self);
        InitializeHorseRaceLineup(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 217: {
        GameScript_QueueSceneVariant26(self, 0, 0, 0);
        break;

    }
    case 218: {
        u32 arg0 = VmPopArgument(self);
        GameScript_QueueSceneVariant27(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 219: {
        GameScript_QueueSceneVariant28(self, 0, 0, 0);
        break;

    }
    case 220: {
        GenerateAnimalFestivalScores(self, 0, 0, 0);
        break;

    }
    case 221: {
        u32 arg0 = VmPopArgument(self);
        Selection_GetCurrent(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 222: {
        u32 arg0 = VmPopArgument(self);
        Selection_GetPrevious(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 223: {
        u32 arg0 = VmPopArgument(self);
        Selection_IsPreviousReady(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 224: {
        u32 arg0 = VmPopArgument(self);
        Selection_SetCurrent(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 225: {
        Selection_Commit(self, 0, 0, 0);
        break;

    }
    case 226: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        Selection_GetPrevious(self, 0, 0, 0);
        // also invokes: AddClock__9FarmHouse
        // also invokes: AddMirror__9FarmHouse
        // also invokes: AddFridge__9FarmHouse
        break;

    }
    case 227: {
        u32 arg0 = VmPopArgument(self);
        // stack arithmetic/logic operation (no external calls)
        (void)arg0;
        break;

    }
    case 228: {
        u32 arg0 = VmPopArgument(self);
        HasMaximumTownFriendships(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 229: {
        u32 arg0 = VmPopArgument(self);
        HasShippedOneOfEachCrop__C11ShippingBin(self, arg0, 0, 0);
        // also invokes: HasShippedOneOfEachProduct__C11ShippingBin
        (void)arg0;
        break;

    }
    case 230: {
        u32 arg0 = VmPopArgument(self);
        SaveData_HaveAllAnimalsHighAffection(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 231: {
        HasShippedOneOfEachMineral__C11ShippingBin(self, 0, 0, 0);
        break;

    }
    case 232: {
        u32 arg0 = VmPopArgument(self);
        HasCaughtEveryFish(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 233: {
        u32 arg0 = VmPopArgument(self);
        GetTotalFishCaught(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 234: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 235: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        HasShippedOneOfEachProduct__C11ShippingBin(self, arg0, arg1, arg2);
        // also invokes: SaveData_HaveAllAnimalsHighAffection
        // also invokes: HasShippedOneOfEachMineral__C11ShippingBin
        // also invokes: HasCaughtEveryFish
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        break;

    }
    case 236: {
        u32 arg0 = VmPopArgument(self);
        // stack arithmetic/logic operation (no external calls)
        (void)arg0;
        break;

    }
    case 237: {
        u32 arg0 = VmPopArgument(self);
        func_0809ABD8(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 238: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        func_0809ACC0(self, arg0, arg1, arg2);
        // also invokes: GetRosterMarriageCandidate
        // also invokes: GetRivalEventCount__C12Bachelorette
        // also invokes: GetLove__C12Bachelorette
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 239: {
        GameScript_EnableSaveFlag(self, 0, 0, 0);
        break;

    }
    case 240: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        VmPushResult(self, GameScript_DisableSaveFlag(self, arg0, arg1, arg2));
        // also invokes: GameScript_InvokeSceneAction150
        // also invokes: IsFireplaceLighted__C9FarmHouse
        // also invokes: GameScript_InvokeSceneAction154
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        break;

    }
    case 241: {
        u32 arg0 = VmPopArgument(self);
        GetNpcMilestoneEventId(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 242: {
        u32 arg0 = VmPopArgument(self);
        IsNpcMilestoneEventReady(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 243: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        GetNpcMilestoneEventId(self, arg0, 0, 0);
        // also invokes: HasStoredTool
        // also invokes: func_0800EB2C
        // also invokes: func_0800EFD8
        (void)arg0;
        break;

    }
    case 244: {
        u32 arg0 = VmPopArgument(self);
        GameScript_SetGameTime(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 245: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, func_0800BD14(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 246: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, func_0800BD40(self, arg0, 0, 0));
        (void)arg0;
        break;

    }
    case 247: {
        u32 arg0 = VmPopArgument(self);
        func_0800BCB0(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 248: {
        u32 arg0 = VmPopArgument(self);
        func_0800BCD0(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 249: {
        func_0800BD6C(self, 0, 0, 0);
        break;

    }
    case 250: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, func_0800BDEC(self, arg0, arg1, arg2));
        // also invokes: GetUpgradeLevel__C9FarmHouse
        // also invokes: GameScript_WarpToLocation
        // also invokes: GameScript_StartRuntimeOperation
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 251: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 252: {
        u32 arg0 = VmPopArgument(self);
        GameScript_StartMapInteraction(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 253: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_ClearMapInteraction(self, arg0, arg1, arg2));
        // also invokes: GetRecordPlayer__9FarmHouse
        // also invokes: HasAlbum__C12RecordPlayer
        // also invokes: GameScript_SetRecordPlayerAlbum
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 254: {
        GameScript_SetNonPlayerActorMode(self, 0, 0, 0);
        break;

    }
    case 255: {
        u32 arg0 = VmPopArgument(self);
        GetScriptAnimal(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 256: {
        u32 arg0 = VmPopArgument(self);
        GameScript_CreateHorseActor(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 257: {
        u32 arg0 = VmPopArgument(self);
        GameScript_RemoveHorse(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 258: {
        u32 arg0 = VmPopArgument(self);
        GetScriptAnimal(self, arg0, 0, 0);
        // also invokes: GetName__C6Animal
        (void)arg0;
        break;

    }
    case 259: {
        GameScript_GetPlayerProperty78(self, 0, 0, 0);
        break;

    }
    case 260: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetScriptAnimal(self, arg0, 0, 0));
        // also invokes: HasBeenTalkedTo__C6Animal
        (void)arg0;
        break;

    }
    case 261: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        VmPushResult(self, GetScriptAnimal(self, arg0, arg1, 0));
        // also invokes: SetTalkedTo__6Animal
        // also invokes: GetAge__C6Animal
        (void)arg0;
        (void)arg1;
        break;

    }
    case 262: {
        u32 arg0 = VmPopArgument(self);
        GetScriptAnimal(self, arg0, 0, 0);
        // also invokes: AddAffection__6Animali
        (void)arg0;
        break;

    }
    case 263: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetScriptAnimal(self, arg0, 0, 0));
        // also invokes: IsUnhappy__C9Livestock
        (void)arg0;
        break;

    }
    case 264: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetScriptAnimal(self, arg0, 0, 0));
        // also invokes: IsSick__C9Livestock
        (void)arg0;
        break;

    }
    case 265: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetScriptAnimal(self, arg0, 0, 0));
        // also invokes: IsPregnant__C10BarnAnimal
        (void)arg0;
        break;

    }
    case 266: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 267: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        VmPushResult(self, GetScriptAnimal(self, arg0, arg1, arg2));
        // also invokes: GetAge__C6Animal
        // also invokes: AddAffection__6Animali
        // also invokes: IsUnhappy__C9Livestock
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        break;

    }
    case 268: {
        u32 arg0 = VmPopArgument(self);
        VmPushResult(self, GetScriptAnimal(self, arg0, 0, 0));
        // also invokes: GetAffection__C6Animal
        (void)arg0;
        break;

    }
    case 269: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        GetHorse__4Farm(self, arg0, 0, 0);
        // also invokes: GetGrowthStage__C5Horse
        // also invokes: GetGrowthStage__C3Dog
        // also invokes: GetCow__4BarnUi
        (void)arg0;
        break;

    }
    case 270: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        VmPushResult(self, GetScriptAnimal(self, arg0, arg1, arg2));
        // also invokes: IsSheared__C5Sheep
        // also invokes: GameScript_ClearFarmAnimalActor
        // also invokes: GameScript_RelocateSelectedAnimalActor
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        break;

    }
    case 271: {
        u32 arg0 = VmPopArgument(self);
        GetCow__4BarnUi(self, arg0, 0, 0);
        // also invokes: method_0809B514__C9Livestock
        // also invokes: GetCapacity__C4Barn
        // also invokes: GetSheep__4BarnUi
        (void)arg0;
        break;

    }
    case 272: {
        GameScript_ShowLivestockLossReportState2(self, 0, 0, 0);
        break;

    }
    case 273: {
        GameScript_RemoveLivestockInState2(self, 0, 0, 0);
        break;

    }
    case 274: {
        GameScript_ShowLivestockLossReportState1(self, 0, 0, 0);
        break;

    }
    case 275: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        GameScript_RemoveLivestockInState1(self, arg0, arg1, arg2);
        // also invokes: GameScript_BeginPlayerAction80
        // also invokes: GameScript_BeginPlayerAction7C
        // also invokes: GameScript_GetPlayerProperty40
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 276: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 277: {
        CountCows__C4Barn(self, 0, 0, 0);
        break;

    }
    case 278: {
        u32 arg0 = VmPopArgument(self);
        CountSheeps__C4Barn(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 279: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, CountChickens__C4Coop(self, arg0, arg1, arg2));
        // also invokes: func_0800ED14
        // also invokes: GameScript_BeginPlayerAction60
        // also invokes: func_0800E934
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 280: {
        u32 arg0 = VmPopArgument(self);
        GameScript_ClearFarmAnimalActor(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 281: {
        u32 arg0 = VmPopArgument(self);
        GameScript_RelocateSelectedAnimalActor(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 282: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_GetFarmAnimalEventIndex(self, arg0, arg1, arg2));
        // also invokes: GetCow__4BarnUi
        // also invokes: method_0809B514__C9Livestock
        // also invokes: GetCapacity__C4Barn
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 283: {
        u32 arg0 = VmPopArgument(self);
        GameScript_GetPlayerProperty90(self, arg0, 0, 0);
        // also invokes: GameScript_SetTextVariable
        (void)arg0;
        break;

    }
    case 284: {
        u32 arg0 = VmPopArgument(self);
        GameScript_GetPlayerProperty90(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 285: {
        u32 arg0 = VmPopArgument(self);
        GameScript_GetPlayerProperty90(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 286: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 287: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        GetRosterMarriageCandidate(self, arg0, arg1, arg2);
        // also invokes: GetRivalEventCount__C12Bachelorette
        // also invokes: GetLove__C12Bachelorette
        // also invokes: rand
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        break;

    }
    case 288: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        func_0800F190(self, arg0, arg1, arg2);
        // also invokes: func_0800F204
        // also invokes: func_0800F20C
        // also invokes: GetId__C4Food
        (void)arg0;
        (void)arg1;
        (void)arg2;
        break;

    }
    case 289: {
        rand(self, 0, 0, 0);
        break;

    }
    case 290: {
        u32 arg0 = VmPopArgument(self);
        rand(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 291: {
        u32 arg0 = VmPopArgument(self);
        AdvanceNpcInteractionCount(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 292: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        IsNpcInteractionAvailable(self, arg0, arg1, 0);
        // also invokes: GameScript_QueueSceneVariant2C
        // also invokes: HasGoldenLumberOnField__C4Farm
        (void)arg0;
        (void)arg1;
        break;

    }
    case 293: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GetFarmerName(self, arg0, arg1, arg2));
        // also invokes: func_0800E9A8
        // also invokes: GameScript_EnableSaveFlag
        // also invokes: GameScript_DisableSaveFlag
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 294: {
        GetUpgradeLevel__C9FarmHouse(self, 0, 0, 0);
        // also invokes: GameScript_WarpToLocation
        // also invokes: GameScript_StartRuntimeOperation
        break;

    }
    case 295: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        GameScript_SetSolidColorBackground(self, arg0, arg1, 0);
        // also invokes: GameScript_GetPlayerProperty44
        // also invokes: GameScript_GenerateMineFloor
        (void)arg0;
        (void)arg1;
        break;

    }
    case 296: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_RebuildMapScene(self, arg0, arg1, arg2));
        // also invokes: CanReceiveStoredTool
        // also invokes: CanReceiveStoredFood
        // also invokes: CanReceiveStoredArticle
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 297: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 298: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 299: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 300: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, IsDisplayEnabled__C11ShippingBini(self, arg0, arg1, arg2));
        // also invokes: GetAmountShipped__C11ShippingBini
        // also invokes: CountCows__C4Barn
        // also invokes: CountSheeps__C4Barn
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 301: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        GameScript_RefreshActor23(self, arg0, arg1, arg2);
        // also invokes: GameScript_DescendMineFloor
        // also invokes: GameScript_GetPlayerProperty90
        // also invokes: GameScript_SetTextVariable
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 302: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 303: {
        GameScript_CreateSpecialActorEffectSprite(self, 0, 0, 0);
        break;

    }
    case 304: {
        GameScript_StartSpecialActorTransition(self, 0, 0, 0);
        break;

    }
    case 305: {
        GameScript_ClearSpecialActorEffectSprite(self, 0, 0, 0);
        break;

    }
    case 306: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        GameScript_CreateSpecialActorParticles(self, arg0, arg1, arg2);
        // also invokes: GameScript_InvokePlayerActionA8
        // also invokes: GameScript_InvokePlayerActionAC
        // also invokes: GameScript_SaveReturnLocation
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 307: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 308: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GameScript_GenerateMineFloor(self, arg0, arg1, arg2));
        // also invokes: GameScript_RebuildMapScene
        // also invokes: CanReceiveStoredTool
        // also invokes: CanReceiveStoredFood
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 309: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        GameScript_DescendMineFloor(self, arg0, arg1, arg2);
        // also invokes: GameScript_GetPlayerProperty90
        // also invokes: GameScript_SetTextVariable
        // also invokes: GameScript_StartDialogueWithDefaultSpeed
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        break;

    }
    case 310: {
        u32 arg0 = VmPopArgument(self);
        GetCursedToolActive(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 311: {
        u32 arg0 = VmPopArgument(self);
        AdvanceCursedSickleOrHammerProgress(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 312: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        UpdateCursedToolProgressForScript(self, arg0, arg1, 0);
        // also invokes: GameScript_CreateSpecialActorEffectSprite
        // also invokes: GameScript_StartSpecialActorTransition
        // also invokes: GameScript_ClearSpecialActorEffectSprite
        (void)arg0;
        (void)arg1;
        break;

    }
    case 313: {
        u32 arg0 = VmPopArgument(self);
        GameScript_InvokeSceneAction160(self, arg0, 0, 0);
        (void)arg0;
        break;

    }
    case 314: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        GameScript_InvokeSceneAction164(self, arg0, arg1, 0);
        // also invokes: __4ToolUi
        // also invokes: GetIconId__C4Tool
        (void)arg0;
        (void)arg1;
        break;

    }
    case 315: {
        u32 arg0 = VmPopArgument(self);
        __4FoodUi(self, arg0, 0, 0);
        // also invokes: GetIconId__C4Food
        (void)arg0;
        break;

    }
    case 316: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 317: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        __4ToolUi(self, arg0, arg1, arg2);
        // also invokes: GetIconId__C4Tool
        // also invokes: __4FoodUi
        // also invokes: GetIconId__C4Food
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    case 318: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 319: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 320: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 321: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 322: {
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        GameScript_BeginPlayerAction68(self, arg0, arg1, arg2);
        // also invokes: __7ProductUi
        // also invokes: GetName__C7Product
        // also invokes: GameScript_SetTextVariable
        (void)arg0;
        (void)arg1;
        (void)arg2;
        break;

    }
    case 323: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 324: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 325: {
        // stack arithmetic/logic operation (no external calls)
        break;

    }
    case 326: {
        // composite opcode: nested sub-dispatch compressed; full call set in the original spans the merged tails
        u32 arg0 = VmPopArgument(self);
        u32 arg1 = VmPopArgument(self);
        u32 arg2 = VmPopArgument(self);
        u32 arg3 = VmPopArgument(self);
        u32 arg4 = VmPopArgument(self);
        u32 arg5 = VmPopArgument(self);
        u32 arg6 = VmPopArgument(self);
        u32 arg7 = VmPopArgument(self);
        // original pops additional operands for its sub-operations
        VmPushResult(self, GetTool__C9ToolStack(self, arg0, arg1, arg2));
        // also invokes: GetId__C4Tool
        // also invokes: func_0800EC4C
        // also invokes: IsEmpty__C9ToolStack
        (void)arg0;
        (void)arg1;
        (void)arg2;
        (void)arg3;
        (void)arg4;
        (void)arg5;
        (void)arg6;
        (void)arg7;
        break;

    }
    default:
        break;
    }
}

#endif
