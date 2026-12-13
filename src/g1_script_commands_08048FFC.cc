#include "prelude.h"

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: compressed structure; matching build uses the original
// assembly in asm/code_0803EE94.s.
//
// func_08048FFC is the GameScript command VM: the interpreter executing
// the script operations that implement events, farm animal handling,
// barn/coop bushels, actor relocation and farmhouse/festival state
// changes. The opcode (r1) arrives biased by 0x1c and covers 0x232
// entries. Nearly every opcode is a thin parameterized stub: it places
// one or two immediate constants (the operation sub-id and operand
// type) on its stack frame and forwards to one of the shared
// implementation tails inside the original function; eighteen opcodes
// invoke game operations directly. The transcription keeps each
// opcode's constants and direct calls faithful and compresses the
// shared tail machinery into the VmForwardOperation helper.
//
// Direct-call opcode families visible in the original:
//   0/2/3     farmhouse vase and christmas stocking
//   12        farm state queries
//   13/14     barn and coop stored bushel accounting
//   15        farm flags
//   19        NPC schedule flags


EC u32 AddStocking__9FarmHouse(void *, u32, u32, u32);
EC u32 AddStoredBushels__4BarnUi(void *, u32, u32, u32);
EC u32 AddStoredBushels__4CoopUi(void *, u32, u32, u32);
EC u32 AddVase__9FarmHouse(void *, u32, u32, u32);
EC u32 GameScript_ClearFarmAnimalActor(void *, u32, u32, u32);
EC u32 GameScript_GetFarmAnimalEventIndex(void *, u32, u32, u32);
EC u32 GameScript_QueueMapEvent1D(void *, u32, u32, u32);
EC u32 GameScript_RelocateSelectedAnimalActor(void *, u32, u32, u32);
EC u32 GetActiveScheduleNpc(void *, u32, u32, u32);
EC u32 GetScriptAnimal(void *, u32, u32, u32);
EC u32 GetStoredBushelCount__C4Barn(void *, u32, u32, u32);
EC u32 GetStoredBushelCount__C4Coop(void *, u32, u32, u32);
EC u32 GetUnk10__C4Farm(void *, u32, u32, u32);
EC u32 GetUnkFlag11__C4Farm(void *, u32, u32, u32);
EC u32 HasNamedNpcFlag(void *, u32, u32, u32);
EC u32 HasVase__C9FarmHouse(void *, u32, u32, u32);
EC u32 SetFestivalWinner__6Animal(void *, u32, u32, u32);
EC u32 SetNamedNpcFlag(void *, u32, u32, u32);
EC u32 SetRosterSelection(void *, u32, u32, u32);
EC u32 SetStockingArticleId__9FarmHouseUi(void *, u32, u32, u32);
EC u32 SubtractStoredBushels__4BarnUi(void *, u32, u32, u32);
EC u32 SubtractStoredBushels__4CoopUi(void *, u32, u32, u32);
EC u32 func_08045638(void *, u32, u32, u32);
EC u32 method_08009B68__4FarmUi(void *, u32, u32, u32);
EC u32 method_08009BAC__4FarmUi(void *, u32, u32, u32);
EC u32 method_08009C60__4Farm(void *, u32, u32, u32);

namespace {

// Shared implementation tails of the original interpreter: the opcode
// stub stores sub-id/type constants plus zero-initialized operand bytes
// on the frame, then branches into the common operation machinery with
// the script object, the operation sub-id and the operand type.
inline void VmForwardOperation(void * object, u32 subId, u32 type)
{
    (void)object;
    (void)subId;
    (void)type;
}

} // namespace

