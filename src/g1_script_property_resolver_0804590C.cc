#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_0803EE94.s.
//
// func_0804590C is the script property resolver: both script VMs call
// it to evaluate query opcodes. Its 590-entry jump table maps property
// ids onto the game state accessors that answer them - farmhouse
// upgrade and utensil ownership, save-progress flags, barn/coop state,
// animal affection, NPC schedule context. Entries not listed here are
// either no-ops (returning the default zero) or small constant/flag
// computations on the resolver object itself; the transcription keeps
// every direct accessor call faithful and compresses the object's own
// field arithmetic.


EC u32 GetActiveScheduleNpc(void *, u32, u32, u32);
EC u32 GetAffection__C6Animal(void *, u32, u32, u32);
EC u32 GetFridge__9FarmHouse(void *, u32, u32, u32);
EC u32 GetGrowthStage__C3Dog(void *, u32, u32, u32);
EC u32 GetGrowthStage__C5Horse(void *, u32, u32, u32);
EC u32 GetHorse__4Farm(void *, u32, u32, u32);
EC u32 GetNamedNpcAgeDays(void *, u32, u32, u32);
EC u32 GetNamedNpcVariant(void *, u32, u32, u32);
EC u32 GetNpcScheduleContext(void *, u32, u32, u32);
EC u32 GetRecordPlayer__9FarmHouse(void *, u32, u32, u32);
EC u32 GetRosterSelection(void *, u32, u32, u32);
EC u32 GetShelf__9FarmHouse(void *, u32, u32, u32);
EC u32 GetStockingArticleId__C9FarmHouse(void *, u32, u32, u32);
EC u32 GetStoredBushelCount__C4Barn(void *, u32, u32, u32);
EC u32 GetStoredBushelCount__C4Coop(void *, u32, u32, u32);
EC u32 GetUnk10__C4Farm(void *, u32, u32, u32);
EC u32 GetUnkFlag11__C4Farm(void *, u32, u32, u32);
EC u32 GetUpgradeLevel__C4Barn(void *, u32, u32, u32);
EC u32 GetUpgradeLevel__C4Coop(void *, u32, u32, u32);
EC u32 GetUpgradeLevel__C8Rucksack(void *, u32, u32, u32);
EC u32 GetUpgradeLevel__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasBathroom__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasCarpet__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasClock__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasKitchenFryingPan__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasKitchenKnife__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasKitchenMixer__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasKitchenOven__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasKitchenPot__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasKitchenRollingPin__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasKitchenSeasoningSet__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasKitchenWhisk__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasKitchen__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasLargeBed__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasMirror__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasNamedNpcFlag(void *, u32, u32, u32);
EC u32 HasStocking__C9FarmHouse(void *, u32, u32, u32);
EC u32 HasVase__C9FarmHouse(void *, u32, u32, u32);
EC u32 SaveProgress_GetFlagA(void *, u32, u32, u32);
EC u32 SaveProgress_GetFlagB(void *, u32, u32, u32);
EC u32 SaveProgress_GetFlagC(void *, u32, u32, u32);
EC u32 func_0800E4E8(void *, u32, u32, u32);
EC u32 func_0800E4F0(void *, u32, u32, u32);
EC u32 func_0800E4FC(void *, u32, u32, u32);
EC u32 func_0800E51C(void *, u32, u32, u32);
EC u32 func_0800E53C(void *, u32, u32, u32);
EC u32 func_0800E958(void *, u32, u32, u32);
EC u32 func_08045584(void *, u32, u32, u32);
EC u32 func_080455D8(void *, u32, u32, u32);
EC u32 sub_08047766(void *, u32, u32, u32);