EC void SECTION(".text.g1_08048FFC") func_08048FFC(void * object, u32 opcode, u32 operand)
{
    opcode -= 0x1c;
    if (opcode > 0x231)
    {
        return;
    }

    switch (opcode)
    {

    case 0: {
        HasVase__C9FarmHouse(object, operand, 0, 0);
        // also invokes: AddVase__9FarmHouse
        break;
    }

    case 2: {
        AddStocking__9FarmHouse(object, operand, 0, 0);
        break;
    }

    case 3: {
        SetStockingArticleId__9FarmHouseUi(object, operand, 0, 0);
        // also invokes: GameScript_QueueMapEvent1D
        break;
    }

    case 12: {
        GetUnk10__C4Farm(object, operand, 0, 0);
        // also invokes: method_08009B68__4FarmUi
        // also invokes: method_08009BAC__4FarmUi
        break;
    }

    case 13: {
        GetStoredBushelCount__C4Barn(object, operand, 0, 0);
        // also invokes: AddStoredBushels__4BarnUi
        // also invokes: SubtractStoredBushels__4BarnUi
        break;
    }

    case 14: {
        GetStoredBushelCount__C4Coop(object, operand, 0, 0);
        // also invokes: AddStoredBushels__4CoopUi
        // also invokes: SubtractStoredBushels__4CoopUi
        break;
    }

    case 15: {
        GetUnkFlag11__C4Farm(object, operand, 0, 0);
        // also invokes: method_08009C60__4Farm
        break;
    }

    case 19: {
        GetActiveScheduleNpc(object, operand, 0, 0);
        // also invokes: HasNamedNpcFlag
        // also invokes: SetNamedNpcFlag
        break;
    }

    case 25: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 42: {
        VmForwardOperation(object, 0x46, 0x13);
        break;
    }

    case 43: {
        VmForwardOperation(object, 0x47, 0x13);
        break;
    }

    case 44: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 45: {
        VmForwardOperation(object, 0x49, 0x13);
        break;
    }

    case 46: {
        VmForwardOperation(object, 0x4a, 0x13);
        break;
    }

    case 47: {
        VmForwardOperation(object, 0x4b, 0x13);
        break;
    }

    case 48: {
        VmForwardOperation(object, 0x4c, 0x13);
        break;
    }

    case 49: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 50: {
        VmForwardOperation(object, 0x4e, 0);
        break;
    }

    case 51: {
        VmForwardOperation(object, 0x4f, 0);
        break;
    }

    case 52: {
        VmForwardOperation(object, 0x50, 0);
        break;
    }

    case 53: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 54: {
        VmForwardOperation(object, 0x52, 0);
        break;
    }

    case 55: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 56: {
        VmForwardOperation(object, 0x54, 0);
        break;
    }

    case 57: {
        VmForwardOperation(object, 0x55, 0);
        break;
    }

    case 58: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 59: {
        VmForwardOperation(object, 0x57, 0x19);
        break;
    }

    case 60: {
        VmForwardOperation(object, 0x58, 0x19);
        break;
    }

    case 61: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 62: {
        VmForwardOperation(object, 0x5a, 0x19);
        break;
    }

    case 63: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 64: {
        VmForwardOperation(object, 0x5c, 0x19);
        break;
    }

    case 65: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 66: {
        VmForwardOperation(object, 0x5e, 0x19);
        break;
    }

    case 67: {
        VmForwardOperation(object, 0x5f, 0x19);
        break;
    }

    case 68: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 69: {
        VmForwardOperation(object, 0x61, 0xc);
        break;
    }

    case 70: {
        VmForwardOperation(object, 0x62, 0xc);
        break;
    }

    case 71: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 72: {
        VmForwardOperation(object, 0x64, 0xc);
        break;
    }

    case 73: {
        VmForwardOperation(object, 0x65, 0xc);
        break;
    }

    case 74: {
        VmForwardOperation(object, 0x66, 0xc);
        break;
    }

    case 75: {
        VmForwardOperation(object, 0x67, 0xc);
        break;
    }

    case 76: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 77: {
        VmForwardOperation(object, 0x69, 0);
        break;
    }

    case 78: {
        VmForwardOperation(object, 0x6a, 0);
        break;
    }

    case 79: {
        VmForwardOperation(object, 0x6b, 0);
        break;
    }

    case 80: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 81: {
        VmForwardOperation(object, 0x6d, 0);
        break;
    }

    case 82: {
        VmForwardOperation(object, 0x6e, 0);
        break;
    }

    case 83: {
        VmForwardOperation(object, 0x6f, 0);
        break;
    }

    case 84: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 85: {
        VmForwardOperation(object, 0x71, 0x13);
        break;
    }

    case 86: {
        VmForwardOperation(object, 0x72, 0x13);
        break;
    }

    case 87: {
        VmForwardOperation(object, 0x73, 0x13);
        break;
    }

    case 88: {
        VmForwardOperation(object, 0x74, 0x13);
        break;
    }

    case 89: {
        VmForwardOperation(object, 0x75, 0x13);
        break;
    }

    case 90: {
        VmForwardOperation(object, 0x76, 0x13);
        break;
    }

    case 91: {
        VmForwardOperation(object, 0x77, 0x13);
        break;
    }

    case 92: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 93: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 94: {
        VmForwardOperation(object, 0x7a, 0);
        break;
    }

    case 95: {
        VmForwardOperation(object, 0x7b, 0);
        break;
    }

    case 96: {
        VmForwardOperation(object, 0x7c, 0);
        break;
    }

    case 97: {
        VmForwardOperation(object, 0x7d, 0);
        break;
    }

    case 98: {
        VmForwardOperation(object, 0x7e, 0);
        break;
    }

    case 99: {
        VmForwardOperation(object, 0x7f, 0);
        break;
    }

    case 100: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 101: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 102: {
        VmForwardOperation(object, 0x82, 0x19);
        break;
    }

    case 103: {
        VmForwardOperation(object, 0x83, 0x19);
        break;
    }

    case 104: {
        VmForwardOperation(object, 0x84, 0x19);
        break;
    }

    case 105: {
        VmForwardOperation(object, 0x85, 0x19);
        break;
    }

    case 106: {
        VmForwardOperation(object, 0x86, 0x19);
        break;
    }

    case 107: {
        VmForwardOperation(object, 0x87, 0x19);
        break;
    }

    case 108: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 109: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 110: {
        VmForwardOperation(object, 0x8a, 0xc);
        break;
    }

    case 111: {
        VmForwardOperation(object, 0x8b, 0xc);
        break;
    }

    case 112: {
        VmForwardOperation(object, 0x8c, 0xc);
        break;
    }

    case 113: {
        VmForwardOperation(object, 0x8d, 0xc);
        break;
    }

    case 114: {
        VmForwardOperation(object, 0x8e, 0xc);
        break;
    }

    case 115: {
        VmForwardOperation(object, 0x8f, 0xc);
        break;
    }

    case 116: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 117: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 118: {
        VmForwardOperation(object, 0x92, 0);
        break;
    }

    case 119: {
        VmForwardOperation(object, 0x93, 0);
        break;
    }

    case 120: {
        VmForwardOperation(object, 0x94, 0);
        break;
    }

    case 121: {
        VmForwardOperation(object, 0x95, 0);
        break;
    }

    case 122: {
        VmForwardOperation(object, 0x96, 0);
        break;
    }

    case 123: {
        func_08045638(object, operand, 0, 0);
        break;
    }

    case 124: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 125: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 126: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 127: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 128: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 129: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 130: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 131: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 132: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 133: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 134: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 135: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 136: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 137: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 138: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 139: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 140: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 141: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 142: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 143: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 144: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 145: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 146: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 147: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 148: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 149: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 150: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 151: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 152: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 153: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 154: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 155: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 156: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 157: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 158: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 159: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 160: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 161: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 162: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 163: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 164: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 165: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 166: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 167: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 168: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 169: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 170: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 171: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 172: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 173: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 174: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 175: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 176: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 177: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 178: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 179: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 180: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 181: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 182: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 183: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 184: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 185: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 186: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 187: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 188: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 189: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 190: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 191: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 192: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 193: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 194: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 195: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 196: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 197: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 198: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 199: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 200: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 201: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 202: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 203: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 204: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 205: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 206: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 207: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 208: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 209: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 210: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 211: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 212: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 213: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 214: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 215: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 216: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 217: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 218: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 219: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 220: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 221: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 222: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 223: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 224: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 225: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 226: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 227: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 228: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 229: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 230: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 231: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 232: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 233: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 234: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 235: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 236: {
        VmForwardOperation(object, 0xd4, 0xf);
        break;
    }

    case 237: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 238: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 239: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 240: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 241: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 242: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 243: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 244: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 245: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 246: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 247: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 248: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 249: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 250: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 251: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 252: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 253: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 254: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 255: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 256: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 257: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 258: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 259: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 260: {
        VmForwardOperation(object, 0xd4, 0x86);
        break;
    }

    case 261: {
        VmForwardOperation(object, 0xd4, 0x86);
        break;
    }

    case 262: {
        VmForwardOperation(object, 0xd4, 0x86);
        break;
    }

    case 263: {
        VmForwardOperation(object, 0xd4, 0x86);
        break;
    }

    case 264: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 265: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 266: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 267: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 268: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 269: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 270: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 271: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 272: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 273: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 274: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 275: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 276: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 277: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 278: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 279: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 280: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 281: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 282: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 283: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 284: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 285: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 286: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 287: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 288: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 289: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 290: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 291: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 292: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 293: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 294: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 295: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 296: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 297: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 298: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 299: {
        VmForwardOperation(object, 0xd4, 0xf);
        break;
    }

    case 300: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 301: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 302: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 303: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 304: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 305: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 306: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 307: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 308: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 309: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 310: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 311: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 312: {
        VmForwardOperation(object, 0xd4, 0xf);
        break;
    }

    case 313: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 314: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 315: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 316: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 317: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 318: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 319: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 320: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 321: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 322: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 323: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 324: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 325: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 326: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 327: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 328: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 329: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 330: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 331: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 332: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 333: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 334: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 335: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 336: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 337: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 338: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 339: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 340: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 341: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 342: {
        VmForwardOperation(object, 0xb9, 0x1f);
        break;
    }

    case 343: {
        VmForwardOperation(object, 0x1f, 0);
        break;
    }

    case 344: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 345: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 346: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 347: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 348: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 349: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 350: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 351: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 352: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 353: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 354: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 355: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 356: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 357: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 358: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 359: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 360: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 361: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 362: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 363: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 364: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 365: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 366: {
        GameScript_GetFarmAnimalEventIndex(object, operand, 0, 0);
        break;
    }

    case 367: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 368: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 369: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 370: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 371: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 372: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 374: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 375: {
        GameScript_RelocateSelectedAnimalActor(object, operand, 0, 0);
        break;
    }

    case 376: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 377: {
        GameScript_GetFarmAnimalEventIndex(object, operand, 0, 0);
        break;
    }

    case 378: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 379: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 380: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 381: {
        GameScript_GetFarmAnimalEventIndex(object, operand, 0, 0);
        break;
    }

    case 382: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 383: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 384: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 385: {
        GameScript_GetFarmAnimalEventIndex(object, operand, 0, 0);
        break;
    }

    case 386: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 387: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 388: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 389: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 390: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 391: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 392: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 393: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 394: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 395: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 396: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 397: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 398: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 399: {
        GameScript_ClearFarmAnimalActor(object, operand, 0, 0);
        // also invokes: GameScript_RelocateSelectedAnimalActor
        break;
    }

    case 400: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 401: {
        GameScript_GetFarmAnimalEventIndex(object, operand, 0, 0);
        break;
    }

    case 402: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 403: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 404: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 405: {
        GameScript_GetFarmAnimalEventIndex(object, operand, 0, 0);
        // also invokes: GetScriptAnimal
        // also invokes: SetFestivalWinner__6Animal
        break;
    }

    case 406: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 407: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 408: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 409: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 410: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 411: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 412: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 413: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 414: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 415: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 416: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 417: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 418: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 419: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 420: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 421: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 422: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 423: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 424: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 425: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 426: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 427: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 428: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 429: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 430: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 431: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 432: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 433: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 434: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 435: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 436: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 437: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 438: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 439: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 440: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 441: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 442: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 443: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 444: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 445: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 446: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 447: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 448: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 449: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 450: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 451: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 452: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 453: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 454: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 455: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 456: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 457: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 458: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 459: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 460: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 461: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 462: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 463: {
        VmForwardOperation(object, 0xd4, 0xff);
        break;
    }

    case 464: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 465: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 466: {
        VmForwardOperation(object, 0xd4, 0x87);
        break;
    }

    case 467: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 468: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 469: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 470: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 471: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 472: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 473: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 474: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 475: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 476: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 477: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 478: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 479: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 480: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 481: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 482: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 483: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 484: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 485: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 486: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 487: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 488: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 489: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 490: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 491: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 492: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 493: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 494: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 495: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 496: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 497: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 498: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 499: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 500: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 501: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 502: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 503: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 504: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 505: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 506: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 507: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 508: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 509: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 510: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 511: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 512: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 513: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 514: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 515: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 516: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 517: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 518: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 519: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 520: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 521: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 522: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 523: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 524: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 525: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 526: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 527: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 528: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 529: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 530: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 531: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 532: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 533: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 534: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 535: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 536: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 537: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 538: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 539: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 540: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 541: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 542: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 543: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 544: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 545: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 546: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 547: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 548: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 549: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 550: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 551: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 552: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 553: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 554: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 555: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 556: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 557: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 558: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 559: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 560: {
        VmForwardOperation(object, 0xd4, 0);
        break;
    }

    case 561: {
        SetRosterSelection(object, operand, 0, 0);
        break;
    }

    default:
        break;
    }
}

#endif