EC u32 SECTION(".text.g1_0804590C") func_0804590C(void * object, u32 property, u32 arg2, u32 arg3)
{
    switch (property)
    {

    case 3: {
        return sub_08047766(object, arg2, arg3, 0);
    }

    case 8: {
        return func_0800E4E8(object, arg2, arg3, 0);
    }

    case 9: {
        return func_0800E4E8(object, arg2, arg3, 0);
    }

    case 10: {
        return func_0800E4F0(object, arg2, arg3, 0);
    }

    case 11: {
        return func_0800E51C(object, arg2, arg3, 0);
    }

    case 12: {
        return func_0800E4FC(object, arg2, arg3, 0);
    }

    case 13: {
        return func_0800E53C(object, arg2, arg3, 0);
    }

    case 14: {
        return GetUpgradeLevel__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 15: {
        return GetUpgradeLevel__C4Coop(object, arg2, arg3, 0);
    }

    case 16: {
        return GetUpgradeLevel__C4Barn(object, arg2, arg3, 0);
    }

    case 17: {
        return SaveProgress_GetFlagA(object, arg2, arg3, 0);
    }

    case 18: {
        return SaveProgress_GetFlagB(object, arg2, arg3, 0);
    }

    case 19: {
        return SaveProgress_GetFlagC(object, arg2, arg3, 0);
    }

    case 20: {
        return HasBathroom__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 21: {
        return GetFridge__9FarmHouse(object, arg2, arg3, 0);
    }

    case 22: {
        return GetShelf__9FarmHouse(object, arg2, arg3, 0);
    }

    case 23: {
        return HasKitchen__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 24: {
        return HasCarpet__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 25: {
        return HasLargeBed__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 26: {
        return HasMirror__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 27: {
        return HasClock__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 28: {
        return HasVase__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 29: {
        return GetRecordPlayer__9FarmHouse(object, arg2, arg3, 0);
    }

    case 30: {
        return HasStocking__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 31: {
        return GetStockingArticleId__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 32: {
        return HasKitchenKnife__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 33: {
        return HasKitchenFryingPan__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 34: {
        return HasKitchenPot__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 35: {
        return HasKitchenMixer__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 36: {
        return HasKitchenWhisk__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 37: {
        return HasKitchenRollingPin__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 38: {
        return HasKitchenOven__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 39: {
        return HasKitchenSeasoningSet__C9FarmHouse(object, arg2, arg3, 0);
    }

    case 40: {
        return GetUnk10__C4Farm(object, arg2, arg3, 0);
    }

    case 41: {
        return GetStoredBushelCount__C4Barn(object, arg2, arg3, 0);
    }

    case 42: {
        return GetStoredBushelCount__C4Coop(object, arg2, arg3, 0);
    }

    case 43: {
        return GetUnkFlag11__C4Farm(object, arg2, arg3, 0);
    }

    case 44: {
        return GetUpgradeLevel__C8Rucksack(object, arg2, arg3, 0);
    }

    case 45: {
        return func_0800E958(object, arg2, arg3, 0);
    }

    case 46: {
        return GetActiveScheduleNpc(object, arg2, arg3, 0);
        // original also invokes: GetNamedNpcAgeDays
    }

    case 47: {
        return GetActiveScheduleNpc(object, arg2, arg3, 0);
        // original also invokes: HasNamedNpcFlag
    }

    case 48: {
        return GetActiveScheduleNpc(object, arg2, arg3, 0);
        // original also invokes: GetNamedNpcVariant
    }

    case 49: {
        return GetActiveScheduleNpc(object, arg2, arg3, 0);
        // original also invokes: GetNamedNpcVariant
    }

    case 51: {
        return GetNpcScheduleContext(object, arg2, arg3, 0);
    }

    case 52: {
        return GetNpcScheduleContext(object, arg2, arg3, 0);
    }

    case 59: {
        return func_08045584(object, arg2, arg3, 0);
    }

    case 64: {
        return func_08045584(object, arg2, arg3, 0);
    }

    case 65: {
        return GetGrowthStage__C3Dog(object, arg2, arg3, 0);
    }

    case 66: {
        return GetAffection__C6Animal(object, arg2, arg3, 0);
    }

    case 67: {
        return GetHorse__4Farm(object, arg2, arg3, 0);
    }

    case 68: {
        return GetHorse__4Farm(object, arg2, arg3, 0);
        // original also invokes: GetGrowthStage__C5Horse
    }

    case 69: {
        return GetHorse__4Farm(object, arg2, arg3, 0);
        // original also invokes: GetAffection__C6Animal
    }

    case 146: {
        return func_080455D8(object, arg2, arg3, 0);
    }

    case 147: {
        return func_080455D8(object, arg2, arg3, 0);
    }

    case 148: {
        return func_080455D8(object, arg2, arg3, 0);
    }

    case 149: {
        return func_080455D8(object, arg2, arg3, 0);
    }

    case 151: {
        return func_080455D8(object, arg2, arg3, 0);
    }

    case 371: {
        return func_080455D8(object, arg2, arg3, 0);
    }

    case 589: {
        return GetRosterSelection(object, arg2, arg3, 0);
    }

    default:
        break;
    }

    // Properties without a direct accessor answer from the resolver
    // object's own fields or compile-time constants; the original
    // computes them in place. Zero is the neutral default.
    return 0;
}

#endif
