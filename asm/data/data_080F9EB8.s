	.section .rodata

	.incbin "baserom.gba", 0xF9EAC, 0x19

	.global gUnk_080F9EC5
gUnk_080F9EC5:
	.incbin "baserom.gba", 0xF9EC5, 0x14

	.global gUnk_080F9ED9
gUnk_080F9ED9:
	.incbin "baserom.gba", 0xF9ED9, 0x7

	.global gUnk_080F9EE0
gUnk_080F9EE0:
	.incbin "baserom.gba", 0xF9EE0, 0x14

	.global gUnk_080F9EF4
gUnk_080F9EF4:
	.global gDigitGlyphBase
	.set gDigitGlyphBase, gUnk_080F9EF4 - 0x7c
	.global gGlyphSpace
	.set gGlyphSpace, gUnk_080F9EF4 + 0x34
	.global gGlyphMinus
	.set gGlyphMinus, gUnk_080F9EF4 + 0x38
	.incbin "baserom.gba", 0xF9EF4, 0x48

	.global gUnk_080F9F3C
gUnk_080F9F3C:
	.incbin "baserom.gba", 0xF9F3C, 0x34

	.global gUnk_080F9F70
gUnk_080F9F70:
	.4byte gMenuFrameTiles

	.global gUnk_080F9F74
gUnk_080F9F74:
	.incbin "baserom.gba", 0xF9F74, 0x4

	.global gUnk_080F9F78
gUnk_080F9F78:
	.4byte gMenuFramePalette

	.global gUnk_080F9F7C
gUnk_080F9F7C:
	.include "build/assets/text-tables-0F9F7C.s" @ slot 0xf9f7c, 0x1b2

	.global gUnk_080FA12E
.set gUnk_080FA12E, gNonScriptText_0FA12E
	.include "build/assets/text-tables-0FA12E.s" @ slot 0xfa12e, 0x2a

	.global gUnk_080FA158
.set gUnk_080FA158, gNonScriptText_0FA158
	.include "build/assets/text-tables-0FA158.s" @ slot 0xfa158, 0x1c

	.global gUnk_080FA174
gUnk_080FA174:
	.incbin "baserom.gba", 0xFA174, 0xD2

	.global gUnk_080FA246
gUnk_080FA246:
	.incbin "baserom.gba", 0xFA246, 0x1E

	.global gUnk_080FA264
gUnk_080FA264:
	.incbin "baserom.gba", 0xFA264, 0x84

	.global gUnk_080FA2E8
gUnk_080FA2E8:
	.incbin "baserom.gba", 0xFA2E8, 0x84

	.global gUnk_080FA36C
gUnk_080FA36C:
	.incbin "baserom.gba", 0xFA36C, 0x6

	.global gUnk_080FA372
gUnk_080FA372:
	.incbin "baserom.gba", 0xFA372, 0xA

	.global gUnk_080FA37C
gUnk_080FA37C:
	.incbin "baserom.gba", 0xFA37C, 0x20

	.global gUnk_080FA39C
.set gUnk_080FA39C, gNonScriptText_0FA39C
	.include "build/assets/text-tables-0FA39C.s" @ slot 0xfa39c, 0x1c

	.global gUnk_080FA3B8
.set gUnk_080FA3B8, gNonScriptText_0FA3B8
	.include "build/assets/text-tables-0FA3B8.s" @ slot 0xfa3b8, 0x4

	.global gUnk_080FA3BC
.set gUnk_080FA3BC, gNonScriptText_0FA3BC
	.include "build/assets/text-tables-0FA3BC.s" @ slot 0xfa3bc, 0x4

	.global gUnk_080FA3C0
.set gUnk_080FA3C0, gNonScriptText_0FA3C0
	.include "build/assets/text-tables-0FA3C0.s" @ slot 0xfa3c0, 0x98

	.global gUnk_080FA458
.set gUnk_080FA458, gNonScriptText_0FA458
	.include "build/assets/text-tables-0FA458.s" @ slot 0xfa458, 0x44

	.global gUnk_080FA49C
.set gUnk_080FA49C, gNonScriptText_0FA49C
	.include "build/assets/text-tables-0FA49C.s" @ slot 0xfa49c, 0x74

	.global gUnk_080FA510
.set gUnk_080FA510, gNonScriptText_0FA510
	.include "build/assets/text-tables-0FA510.s" @ slot 0xfa510, 0x104

	.global gUnk_080FA614
.set gUnk_080FA614, gNonScriptText_0FA614
	.include "build/assets/text-tables-0FA614.s" @ slot 0xfa614, 0x4c

	.global gUnk_080FA660
.set gUnk_080FA660, gNonScriptText_0FA660
	.include "build/assets/text-tables-0FA660.s" @ slot 0xfa660, 0x10

	.global gUnk_080FA670
.set gUnk_080FA670, gNonScriptText_0FA670
	.include "build/assets/text-tables-0FA670.s" @ slot 0xfa670, 0x14

	.global gUnk_080FA684
.set gUnk_080FA684, gNonScriptText_0FA684
	.include "build/assets/text-tables-0FA684.s" @ slot 0xfa684, 0x1c

	.global gUnk_080FA6A0
.set gUnk_080FA6A0, gNonScriptText_0FA6A0
	.include "build/assets/text-tables-0FA6A0.s" @ slot 0xfa6a0, 0xc

	.global gUnk_080FA6AC
.set gUnk_080FA6AC, gNonScriptText_0FA6AC
	.include "build/assets/text-tables-0FA6AC.s" @ slot 0xfa6ac, 0x34

	.global gUnk_080FA6E0
.set gUnk_080FA6E0, gNonScriptText_0FA6E0
	.include "build/assets/text-tables-0FA6E0.s" @ slot 0xfa6e0, 0x14

	.global gUnk_080FA6F4
.set gUnk_080FA6F4, gNonScriptText_0FA6F4
	.include "build/assets/text-tables-0FA6F4.s" @ slot 0xfa6f4, 0x28

	.global gUnk_080FA71C
gUnk_080FA71C:
	.incbin "baserom.gba", 0xFA71C, 0xC

	.global gUnk_080FA728
gUnk_080FA728:
	.incbin "baserom.gba", 0xFA728, 0x6E

	.global gHorseRaceOpponentNames
gHorseRaceOpponentNames:
	.include "build/assets/text-tables-0FA796.s" @ slot 0xfa796, 0x208

	.global gUnk_080FA99E
gUnk_080FA99E:
	.incbin "baserom.gba", 0xFA99E, 0xA2

	.global gUnk_080FAA40
.set gUnk_080FAA40, gNonScriptText_0FAA40
	.include "build/assets/text-tables-0FAA40.s" @ slot 0xfaa40, 0x1c

	.global gUnk_080FAA5C
.set gUnk_080FAA5C, gNonScriptText_0FAA5C
	.include "build/assets/text-tables-0FAA5C.s" @ slot 0xfaa5c, 0x4

	.global gUnk_080FAA60
.set gUnk_080FAA60, gNonScriptText_0FAA60
	.include "build/assets/text-tables-0FAA60.s" @ slot 0xfaa60, 0x4

	.global gUnk_080FAA64
.set gUnk_080FAA64, gNonScriptText_0FAA64
	.include "build/assets/text-tables-0FAA64.s" @ slot 0xfaa64, 0x10

	.global gUnk_080FAA74
.set gUnk_080FAA74, gNonScriptText_0FAA74
	.include "build/assets/text-tables-0FAA74.s" @ slot 0xfaa74, 0x14

	.global gUnk_080FAA88
.set gUnk_080FAA88, gNonScriptText_0FAA88
	.include "build/assets/text-tables-0FAA88.s" @ slot 0xfaa88, 0x1c

	.global gUnk_080FAAA4
.set gUnk_080FAAA4, gNonScriptText_0FAAA4
	.include "build/assets/text-tables-0FAAA4.s" @ slot 0xfaaa4, 0x28

	.global gUnk_080FAACC
.set gUnk_080FAACC, gNonScriptText_0FAACC
	.include "build/assets/text-tables-0FAACC.s" @ slot 0xfaacc, 0x14

	.global gUnk_080FAAE0
.set gUnk_080FAAE0, gNonScriptText_0FAAE0
	.include "build/assets/text-tables-0FAAE0.s" @ slot 0xfaae0, 0x1c

	.global gUnk_080FAAFC
.set gUnk_080FAAFC, gNonScriptText_0FAAFC
	.include "build/assets/text-tables-0FAAFC.s" @ slot 0xfaafc, 0x98

	.global gUnk_080FAB94
.set gUnk_080FAB94, gNonScriptText_0FAB94
	.include "build/assets/text-tables-0FAB94.s" @ slot 0xfab94, 0x4c

	.global gUnk_080FABE0
.set gUnk_080FABE0, gNonScriptText_0FABE0
	.include "build/assets/text-tables-0FABE0.s" @ slot 0xfabe0, 0x44

	.global gUnk_080FAC24
.set gUnk_080FAC24, gNonScriptText_0FAC24
	.include "build/assets/text-tables-0FAC24.s" @ slot 0xfac24, 0x68

	.global gUnk_080FAC8C
.set gUnk_080FAC8C, gNonScriptText_0FAC8C
	.include "build/assets/text-tables-0FAC8C.s" @ slot 0xfac8c, 0x7c

	.global gUnk_080FAD08
.set gUnk_080FAD08, gNonScriptText_0FAD08
	.include "build/assets/text-tables-0FAD08.s" @ slot 0xfad08, 0x18

	.global gUnk_080FAD20
.set gUnk_080FAD20, gNonScriptText_0FAD20
	.include "build/assets/text-tables-0FAD20.s" @ slot 0xfad20, 0x8

	.global gUnk_080FAD28
.set gUnk_080FAD28, gNonScriptText_0FAD28
	.include "build/assets/text-tables-0FAD28.s" @ slot 0xfad28, 0xc

	.global gUnk_080FAD34
.set gUnk_080FAD34, gNonScriptText_0FAD34
	.include "build/assets/text-tables-0FAD34.s" @ slot 0xfad34, 0x1c

	.global gUnk_080FAD50
.set gUnk_080FAD50, gNonScriptText_0FAD50
	.include "build/assets/text-tables-0FAD50.s" @ slot 0xfad50, 0x44

	.global gUnk_080FAD94
.set gUnk_080FAD94, gNonScriptText_0FAD94
	.include "build/assets/text-tables-0FAD94.s" @ slot 0xfad94, 0x48

	.global gUnk_080FADDC
.set gUnk_080FADDC, gNonScriptText_0FADDC
	.include "build/assets/text-tables-0FADDC.s" @ slot 0xfaddc, 0x24

	.global gUnk_080FAE00
.set gUnk_080FAE00, gNonScriptText_0FAE00
	.include "build/assets/text-tables-0FAE00.s" @ slot 0xfae00, 0x6a

	.global gHorseRaceBettingGlyphCodes
gHorseRaceBettingGlyphCodes:
	.2byte '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', ' ', 'x', 'G'
	.2byte 'Y', 'o', 'u', 'r', ' ', 'm', 'e', 'd', 'a', 'l', 's', 0

	.global gHorseRaceBettingTableHeader
gHorseRaceBettingTableHeader:
	.asciz "Race  Winning Ticket    "
	.zero 3

	.global gHorseRaceEnterLabel
gHorseRaceEnterLabel:
	.asciz "   Enter"
	.zero 3

	.global gHorseRaceMedalsToWinLabel
gHorseRaceMedalsToWinLabel:
	.asciz "  Medals to Win     "
	.zero 3
	.include "build/assets/text-tables-0FAEDC.s" @ slot 0xfaedc, 0xec

	.global gUnk_080FAFC8
gUnk_080FAFC8:
	.include "build/assets/text-tables-0FAFC8.s" @ slot 0xfafc8, 0x38

	.macro medal_prize name, price
.Lmedal_prize_name\@:
	.asciz "\name"
	.if (. - .Lmedal_prize_name\@) > 16
	.error "Medal prize name exceeds its 16-byte field including the terminator"
	.endif
	.space 16 - (. - .Lmedal_prize_name\@)
	.2byte \price, 0
	.endm

	.global gMedalExchangePrizes
gMedalExchangePrizes:
	medal_prize "Jewel of Truth", 1000
	medal_prize "Power Berry", 900
	medal_prize "Facial Pack", 42
	medal_prize "Skin Lotion", 35
	medal_prize "Sunblock", 30
	medal_prize "Necklace", 20
	medal_prize "Broach", 18
	medal_prize "Diamond", 14
	medal_prize "Truffle", 10
	medal_prize "Adamantite", 4
	medal_prize "Dress", 250
	medal_prize "Perfume", 150
	.purgem medal_prize

	.global gMedalExchangePrizeItemIds
gMedalExchangePrizeItemIds:
	.2byte 0x27 @ Jewel of Truth
	.2byte 0x00 @ Power Berry
	.2byte 0x56 @ Facial Pack
	.2byte 0x57 @ Skin Lotion
	.2byte 0x58 @ Sunblock
	.2byte 0x2d @ Necklace
	.2byte 0x2f @ Broach
	.2byte 0x1d @ Diamond
	.2byte 0x2e @ Truffle
	.2byte 0x17 @ Adamantite
	.2byte 0x55 @ Dress
	.2byte 0x51 @ Perfume

	.global gAskToExchangeMedals
.set gAskToExchangeMedals, gNonScriptText_0FB108
	.include "build/assets/text-tables-0FB108.s" @ slot 0xfb108, 0x18

	.global gMedalDialogueYes
.set gMedalDialogueYes, gNonScriptText_0FB120
	.include "build/assets/text-tables-0FB120.s" @ slot 0xfb120, 0x4

	.global gMedalDialogueNo
.set gMedalDialogueNo, gNonScriptText_0FB124
	.include "build/assets/text-tables-0FB124.s" @ slot 0xfb124, 0x4

	.global gMedalExchangeFarewell
.set gMedalExchangeFarewell, gNonScriptText_0FB128
	.include "build/assets/text-tables-0FB128.s" @ slot 0xfb128, 0x18

	.global gMedalExchangeKeepBrowsing
.set gMedalExchangeKeepBrowsing, gNonScriptText_0FB140
	.include "build/assets/text-tables-0FB140.s" @ slot 0xfb140, 0x18

	.global gConfirmMedalExchangePrize
.set gConfirmMedalExchangePrize, gNonScriptText_0FB158
	.include "build/assets/text-tables-0FB158.s" @ slot 0xfb158, 0xc

	.global gMedalExchangeLeaving
.set gMedalExchangeLeaving, gNonScriptText_0FB164
	.include "build/assets/text-tables-0FB164.s" @ slot 0xfb164, 0x18

	.global gMedalExchangeNotEnoughMedals
.set gMedalExchangeNotEnoughMedals, gNonScriptText_0FB17C
	.include "build/assets/text-tables-0FB17C.s" @ slot 0xfb17c, 0x2a

	.global gUnk_080FB1A6
.set gUnk_080FB1A6, gNonScriptText_0FB1A6
	.include "build/assets/text-tables-0FB1A6.s" @ slot 0xfb1a6, 0x3e

	.global gUnk_080FB1E4
gUnk_080FB1E4:
	.include "build/assets/graphics-rest-table.s"

	.global gChildhoodMemorySpeakerMother
.set gChildhoodMemorySpeakerMother, gNonScriptText_0FB234
	.include "build/assets/text-tables-0FB234.s" @ slot 0xfb234, 0x8

	.global gChildhoodMemoryTripOpening
.set gChildhoodMemoryTripOpening, gNonScriptText_0FB23C
	.include "build/assets/text-tables-0FB23C.s" @ slot 0xfb23c, 0x40

	.global gChildhoodMemorySpeakerFather
.set gChildhoodMemorySpeakerFather, gNonScriptText_0FB27C
	.include "build/assets/text-tables-0FB27C.s" @ slot 0xfb27c, 0x8

	.global gChildhoodMemoryFishingInvite
.set gChildhoodMemoryFishingInvite, gNonScriptText_0FB284
	.include "build/assets/text-tables-0FB284.s" @ slot 0xfb284, 0x4c

	.global gChildhoodMemoryLostChild
.set gChildhoodMemoryLostChild, gNonScriptText_0FB2D0
	.include "build/assets/text-tables-0FB2D0.s" @ slot 0xfb2d0, 0x24

	.global gChildhoodMemoryLostChildReaction
gChildhoodMemoryLostChildReaction:
	.include "build/assets/text-tables-0FB2F4.s" @ slot 0xfb2f4, 0xc

	.global gChildhoodMemorySpeakerOldMan
.set gChildhoodMemorySpeakerOldMan, gNonScriptText_0FB300
	.include "build/assets/text-tables-0FB300.s" @ slot 0xfb300, 0x8

	.global gChildhoodMemoryFoundChild
gChildhoodMemoryFoundChild:
	.include "build/assets/text-tables-0FB308.s" @ slot 0xfb308, 0x90

	.global gChildhoodMemoryThankYou
.set gChildhoodMemoryThankYou, gNonScriptText_0FB398
	.include "build/assets/text-tables-0FB398.s" @ slot 0xfb398, 0x34

	.global gChildhoodMemoryCountryTrip
.set gChildhoodMemoryCountryTrip, gNonScriptText_0FB3CC
	.include "build/assets/text-tables-0FB3CC.s" @ slot 0xfb3cc, 0x54

	.global gChildhoodMemoryFarmInvite
.set gChildhoodMemoryFarmInvite, gNonScriptText_0FB420
	.include "build/assets/text-tables-0FB420.s" @ slot 0xfb420, 0x4c

	.global gChildhoodMemoryFarmInviteReaction
.set gChildhoodMemoryFarmInviteReaction, gNonScriptText_0FB46C
	.include "build/assets/text-tables-0FB46C.s" @ slot 0xfb46c, 0x18

	.global gChildhoodMemoryWelcomeToFarm
.set gChildhoodMemoryWelcomeToFarm, gNonScriptText_0FB484
	.include "build/assets/text-tables-0FB484.s" @ slot 0xfb484, 0x50

	.global gChildhoodMemoryFarmPlay
gChildhoodMemoryFarmPlay:
	.include "build/assets/text-tables-0FB4D4.s" @ slot 0xfb4d4, 0x48

	.global gChildhoodMemorySpeakerUnseenGirl
.set gChildhoodMemorySpeakerUnseenGirl, gNonScriptText_0FB51C
	.include "build/assets/text-tables-0FB51C.s" @ slot 0xfb51c, 0x4

	.global gChildhoodMemoryCallingOut
.set gChildhoodMemoryCallingOut, gNonScriptText_0FB520
	.include "build/assets/text-tables-0FB520.s" @ slot 0xfb520, 0x14

	.global gChildhoodMemorySurprise
gChildhoodMemorySurprise:
	.incbin "baserom.gba", 0xFB534, 0x8

	.global gChildhoodMemorySpeakerGirl
.set gChildhoodMemorySpeakerGirl, gNonScriptText_0FB53C
	.include "build/assets/text-tables-0FB53C.s" @ slot 0xfb53c, 0x8

	.global gChildhoodMemoryCheckingOnChild
.set gChildhoodMemoryCheckingOnChild, gNonScriptText_0FB544
	.include "build/assets/text-tables-0FB544.s" @ slot 0xfb544, 0x34

	.global gChildhoodMemoryPlayInvite
.set gChildhoodMemoryPlayInvite, gNonScriptText_0FB578
	.include "build/assets/text-tables-0FB578.s" @ slot 0xfb578, 0x5c

	.global gChildhoodMemoryTellMeAboutYourself
gChildhoodMemoryTellMeAboutYourself:
	.include "build/assets/text-tables-0FB5D4.s" @ slot 0xfb5d4, 0x60

	.global gChildhoodMemoryFarmFarewell
.set gChildhoodMemoryFarmFarewell, gNonScriptText_0FB634
	.include "build/assets/text-tables-0FB634.s" @ slot 0xfb634, 0x8c

	.global gChildhoodMemoryLetterRequest
.set gChildhoodMemoryLetterRequest, gNonScriptText_0FB6C0
	.include "build/assets/text-tables-0FB6C0.s" @ slot 0xfb6c0, 0x50

	.global gChildhoodMemoryFarmAddress
gChildhoodMemoryFarmAddress:
	.include "build/assets/text-tables-0FB710.s" @ slot 0xfb710, 0x28

	.global gChildhoodMemoryLeavingReaction
.set gChildhoodMemoryLeavingReaction, gNonScriptText_0FB738
	.include "build/assets/text-tables-0FB738.s" @ slot 0xfb738, 0x1c

	.global gChildhoodMemoryPromiseToReturn
.set gChildhoodMemoryPromiseToReturn, gNonScriptText_0FB754
	.include "build/assets/text-tables-0FB754.s" @ slot 0xfb754, 0x4c

	.global gChildhoodMemoryMadeAFriend
.set gChildhoodMemoryMadeAFriend, gNonScriptText_0FB7A0
	.include "build/assets/text-tables-0FB7A0.s" @ slot 0xfb7a0, 0x50

	.global gChildhoodMemoryWaitingForLetter
.set gChildhoodMemoryWaitingForLetter, gNonScriptText_0FB7F0
	.include "build/assets/text-tables-0FB7F0.s" @ slot 0xfb7f0, 0x34

	@ Keep the original byte slots; report tile widths are set by the callers.
	.macro farm_report_text symbol, slot_bytes, value
	.global \symbol
\symbol:
	.asciz "\value"
	.if (. - \symbol) > \slot_bytes
	.error "Farm report text exceeds its byte slot including the terminator"
	.elseif (. - \symbol) < \slot_bytes
	.space \slot_bytes - (. - \symbol)
	.endif
	.endm

	farm_report_text gFarmReportPropertySuffix, 12, " Property "
	farm_report_text gFarmReportBlankLabel, 4, "  "
	farm_report_text gFarmReportGoldSuffix, 4, "G "
	farm_report_text gLivestockReportHealthyLabel, 12, "Healthy "
	farm_report_text gLivestockReportUnhappyLabel, 12, "Unhappy "
	farm_report_text gLivestockReportSickLabel, 12, "Sick    "
	farm_report_text gLivestockReportSpringLabel, 8, "Spring"
	farm_report_text gLivestockReportSummerLabel, 8, "Summer"
	farm_report_text gLivestockReportFallLabel, 8, "Fall  "
	farm_report_text gLivestockReportWinterLabel, 8, "Winter"
	farm_report_text gLivestockReportYearAgeSuffix, 4, "yr"
	farm_report_text gChickenReportTitle, 20, "List of Chickens"
	farm_report_text gCowReportTitle, 16, "List of Cattle"
	farm_report_text gSheepReportTitle, 16, "List of Sheep "
	farm_report_text gHarvestSpriteReportTitle, 20, "Harvest Sprites "
	farm_report_text gFarmReportDaySuffix, 4, "D "
	farm_report_text gHarvestSpriteReportDaysLeftLabel, 8, "left"
	farm_report_text gHarvestSpriteReportWorkLabel, 12, "work    "
	farm_report_text gHarvestSpriteReportNotAssignedLabel, 16, "N/A         "

	.purgem farm_report_text

	.global gUnk_080FB8F0
.set gUnk_080FB8F0, gNonScriptText_0FB8F0
	.include "build/assets/text-tables-0FB8F0.s" @ slot 0xfb8f0, 0x14

	.global gUnk_080FB904
.set gUnk_080FB904, gNonScriptText_0FB904
	.include "build/assets/text-tables-0FB904.s" @ slot 0xfb904, 0x4

	.global gUnk_080FB908
.set gUnk_080FB908, gNonScriptText_0FB908
	.include "build/assets/text-tables-0FB908.s" @ slot 0xfb908, 0x4

	.global gUnk_080FB90C
.set gUnk_080FB90C, gNonScriptText_0FB90C
	.include "build/assets/text-tables-0FB90C.s" @ slot 0xfb90c, 0x8

	.global gUnk_080FB914
.set gUnk_080FB914, gNonScriptText_0FB914
	.include "build/assets/text-tables-0FB914.s" @ slot 0xfb914, 0x8

	.global gUnk_080FB91C
.set gUnk_080FB91C, gNonScriptText_0FB91C
	.include "build/assets/text-tables-0FB91C.s" @ slot 0xfb91c, 0xc

	.global gUnk_080FB928
.set gUnk_080FB928, gNonScriptText_0FB928
	.include "build/assets/text-tables-0FB928.s" @ slot 0xfb928, 0x14

	.global gUnk_080FB93C
.set gUnk_080FB93C, gNonScriptText_0FB93C
	.include "build/assets/text-tables-0FB93C.s" @ slot 0xfb93c, 0x8

	.global gUnk_080FB944
.set gUnk_080FB944, gNonScriptText_0FB944
	.include "build/assets/text-tables-0FB944.s" @ slot 0xfb944, 0xc

	.global gUnk_080FB950
.set gUnk_080FB950, gNonScriptText_0FB950
	.include "build/assets/text-tables-0FB950.s" @ slot 0xfb950, 0x16

	.global gUnk_080FB966
.set gUnk_080FB966, gNonScriptText_0FB966
	.include "build/assets/text-tables-0FB966.s" @ slot 0xfb966, 0x16

	.global gUnk_080FB97C
.set gUnk_080FB97C, gNonScriptText_0FB97C
	.include "build/assets/text-tables-0FB97C.s" @ slot 0xfb97c, 0xc

	.global gUnk_080FB988
.set gUnk_080FB988, gNonScriptText_0FB988
	.include "build/assets/text-tables-0FB988.s" @ slot 0xfb988, 0xc

	.global gUnk_080FB994
.set gUnk_080FB994, gNonScriptText_0FB994
	.include "build/assets/text-tables-0FB994.s" @ slot 0xfb994, 0xc

	.global gUnk_080FB9A0
.set gUnk_080FB9A0, gNonScriptText_0FB9A0
	.include "build/assets/text-tables-0FB9A0.s" @ slot 0xfb9a0, 0x8

	.global gUnk_080FB9A8
.set gUnk_080FB9A8, gNonScriptText_0FB9A8
	.include "build/assets/text-tables-0FB9A8.s" @ slot 0xfb9a8, 0x8

	.global gUnk_080FB9B0
.set gUnk_080FB9B0, gNonScriptText_0FB9B0
	.include "build/assets/text-tables-0FB9B0.s" @ slot 0xfb9b0, 0x8

	.global gUnk_080FB9B8
.set gUnk_080FB9B8, gNonScriptText_0FB9B8
	.include "build/assets/text-tables-0FB9B8.s" @ slot 0xfb9b8, 0x8

	.global gUnk_080FB9C0
.set gUnk_080FB9C0, gNonScriptText_0FB9C0
	.include "build/assets/text-tables-0FB9C0.s" @ slot 0xfb9c0, 0x4

	.global gUnk_080FB9C4
.set gUnk_080FB9C4, gNonScriptText_0FB9C4
	.include "build/assets/text-tables-0FB9C4.s" @ slot 0xfb9c4, 0x4

	.global gUnk_080FB9C8
.set gUnk_080FB9C8, gNonScriptText_0FB9C8
	.include "build/assets/text-tables-0FB9C8.s" @ slot 0xfb9c8, 0x14

	.global gUnk_080FB9DC
.set gUnk_080FB9DC, gNonScriptText_0FB9DC
	.include "build/assets/text-tables-0FB9DC.s" @ slot 0xfb9dc, 0x4

	.global gUnk_080FB9E0
.set gUnk_080FB9E0, gNonScriptText_0FB9E0
	.include "build/assets/text-tables-0FB9E0.s" @ slot 0xfb9e0, 0x4

	.global gUnk_080FB9E4
.set gUnk_080FB9E4, gNonScriptText_0FB9E4
	.include "build/assets/text-tables-0FB9E4.s" @ slot 0xfb9e4, 0x10

	.global gUnk_080FB9F4
.set gUnk_080FB9F4, gNonScriptText_0FB9F4
	.include "build/assets/text-tables-0FB9F4.s" @ slot 0xfb9f4, 0x14

	.global gUnk_080FBA08
.set gUnk_080FBA08, gNonScriptText_0FBA08
	.include "build/assets/text-tables-0FBA08.s" @ slot 0xfba08, 0x34

	.global gUnk_080FBA3C
.set gUnk_080FBA3C, gNonScriptText_0FBA3C
	.include "build/assets/text-tables-0FBA3C.s" @ slot 0xfba3c, 0x34

	.global gUnk_080FBA70
.set gUnk_080FBA70, gNonScriptText_0FBA70
	.include "build/assets/text-tables-0FBA70.s" @ slot 0xfba70, 0x38

	.global gUnk_080FBAA8
.set gUnk_080FBAA8, gNonScriptText_0FBAA8
	.include "build/assets/text-tables-0FBAA8.s" @ slot 0xfbaa8, 0x38

	.global gUnk_080FBAE0
.set gUnk_080FBAE0, gNonScriptText_0FBAE0
	.include "build/assets/text-tables-0FBAE0.s" @ slot 0xfbae0, 0x34

	.global gUnk_080FBB14
.set gUnk_080FBB14, gNonScriptText_0FBB14
	.include "build/assets/text-tables-0FBB14.s" @ slot 0xfbb14, 0x38

	.global gUnk_080FBB4C
.set gUnk_080FBB4C, gNonScriptText_0FBB4C
	.include "build/assets/text-tables-0FBB4C.s" @ slot 0xfbb4c, 0x34

	.global gUnk_080FBB80
.set gUnk_080FBB80, gNonScriptText_0FBB80
	.include "build/assets/text-tables-0FBB80.s" @ slot 0xfbb80, 0x38

	.global gUnk_080FBBB8
.set gUnk_080FBBB8, gNonScriptText_0FBBB8
	.include "build/assets/text-tables-0FBBB8.s" @ slot 0xfbbb8, 0x34

	.global gUnk_080FBBEC
.set gUnk_080FBBEC, gNonScriptText_0FBBEC
	.include "build/assets/text-tables-0FBBEC.s" @ slot 0xfbbec, 0x2c

	.global gUnk_080FBC18
.set gUnk_080FBC18, gNonScriptText_0FBC18
	.include "build/assets/text-tables-0FBC18.s" @ slot 0xfbc18, 0x30

	.global gUnk_080FBC48
.set gUnk_080FBC48, gNonScriptText_0FBC48
	.include "build/assets/text-tables-0FBC48.s" @ slot 0xfbc48, 0x28

	.global gUnk_080FBC70
.set gUnk_080FBC70, gNonScriptText_0FBC70
	.include "build/assets/text-tables-0FBC70.s" @ slot 0xfbc70, 0x2c

	.global gUnk_080FBC9C
.set gUnk_080FBC9C, gNonScriptText_0FBC9C
	.include "build/assets/text-tables-0FBC9C.s" @ slot 0xfbc9c, 0x1c

	.global gUnk_080FBCB8
.set gUnk_080FBCB8, gNonScriptText_0FBCB8
	.include "build/assets/text-tables-0FBCB8.s" @ slot 0xfbcb8, 0x28

	.global gUnk_080FBCE0
.set gUnk_080FBCE0, gNonScriptText_0FBCE0
	.include "build/assets/text-tables-0FBCE0.s" @ slot 0xfbce0, 0x38

	.global gUnk_080FBD18
.set gUnk_080FBD18, gNonScriptText_0FBD18
	.include "build/assets/text-tables-0FBD18.s" @ slot 0xfbd18, 0x10

	.global gUnk_080FBD28
.set gUnk_080FBD28, gNonScriptText_0FBD28
	.include "build/assets/text-tables-0FBD28.s" @ slot 0xfbd28, 0x4

	.global gUnk_080FBD2C
.set gUnk_080FBD2C, gNonScriptText_0FBD2C
	.include "build/assets/text-tables-0FBD2C.s" @ slot 0xfbd2c, 0x4

	.global gUnk_080FBD30
.set gUnk_080FBD30, gNonScriptText_0FBD30
	.include "build/assets/text-tables-0FBD30.s" @ slot 0xfbd30, 0x64

	.global gUnk_080FBD94
gUnk_080FBD94:
	.incbin "baserom.gba", 0xFBD94, 0x10

	.global gUnk_080FBDA4
gUnk_080FBDA4:
	.incbin "baserom.gba", 0xFBDA4, 0x50

	.global gUnk_080FBDF4
gUnk_080FBDF4:
	.incbin "baserom.gba", 0xFBDF4, 0x30

	.global gUnk_080FBE24
gUnk_080FBE24:
	.incbin "baserom.gba", 0xFBE24, 0x20

	.global gUnk_080FBE44
gUnk_080FBE44:
	.incbin "baserom.gba", 0xFBE44, 0x20

	.global gUnk_080FBE64
gUnk_080FBE64:
	.incbin "baserom.gba", 0xFBE64, 0x3

	.global gUnk_080FBE67
gUnk_080FBE67:
	.incbin "baserom.gba", 0xFBE67, 0x15

	.global gUnk_080FBE7C
.set gUnk_080FBE7C, gNonScriptText_0FBE7C
	.include "build/assets/text-tables-0FBE7C.s" @ slot 0xfbe7c, 0x10

	.global gUnk_080FBE8C
.set gUnk_080FBE8C, gNonScriptText_0FBE8C
	.include "build/assets/text-tables-0FBE8C.s" @ slot 0xfbe8c, 0x4

	.global gUnk_080FBE90
.set gUnk_080FBE90, gNonScriptText_0FBE90
	.include "build/assets/text-tables-0FBE90.s" @ slot 0xfbe90, 0xc

	.global gUnk_080FBE9C
.set gUnk_080FBE9C, gNonScriptText_0FBE9C
	.include "build/assets/text-tables-0FBE9C.s" @ slot 0xfbe9c, 0x8

	.global gUnk_080FBEA4
.set gUnk_080FBEA4, gNonScriptText_0FBEA4
	.include "build/assets/text-tables-0FBEA4.s" @ slot 0xfbea4, 0x10

	.global gUnk_080FBEB4
.set gUnk_080FBEB4, gNonScriptText_0FBEB4
	.include "build/assets/text-tables-0FBEB4.s" @ slot 0xfbeb4, 0xc

	.global gUnk_080FBEC0
.set gUnk_080FBEC0, gNonScriptText_0FBEC0
	.include "build/assets/text-tables-0FBEC0.s" @ slot 0xfbec0, 0x8

	.global gUnk_080FBEC8
.set gUnk_080FBEC8, gNonScriptText_0FBEC8
	.include "build/assets/text-tables-0FBEC8.s" @ slot 0xfbec8, 0x4

	.global gUnk_080FBECC
.set gUnk_080FBECC, gNonScriptText_0FBECC
	.include "build/assets/text-tables-0FBECC.s" @ slot 0xfbecc, 0x8

	.global gUnk_080FBED4
.set gUnk_080FBED4, gNonScriptText_0FBED4
	.include "build/assets/text-tables-0FBED4.s" @ slot 0xFBED4, 0x4

	.global gUnk_080FBED8
.set gUnk_080FBED8, gNonScriptText_0FBED8
	.include "build/assets/text-tables-0FBED8.s" @ slot 0xfbed8, 0x8

	.global gUnk_080FBEE0
.set gUnk_080FBEE0, gNonScriptText_0FBEE0
	.include "build/assets/text-tables-0FBEE0.s" @ slot 0xfbee0, 0x1c

	.global gUnk_080FBEFC
.set gUnk_080FBEFC, gNonScriptText_0FBEFC
	.include "build/assets/text-tables-0FBEFC.s" @ slot 0xfbefc, 0xc

	.global gUnk_080FBF08
.set gUnk_080FBF08, gNonScriptText_0FBF08
	.include "build/assets/text-tables-0FBF08.s" @ slot 0xfbf08, 0x14

	.global gUnk_080FBF1C
.set gUnk_080FBF1C, gNonScriptText_0FBF1C
	.include "build/assets/text-tables-0FBF1C.s" @ slot 0xfbf1c, 0xc

	.global gUnk_080FBF28
.set gUnk_080FBF28, gNonScriptText_0FBF28
	.include "build/assets/text-tables-0FBF28.s" @ slot 0xfbf28, 0xc

	.global gUnk_080FBF34
.set gUnk_080FBF34, gNonScriptText_0FBF34
	.include "build/assets/text-tables-0FBF34.s" @ slot 0xfbf34, 0x8

	.global gUnk_080FBF3C
.set gUnk_080FBF3C, gNonScriptText_0FBF3C
	.include "build/assets/text-tables-0FBF3C.s" @ slot 0xfbf3c, 0x1c

	.global gUnk_080FBF58
.set gUnk_080FBF58, gNonScriptText_0FBF58
	.include "build/assets/text-tables-0FBF58.s" @ slot 0xfbf58, 0x10

	.global gUnk_080FBF68
.set gUnk_080FBF68, gNonScriptText_0FBF68
	.include "build/assets/text-tables-0FBF68.s" @ slot 0xfbf68, 0xc

	.global gUnk_080FBF74
.set gUnk_080FBF74, gNonScriptText_0FBF74
	.include "build/assets/text-tables-0FBF74.s" @ slot 0xfbf74, 0xc

	.global gUnk_080FBF80
.set gUnk_080FBF80, gNonScriptText_0FBF80
	.include "build/assets/text-tables-0FBF80.s" @ slot 0xfbf80, 0x4

	.global gUnk_080FBF84
.set gUnk_080FBF84, gNonScriptText_0FBF84
	.include "build/assets/text-tables-0FBF84.s" @ slot 0xfbf84, 0x1c

	.global gUnk_080FBFA0
.set gUnk_080FBFA0, gNonScriptText_0FBFA0
	.include "build/assets/text-tables-0FBFA0.s" @ slot 0xfbfa0, 0xc

	.global gUnk_080FBFAC
.set gUnk_080FBFAC, gNonScriptText_0FBFAC
	.include "build/assets/text-tables-0FBFAC.s" @ slot 0xfbfac, 0x8

	.global gUnk_080FBFB4
.set gUnk_080FBFB4, gNonScriptText_0FBFB4
	.include "build/assets/text-tables-0FBFB4.s" @ slot 0xfbfb4, 0x8

	.global gUnk_080FBFBC
.set gUnk_080FBFBC, gNonScriptText_0FBFBC
	.include "build/assets/text-tables-0FBFBC.s" @ slot 0xfbfbc, 0x8

	.global gUnk_080FBFC4
.set gUnk_080FBFC4, gNonScriptText_0FBFC4
	.include "build/assets/text-tables-0FBFC4.s" @ slot 0xfbfc4, 0x4

	.global gUnk_080FBFC8
.set gUnk_080FBFC8, gNonScriptText_0FBFC8
	.include "build/assets/text-tables-0FBFC8.s" @ slot 0xfbfc8, 0x4

	.global gUnk_080FBFCC
.set gUnk_080FBFCC, gNonScriptText_0FBFCC
	.include "build/assets/text-tables-0FBFCC.s" @ slot 0xfbfcc, 0x1c

	.global gUnk_080FBFE8
.set gUnk_080FBFE8, gNonScriptText_0FBFE8
	.include "build/assets/text-tables-0FBFE8.s" @ slot 0xfbfe8, 0x8

	.global gUnk_080FBFF0
.set gUnk_080FBFF0, gNonScriptText_0FBFF0
	.include "build/assets/text-tables-0FBFF0.s" @ slot 0xfbff0, 0x18

	.global gUnk_080FC008
.set gUnk_080FC008, gNonScriptText_0FC008
	.include "build/assets/text-tables-0FC008.s" @ slot 0xfc008, 0x1c

	.global gUnk_080FC024
gUnk_080FC024:
	.incbin "baserom.gba", 0xFC024, 0x42

	.global gUnk_080FC066
gUnk_080FC066:
	.incbin "baserom.gba", 0xFC066, 0x1C

	.global gUnk_080FC082
.set gUnk_080FC082, gNonScriptText_0FC082
	.include "build/assets/text-tables-0FC082.s" @ slot 0xfc082, 0x432

	.global gUnk_080FC4B4
gUnk_080FC4B4:
	.incbin "baserom.gba", 0xFC4B4, 0x20E

	.global gUnk_080FC6C2
gUnk_080FC6C2:
	.incbin "baserom.gba", 0xFC6C2, 0xA

	.global gUnk_080FC6CC
.set gUnk_080FC6CC, gNonScriptText_0FC6CC
	.include "build/assets/text-tables-0FC6CC.s" @ slot 0xFC6CC, 0x8

	.global gUnk_080FC6D4
.set gUnk_080FC6D4, gNonScriptText_0FC6D4
	.include "build/assets/text-tables-0FC6D4.s" @ slot 0xFC6D4, 0x14

	.global gUnk_080FC6E8
.set gUnk_080FC6E8, gNonScriptText_0FC6E8
	.include "build/assets/text-tables-0FC6E8.s" @ slot 0xFC6E8, 0x72C

	.global gUnk_080FCE14
gUnk_080FCE14:
	.include "build/assets/text-tables-0FCE14.s" @ slot 0xfce14, 0x26c

	.global gUnk_080FD080
gUnk_080FD080:
	.incbin "baserom.gba", 0xFD080, 0x14

	.global gUnk_080FD094
gUnk_080FD094:
	.incbin "baserom.gba", 0xFD094, 0x14

	.global gUnk_080FD0A8
gUnk_080FD0A8:
	.incbin "baserom.gba", 0xFD0A8, 0x2F8

	.global gUnk_080FD3A0
gUnk_080FD3A0:
	.incbin "baserom.gba", 0xFD3A0, 0x1A0

	.global gUnk_080FD540
gUnk_080FD540:
	.incbin "baserom.gba", 0xFD540, 0x8

	.global gUnk_080FD548
gUnk_080FD548:
	.incbin "baserom.gba", 0xFD548, 0x8

	.global gUnk_080FD550
.set gUnk_080FD550, gNonScriptText_0FD550
	.include "build/assets/text-tables-0FD550.s" @ slot 0xfd550, 0x3d0

	.global gUnk_080FD920
gUnk_080FD920:
	.incbin "baserom.gba", 0xFD920, 0x20

	.global gUnk_080FD940
.set gUnk_080FD940, gNonScriptText_0FD940
	.include "build/assets/text-tables-0FD940.s" @ slot 0xfd940, 0x24

	.global gUnk_080FD964
.set gUnk_080FD964, gNonScriptText_0FD964
	.include "build/assets/text-tables-0FD964.s" @ slot 0xFD964, 0x24

	.global gUnk_080FD988
gUnk_080FD988:
	.include "build/assets/text-tables-0FD988.s" @ slot 0xFD988, 0x64

	.global gUnk_080FD9EC
.set gUnk_080FD9EC, gNonScriptText_0FD9EC
	.include "build/assets/text-tables-0FD9EC.s" @ slot 0xFD9EC, 0x4

	.global gUnk_080FD9F0
.set gUnk_080FD9F0, gNonScriptText_0FD9F0
	.include "build/assets/text-tables-0FD9F0.s" @ slot 0xFD9F0, 0xC

	.global gUnk_080FD9FC
.set gUnk_080FD9FC, gNonScriptText_0FD9FC
	.include "build/assets/text-tables-0FD9FC.s" @ slot 0xFD9FC, 0x14

	.global gUnk_080FDA10
.set gUnk_080FDA10, gNonScriptText_0FDA10
	.include "build/assets/text-tables-0FDA10.s" @ slot 0xFDA10, 0x10

	.global gUnk_080FDA20
.set gUnk_080FDA20, gNonScriptText_0FDA20
	.include "build/assets/text-tables-0FDA20.s" @ slot 0xFDA20, 0x4

	.global gUnk_080FDA24
.set gUnk_080FDA24, gNonScriptText_0FDA24
	.include "build/assets/text-tables-0FDA24.s" @ slot 0xFDA24, 0x1C

	.global gUnk_080FDA40
.set gUnk_080FDA40, gNonScriptText_0FDA40
	.include "build/assets/text-tables-0FDA40.s" @ slot 0xFDA40, 0x8

	.global gUnk_080FDA48
.set gUnk_080FDA48, gNonScriptText_0FDA48
	.include "build/assets/text-tables-0FDA48.s" @ slot 0xFDA48, 0x8

	.global gUnk_080FDA50
.set gUnk_080FDA50, gNonScriptText_0FDA50
	.include "build/assets/text-tables-0FDA50.s" @ slot 0xFDA50, 0x8

	.global gUnk_080FDA58
.set gUnk_080FDA58, gNonScriptText_0FDA58
	.include "build/assets/text-tables-0FDA58.s" @ slot 0xFDA58, 0x8

	.global gUnk_080FDA60
.set gUnk_080FDA60, gNonScriptText_0FDA60
	.include "build/assets/text-tables-0FDA60.s" @ slot 0xFDA60, 0x18

	.global gUnk_080FDA78
.set gUnk_080FDA78, gNonScriptText_0FDA78
	.include "build/assets/text-tables-0FDA78.s" @ slot 0xFDA78, 0x4

	.global gUnk_080FDA7C
.set gUnk_080FDA7C, gNonScriptText_0FDA7C
	.include "build/assets/text-tables-0FDA7C.s" @ slot 0xfda7c, 0x2c

	.global gUnk_080FDAA8
.set gUnk_080FDAA8, gNonScriptText_0FDAA8
	.include "build/assets/text-tables-0FDAA8.s" @ slot 0xfdaa8, 0x2c

	.global gUnk_080FDAD4
.set gUnk_080FDAD4, gNonScriptText_0FDAD4
	.include "build/assets/text-tables-0FDAD4.s" @ slot 0xFDAD4, 0x8

	.global gUnk_080FDADC
.set gUnk_080FDADC, gNonScriptText_0FDADC
	.include "build/assets/text-tables-0FDADC.s" @ slot 0xfdadc, 0x30

	.global gUnk_080FDB0C
.set gUnk_080FDB0C, gNonScriptText_0FDB0C
	.include "build/assets/text-tables-0FDB0C.s" @ slot 0xfdb0c, 0x2c

	.global gUnk_080FDB38
.set gUnk_080FDB38, gNonScriptText_0FDB38
	.include "build/assets/text-tables-0FDB38.s" @ slot 0xfdb38, 0x34

	.global gUnk_080FDB6C
.set gUnk_080FDB6C, gNonScriptText_0FDB6C
	.include "build/assets/text-tables-0FDB6C.s" @ slot 0xfdb6c, 0x30

	.global gUnk_080FDB9C
.set gUnk_080FDB9C, gNonScriptText_0FDB9C
	.include "build/assets/text-tables-0FDB9C.s" @ slot 0xfdb9c, 0x28

	.global gUnk_080FDBC4
.set gUnk_080FDBC4, gNonScriptText_0FDBC4
	.include "build/assets/text-tables-0FDBC4.s" @ slot 0xfdbc4, 0x24

	.global gUnk_080FDBE8
.set gUnk_080FDBE8, gNonScriptText_0FDBE8
	.include "build/assets/text-tables-0FDBE8.s" @ slot 0xFDBE8, 0x10

	.global gUnk_080FDBF8
.set gUnk_080FDBF8, gNonScriptText_0FDBF8
	.include "build/assets/text-tables-0FDBF8.s" @ slot 0xfdbf8, 0x4

	.global gUnk_080FDBFC
.set gUnk_080FDBFC, gNonScriptText_0FDBFC
	.include "build/assets/text-tables-0FDBFC.s" @ slot 0xfdbfc, 0x4

	.global gUnk_080FDC00
.set gUnk_080FDC00, gNonScriptText_0FDC00
	.include "build/assets/text-tables-0FDC00.s" @ slot 0xfdc00, 0x58

	.global gUnk_080FDC58
.set gUnk_080FDC58, gNonScriptText_0FDC58
	.include "build/assets/text-tables-0FDC58.s" @ slot 0xfdc58, 0x64

	.global gUnk_080FDCBC
.set gUnk_080FDCBC, gNonScriptText_0FDCBC
	.include "build/assets/text-tables-0FDCBC.s" @ slot 0xfdcbc, 0x48

	.global gUnk_080FDD04
.set gUnk_080FDD04, gNonScriptText_0FDD04
	.include "build/assets/text-tables-0FDD04.s" @ slot 0xfdd04, 0x18

	.global gUnk_080FDD1C
.set gUnk_080FDD1C, gNonScriptText_0FDD1C
	.include "build/assets/text-tables-0FDD1C.s" @ slot 0xfdd1c, 0x4c

	.global gUnk_080FDD68
.set gUnk_080FDD68, gNonScriptText_0FDD68
	.include "build/assets/text-tables-0FDD68.s" @ slot 0xfdd68, 0x1c

	.global gUnk_080FDD84
.set gUnk_080FDD84, gNonScriptText_0FDD84
	.include "build/assets/text-tables-0FDD84.s" @ slot 0xfdd84, 0x54

	.global gUnk_080FDDD8
gUnk_080FDDD8:
	.incbin "baserom.gba", 0xFDDD8, 0x68

	.global gUnk_080FDE40
.set gUnk_080FDE40, gNonScriptText_0FDE40
	.include "build/assets/text-tables-0FDE40.s" @ slot 0xfde40, 0x30

	.global gUnk_080FDE70
.set gUnk_080FDE70, gNonScriptText_0FDE70
	.include "build/assets/text-tables-0FDE70.s" @ slot 0xFDE70, 0x8

	.global gUnk_080FDE78
.set gUnk_080FDE78, gNonScriptText_0FDE78
	.include "build/assets/text-tables-0FDE78.s" @ slot 0xfde78, 0x34

	.global gUnk_080FDEAC
.set gUnk_080FDEAC, gNonScriptText_0FDEAC
	.include "build/assets/text-tables-0FDEAC.s" @ slot 0xfdeac, 0x18

	.global gUnk_080FDEC4
.set gUnk_080FDEC4, gNonScriptText_0FDEC4
	.include "build/assets/text-tables-0FDEC4.s" @ slot 0xfdec4, 0x18

	.global gUnk_080FDEDC
.set gUnk_080FDEDC, gNonScriptText_0FDEDC
	.include "build/assets/text-tables-0FDEDC.s" @ slot 0xfdedc, 0x1c

	.global gUnk_080FDEF8
.set gUnk_080FDEF8, gNonScriptText_0FDEF8
	.include "build/assets/text-tables-0FDEF8.s" @ slot 0xfdef8, 0x58

	.global gUnk_080FDF50
.set gUnk_080FDF50, gNonScriptText_0FDF50
	.include "build/assets/text-tables-0FDF50.s" @ slot 0xfdf50, 0x54

	.global gUnk_080FDFA4
gUnk_080FDFA4:
	.incbin "baserom.gba", 0xFDFA4, 0x40

	.global gUnk_080FDFE4
.set gUnk_080FDFE4, gNonScriptText_0FDFE4
	.include "build/assets/text-tables-0FDFE4.s" @ slot 0xfdfe4, 0x50

	.global gUnk_080FE034
.set gUnk_080FE034, gNonScriptText_0FE034
	.include "build/assets/text-tables-0FE034.s" @ slot 0xfe034, 0x1c

	.global gUnk_080FE050
gUnk_080FE050:
	.incbin "baserom.gba", 0xFE050, 0x20

	.global gUnk_080FE070
.set gUnk_080FE070, gNonScriptText_0FE070
	.include "build/assets/text-tables-0FE070.s" @ slot 0xfe070, 0x4c

	.global gUnk_080FE0BC
.set gUnk_080FE0BC, gNonScriptText_0FE0BC
	.include "build/assets/text-tables-0FE0BC.s" @ slot 0xFE0BC, 0x8

	.global gUnk_080FE0C4
.set gUnk_080FE0C4, gNonScriptText_0FE0C4
	.include "build/assets/text-tables-0FE0C4.s" @ slot 0xfe0c4, 0x48

	.global gUnk_080FE10C
.set gUnk_080FE10C, gNonScriptText_0FE10C
	.include "build/assets/text-tables-0FE10C.s" @ slot 0xfe10c, 0x28

	.global gUnk_080FE134
.set gUnk_080FE134, gNonScriptText_0FE134
	.include "build/assets/text-tables-0FE134.s" @ slot 0xfe134, 0x4c

	.global gUnk_080FE180
.set gUnk_080FE180, gNonScriptText_0FE180
	.include "build/assets/text-tables-0FE180.s" @ slot 0xfe180, 0x1c

	.global gUnk_080FE19C
.set gUnk_080FE19C, gNonScriptText_0FE19C
	.include "build/assets/text-tables-0FE19C.s" @ slot 0xfe19c, 0x4c

	.global gUnk_080FE1E8
.set gUnk_080FE1E8, gNonScriptText_0FE1E8
	.include "build/assets/text-tables-0FE1E8.s" @ slot 0xfe1e8, 0x50

	.global gUnk_080FE238
.set gUnk_080FE238, gNonScriptText_0FE238
	.include "build/assets/text-tables-0FE238.s" @ slot 0xfe238, 0xa0

	.global gUnk_080FE2D8
gUnk_080FE2D8:
	.incbin "baserom.gba", 0xFE2D8, 0xFC

	.global gUnk_080FE3D4
.set gUnk_080FE3D4, gNonScriptText_0FE3D4
	.include "build/assets/text-tables-0FE3D4.s" @ slot 0xfe3d4, 0x30

	.global gUnk_080FE404
.set gUnk_080FE404, gNonScriptText_0FE404
	.include "build/assets/text-tables-0FE404.s" @ slot 0xfe404, 0x44

	.global gUnk_080FE448
.set gUnk_080FE448, gNonScriptText_0FE448
	.include "build/assets/text-tables-0FE448.s" @ slot 0xfe448, 0x3c

	.global gUnk_080FE484
gUnk_080FE484:
	.incbin "baserom.gba", 0xFE484, 0x50

	.global gUnk_080FE4D4
.set gUnk_080FE4D4, gNonScriptText_0FE4D4
	.include "build/assets/text-tables-0FE4D4.s" @ slot 0xfe4d4, 0x38

	.global gUnk_080FE50C
.set gUnk_080FE50C, gNonScriptText_0FE50C
	.include "build/assets/text-tables-0FE50C.s" @ slot 0xfe50c, 0x34

	.global gUnk_080FE540
.set gUnk_080FE540, gNonScriptText_0FE540
	.include "build/assets/text-tables-0FE540.s" @ slot 0xFE540, 0x8

	.global gUnk_080FE548
.set gUnk_080FE548, gNonScriptText_0FE548
	.include "build/assets/text-tables-0FE548.s" @ slot 0xfe548, 0x80

	.global gUnk_080FE5C8
.set gUnk_080FE5C8, gNonScriptText_0FE5C8
	.include "build/assets/text-tables-0FE5C8.s" @ slot 0xfe5c8, 0x74

	.global gUnk_080FE63C
.set gUnk_080FE63C, gNonScriptText_0FE63C
	.include "build/assets/text-tables-0FE63C.s" @ slot 0xfe63c, 0x30

	.global gUnk_080FE66C
.set gUnk_080FE66C, gNonScriptText_0FE66C
	.include "build/assets/text-tables-0FE66C.s" @ slot 0xfe66c, 0x44

	.global gUnk_080FE6B0
.set gUnk_080FE6B0, gNonScriptText_0FE6B0
	.include "build/assets/text-tables-0FE6B0.s" @ slot 0xfe6b0, 0x34

	.global gUnk_080FE6E4
.set gUnk_080FE6E4, gNonScriptText_0FE6E4
	.include "build/assets/text-tables-0FE6E4.s" @ slot 0xfe6e4, 0x24

	.global gUnk_080FE708
.set gUnk_080FE708, gNonScriptText_0FE708
	.include "build/assets/text-tables-0FE708.s" @ slot 0xfe708, 0x38

	.global gUnk_080FE740
gUnk_080FE740:
	.incbin "baserom.gba", 0xFE740, 0x10

	.global gUnk_080FE750
.set gUnk_080FE750, gNonScriptText_0FE750
	.include "build/assets/text-tables-0FE750.s" @ slot 0xfe750, 0x50

	.global gUnk_080FE7A0
.set gUnk_080FE7A0, gNonScriptText_0FE7A0
	.include "build/assets/text-tables-0FE7A0.s" @ slot 0xFE7A0, 0x8

	.global gUnk_080FE7A8
.set gUnk_080FE7A8, gNonScriptText_0FE7A8
	.include "build/assets/text-tables-0FE7A8.s" @ slot 0xfe7a8, 0x38

	.global gUnk_080FE7E0
.set gUnk_080FE7E0, gNonScriptText_0FE7E0
	.include "build/assets/text-tables-0FE7E0.s" @ slot 0xfe7e0, 0x20

	.global gUnk_080FE800
.set gUnk_080FE800, gNonScriptText_0FE800
	.include "build/assets/text-tables-0FE800.s" @ slot 0xfe800, 0x2c

	.global gUnk_080FE82C
.set gUnk_080FE82C, gNonScriptText_0FE82C
	.include "build/assets/text-tables-0FE82C.s" @ slot 0xfe82c, 0x80

	.global gUnk_080FE8AC
.set gUnk_080FE8AC, gNonScriptText_0FE8AC
	.include "build/assets/text-tables-0FE8AC.s" @ slot 0xfe8ac, 0x14

	.global gUnk_080FE8C0
.set gUnk_080FE8C0, gNonScriptText_0FE8C0
	.include "build/assets/text-tables-0FE8C0.s" @ slot 0xfe8c0, 0x3c

	.global gUnk_080FE8FC
gUnk_080FE8FC:
	.incbin "baserom.gba", 0xFE8FC, 0x78

	.global gUnk_080FE974
.set gUnk_080FE974, gNonScriptText_0FE974
	.include "build/assets/text-tables-0FE974.s" @ slot 0xfe974, 0x14

	.global gUnk_080FE988
.set gUnk_080FE988, gNonScriptText_0FE988
	.include "build/assets/text-tables-0FE988.s" @ slot 0xfe988, 0x20

	.global gUnk_080FE9A8
.set gUnk_080FE9A8, gNonScriptText_0FE9A8
	.include "build/assets/text-tables-0FE9A8.s" @ slot 0xfe9a8, 0x24

	.global gUnk_080FE9CC
.set gUnk_080FE9CC, gNonScriptText_0FE9CC
	.include "build/assets/text-tables-0FE9CC.s" @ slot 0xFE9CC, 0x8

	.global gUnk_080FE9D4
.set gUnk_080FE9D4, gNonScriptText_0FE9D4
	.include "build/assets/text-tables-0FE9D4.s" @ slot 0xfe9d4, 0x2c

	.global gUnk_080FEA00
.set gUnk_080FEA00, gNonScriptText_0FEA00
	.include "build/assets/text-tables-0FEA00.s" @ slot 0xfea00, 0x4c

	.global gUnk_080FEA4C
.set gUnk_080FEA4C, gNonScriptText_0FEA4C
	.include "build/assets/text-tables-0FEA4C.s" @ slot 0xfea4c, 0x10

	.global gUnk_080FEA5C
.set gUnk_080FEA5C, gNonScriptText_0FEA5C
	.include "build/assets/text-tables-0FEA5C.s" @ slot 0xfea5c, 0x64

	.global gUnk_080FEAC0
.set gUnk_080FEAC0, gNonScriptText_0FEAC0
	.include "build/assets/text-tables-0FEAC0.s" @ slot 0xfeac0, 0xa0

	.global gUnk_080FEB60
gUnk_080FEB60:
	.incbin "baserom.gba", 0xFEB60, 0x8C

	.global gUnk_080FEBEC
.set gUnk_080FEBEC, gNonScriptText_0FEBEC
	.include "build/assets/text-tables-0FEBEC.s" @ slot 0xfebec, 0x28

	.global gUnk_080FEC14
.set gUnk_080FEC14, gNonScriptText_0FEC14
	.include "build/assets/text-tables-0FEC14.s" @ slot 0xfec14, 0x30

	.global gUnk_080FEC44
.set gUnk_080FEC44, gNonScriptText_0FEC44
	.include "build/assets/text-tables-0FEC44.s" @ slot 0xfec44, 0x148

	.global gUnk_080FED8C
gUnk_080FED8C:
	.incbin "baserom.gba", 0xFED8C, 0xDC

	.global gUnk_080FEE68
.set gUnk_080FEE68, gNonScriptText_0FEE68
	.include "build/assets/text-tables-0FEE68.s" @ slot 0xfee68, 0x70

	.global gUnk_080FEED8
.set gUnk_080FEED8, gNonScriptText_0FEED8
	.include "build/assets/text-tables-0FEED8.s" @ slot 0xfeed8, 0x6c

	.global gUnk_080FEF44
.set gUnk_080FEF44, gNonScriptText_0FEF44
	.include "build/assets/text-tables-0FEF44.s" @ slot 0xfef44, 0x34

	.global gUnk_080FEF78
.set gUnk_080FEF78, gNonScriptText_0FEF78
	.include "build/assets/text-tables-0FEF78.s" @ slot 0xfef78, 0x34

	.global gUnk_080FEFAC
.set gUnk_080FEFAC, gNonScriptText_0FEFAC
	.include "build/assets/text-tables-0FEFAC.s" @ slot 0xfefac, 0x94

	.global gUnk_080FF040
.set gUnk_080FF040, gNonScriptText_0FF040
	.include "build/assets/text-tables-0FF040.s" @ slot 0xff040, 0x11c

	.global gUnk_080FF15C
.set gUnk_080FF15C, gNonScriptText_0FF15C
	.include "build/assets/text-tables-0FF15C.s" @ slot 0xff15c, 0x1c

	.global gUnk_080FF178
.set gUnk_080FF178, gNonScriptText_0FF178
	.include "build/assets/text-tables-0FF178.s" @ slot 0xff178, 0x28

	.global gUnk_080FF1A0
.set gUnk_080FF1A0, gNonScriptText_0FF1A0
	.include "build/assets/text-tables-0FF1A0.s" @ slot 0xff1a0, 0x10

	.global gUnk_080FF1B0
.set gUnk_080FF1B0, gNonScriptText_0FF1B0
	.include "build/assets/text-tables-0FF1B0.s" @ slot 0xff1b0, 0x50

	.global gUnk_080FF200
.set gUnk_080FF200, gNonScriptText_0FF200
	.include "build/assets/text-tables-0FF200.s" @ slot 0xff200, 0x28

	.global gUnk_080FF228
.set gUnk_080FF228, gNonScriptText_0FF228
	.include "build/assets/text-tables-0FF228.s" @ slot 0xff228, 0x8

	.global gUnk_080FF230
.set gUnk_080FF230, gNonScriptText_0FF230
	.include "build/assets/text-tables-0FF230.s" @ slot 0xff230, 0x10

	.global gUnk_080FF240
.set gUnk_080FF240, gNonScriptText_0FF240
	.include "build/assets/text-tables-0FF240.s" @ slot 0xff240, 0x30

	.global gUnk_080FF270
.set gUnk_080FF270, gNonScriptText_0FF270
	.include "build/assets/text-tables-0FF270.s" @ slot 0xff270, 0x2c

	.global gUnk_080FF29C
.set gUnk_080FF29C, gNonScriptText_0FF29C
	.include "build/assets/text-tables-0FF29C.s" @ slot 0xff29c, 0x50

	.global gUnk_080FF2EC
.set gUnk_080FF2EC, gNonScriptText_0FF2EC
	.include "build/assets/text-tables-0FF2EC.s" @ slot 0xff2ec, 0x3bc

	.global gUnk_080FF6A8
gUnk_080FF6A8:
	.incbin "baserom.gba", 0xFF6A8, 0x190

	.global gUnk_080FF838
.set gUnk_080FF838, gNonScriptText_0FF838
	.include "build/assets/text-tables-0FF838.s" @ slot 0xFF838, 0x4

	.global gUnk_080FF83C
.set gUnk_080FF83C, gNonScriptText_0FF83C
	.include "build/assets/text-tables-0FF83C.s" @ slot 0xFF83C, 0x1C

	.global gUnk_080FF858
.set gUnk_080FF858, gNonScriptText_0FF858
	.include "build/assets/text-tables-0FF858.s" @ slot 0xff858, 0xec

	.global gUnk_080FF944
.set gUnk_080FF944, gNonScriptText_0FF944
	.include "build/assets/text-tables-0FF944.s" @ slot 0xff944, 0x24

	.global gUnk_080FF968
.set gUnk_080FF968, gNonScriptText_0FF968
	.include "build/assets/text-tables-0FF968.s" @ slot 0xff968, 0x30

	.global gUnk_080FF998
.set gUnk_080FF998, gNonScriptText_0FF998
	.include "build/assets/text-tables-0FF998.s" @ slot 0xff998, 0x20

	.global gUnk_080FF9B8
.set gUnk_080FF9B8, gNonScriptText_0FF9B8
	.include "build/assets/text-tables-0FF9B8.s" @ slot 0xff9b8, 0x14

	.global gUnk_080FF9CC
.set gUnk_080FF9CC, gNonScriptText_0FF9CC
	.include "build/assets/text-tables-0FF9CC.s" @ slot 0xff9cc, 0x28

	.global gUnk_080FF9F4
.set gUnk_080FF9F4, gNonScriptText_0FF9F4
	.include "build/assets/text-tables-0FF9F4.s" @ slot 0xff9f4, 0x30

	.global gUnk_080FFA24
.set gUnk_080FFA24, gNonScriptText_0FFA24
	.include "build/assets/text-tables-0FFA24.s" @ slot 0xffa24, 0x4c

	.global gUnk_080FFA70
.set gUnk_080FFA70, gNonScriptText_0FFA70
	.include "build/assets/text-tables-0FFA70.s" @ slot 0xffa70, 0x4c

	.global gUnk_080FFABC
.set gUnk_080FFABC, gNonScriptText_0FFABC
	.include "build/assets/text-tables-0FFABC.s" @ slot 0xffabc, 0x10

	.global gUnk_080FFACC
.set gUnk_080FFACC, gNonScriptText_0FFACC
	.include "build/assets/text-tables-0FFACC.s" @ slot 0xffacc, 0x8

	.global gUnk_080FFAD4
.set gUnk_080FFAD4, gNonScriptText_0FFAD4
	.include "build/assets/text-tables-0FFAD4.s" @ slot 0xffad4, 0xc

	.global gUnk_080FFAE0
.set gUnk_080FFAE0, gNonScriptText_0FFAE0
	.include "build/assets/text-tables-0FFAE0.s" @ slot 0xffae0, 0x8

	.global gUnk_080FFAE8
.set gUnk_080FFAE8, gNonScriptText_0FFAE8
	.include "build/assets/text-tables-0FFAE8.s" @ slot 0xffae8, 0x10

	.global gUnk_080FFAF8
.set gUnk_080FFAF8, gNonScriptText_0FFAF8
	.include "build/assets/text-tables-0FFAF8.s" @ slot 0xffaf8, 0x34

	.global gUnk_080FFB2C
.set gUnk_080FFB2C, gNonScriptText_0FFB2C
	.include "build/assets/text-tables-0FFB2C.s" @ slot 0xffb2c, 0x10

	.global gUnk_080FFB3C
.set gUnk_080FFB3C, gNonScriptText_0FFB3C
	.include "build/assets/text-tables-0FFB3C.s" @ slot 0xffb3c, 0x24

	.global gUnk_080FFB60
.set gUnk_080FFB60, gNonScriptText_0FFB60
	.include "build/assets/text-tables-0FFB60.s" @ slot 0xFFB60, 0x30

	.global gUnk_080FFB90
gUnk_080FFB90:
	.include "build/assets/text-tables-0FFB90.s" @ slot 0xFFB90, 0xDC

	.global gUnk_080FFC6C
.set gUnk_080FFC6C, gNonScriptText_0FFC6C
	.include "build/assets/text-tables-0FFC6C.s" @ slot 0xFFC6C, 0x4

	.global gUnk_080FFC70
.set gUnk_080FFC70, gNonScriptText_0FFC70
	.include "build/assets/text-tables-0FFC70.s" @ slot 0xFFC70, 0x10

	.global gUnk_080FFC80
.set gUnk_080FFC80, gNonScriptText_0FFC80
	.include "build/assets/text-tables-0FFC80.s" @ slot 0xFFC80, 0x10

	.global gUnk_080FFC90
.set gUnk_080FFC90, gNonScriptText_0FFC90
	.include "build/assets/text-tables-0FFC90.s" @ slot 0xFFC90, 0x10

	.global gUnk_080FFCA0
.set gUnk_080FFCA0, gNonScriptText_0FFCA0
	.include "build/assets/text-tables-0FFCA0.s" @ slot 0xFFCA0, 0x4

	.global gUnk_080FFCA4
.set gUnk_080FFCA4, gNonScriptText_0FFCA4
	.include "build/assets/text-tables-0FFCA4.s" @ slot 0xFFCA4, 0x1C

	.global gUnk_080FFCC0
.set gUnk_080FFCC0, gNonScriptText_0FFCC0
	.include "build/assets/text-tables-0FFCC0.s" @ slot 0xFFCC0, 0x8

	.global gUnk_080FFCC8
.set gUnk_080FFCC8, gNonScriptText_0FFCC8
	.include "build/assets/text-tables-0FFCC8.s" @ slot 0xFFCC8, 0x8

	.global gUnk_080FFCD0
.set gUnk_080FFCD0, gNonScriptText_0FFCD0
	.include "build/assets/text-tables-0FFCD0.s" @ slot 0xFFCD0, 0x8

	.global gUnk_080FFCD8
.set gUnk_080FFCD8, gNonScriptText_0FFCD8
	.include "build/assets/text-tables-0FFCD8.s" @ slot 0xFFCD8, 0x8

	.global gUnk_080FFCE0
.set gUnk_080FFCE0, gNonScriptText_0FFCE0
	.include "build/assets/text-tables-0FFCE0.s" @ slot 0xFFCE0, 0x14

	.global gUnk_080FFCF4
.set gUnk_080FFCF4, gNonScriptText_0FFCF4
	.include "build/assets/text-tables-0FFCF4.s" @ slot 0xFFCF4, 0x4

	.global gUnk_080FFCF8
.set gUnk_080FFCF8, gNonScriptText_0FFCF8
	.include "build/assets/text-tables-0FFCF8.s" @ slot 0xFFCF8, 0x10

	.global gUnk_080FFD08
.set gUnk_080FFD08, gNonScriptText_0FFD08
	.include "build/assets/text-tables-0FFD08.s" @ slot 0xFFD08, 0x1C

	.global gUnk_080FFD24
.set gUnk_080FFD24, gNonScriptText_0FFD24
	.include "build/assets/text-tables-0FFD24.s" @ slot 0xFFD24, 0x18

	.global gUnk_080FFD3C
.set gUnk_080FFD3C, gNonScriptText_0FFD3C
	.include "build/assets/text-tables-0FFD3C.s" @ slot 0xffd3c, 0x20

	.global gUnk_080FFD5C
.set gUnk_080FFD5C, gNonScriptText_0FFD5C
	.include "build/assets/text-tables-0FFD5C.s" @ slot 0xffd5c, 0x34

	.global gUnk_080FFD90
.set gUnk_080FFD90, gNonScriptText_0FFD90
	.include "build/assets/text-tables-0FFD90.s" @ slot 0xFFD90, 0x8

	.global gUnk_080FFD98
.set gUnk_080FFD98, gNonScriptText_0FFD98
	.include "build/assets/text-tables-0FFD98.s" @ slot 0xffd98, 0x24

	.global gUnk_080FFDBC
.set gUnk_080FFDBC, gNonScriptText_0FFDBC
	.include "build/assets/text-tables-0FFDBC.s" @ slot 0xffdbc, 0x18

	.global gUnk_080FFDD4
.set gUnk_080FFDD4, gNonScriptText_0FFDD4
	.include "build/assets/text-tables-0FFDD4.s" @ slot 0xffdd4, 0x24

	.global gUnk_080FFDF8
.set gUnk_080FFDF8, gNonScriptText_0FFDF8
	.include "build/assets/text-tables-0FFDF8.s" @ slot 0xffdf8, 0x2c

	.global gUnk_080FFE24
.set gUnk_080FFE24, gNonScriptText_0FFE24
	.include "build/assets/text-tables-0FFE24.s" @ slot 0xffe24, 0x2c

	.global gUnk_080FFE50
.set gUnk_080FFE50, gNonScriptText_0FFE50
	.include "build/assets/text-tables-0FFE50.s" @ slot 0xffe50, 0x38

	.global gUnk_080FFE88
.set gUnk_080FFE88, gNonScriptText_0FFE88
	.include "build/assets/text-tables-0FFE88.s" @ slot 0xffe88, 0x14

	.global gUnk_080FFE9C
.set gUnk_080FFE9C, gNonScriptText_0FFE9C
	.include "build/assets/text-tables-0FFE9C.s" @ slot 0xFFE9C, 0xC

	.global gUnk_080FFEA8
.set gUnk_080FFEA8, gNonScriptText_0FFEA8
	.include "build/assets/text-tables-0FFEA8.s" @ slot 0xFFEA8, 0x4

	.global gUnk_080FFEAC
.set gUnk_080FFEAC, gNonScriptText_0FFEAC
	.include "build/assets/text-tables-0FFEAC.s" @ slot 0xffeac, 0x4

	.global gUnk_080FFEB0
.set gUnk_080FFEB0, gNonScriptText_0FFEB0
	.include "build/assets/text-tables-0FFEB0.s" @ slot 0xffeb0, 0x4

	.global gUnk_080FFEB4
.set gUnk_080FFEB4, gNonScriptText_0FFEB4
	.include "build/assets/text-tables-0FFEB4.s" @ slot 0xffeb4, 0x38

	.global gUnk_080FFEEC
.set gUnk_080FFEEC, gNonScriptText_0FFEEC
	.include "build/assets/text-tables-0FFEEC.s" @ slot 0xffeec, 0x4c

	.global gUnk_080FFF38
.set gUnk_080FFF38, gNonScriptText_0FFF38
	.include "build/assets/text-tables-0FFF38.s" @ slot 0xfff38, 0x4c

	.global gUnk_080FFF84
.set gUnk_080FFF84, gNonScriptText_0FFF84
	.include "build/assets/text-tables-0FFF84.s" @ slot 0xfff84, 0x10

	.global gUnk_080FFF94
.set gUnk_080FFF94, gNonScriptText_0FFF94
	.include "build/assets/text-tables-0FFF94.s" @ slot 0xfff94, 0x30

	.global gUnk_080FFFC4
.set gUnk_080FFFC4, gNonScriptText_0FFFC4
	.include "build/assets/text-tables-0FFFC4.s" @ slot 0xfffc4, 0x24

	.global gUnk_080FFFE8
.set gUnk_080FFFE8, gNonScriptText_0FFFE8
	.include "build/assets/text-tables-0FFFE8.s" @ slot 0xFFFE8, 0x14

	.global gUnk_080FFFFC
.set gUnk_080FFFFC, gNonScriptText_0FFFFC
	.include "build/assets/text-tables-0FFFFC.s" @ slot 0xFFFFC, 0x34

	.global gUnk_08100030
gUnk_08100030:
	.incbin "baserom.gba", 0x100030, 0x4

	.global gUnk_08100034
.set gUnk_08100034, gNonScriptText_100034
	.include "build/assets/text-tables-100034.s" @ slot 0x100034, 0x50

	.global gUnk_08100084
.set gUnk_08100084, gNonScriptText_100084
	.include "build/assets/text-tables-100084.s" @ slot 0x100084, 0x4

	.global gUnk_08100088
.set gUnk_08100088, gNonScriptText_100088
	.include "build/assets/text-tables-100088.s" @ slot 0x100088, 0x4

	.global gUnk_0810008C
.set gUnk_0810008C, gNonScriptText_10008C
	.include "build/assets/text-tables-10008C.s" @ slot 0x10008c, 0x8

	.global gUnk_08100094
.set gUnk_08100094, gNonScriptText_100094
	.include "build/assets/text-tables-100094.s" @ slot 0x100094, 0x14

	.global gUnk_081000A8
.set gUnk_081000A8, gNonScriptText_1000A8
	.include "build/assets/text-tables-1000A8.s" @ slot 0x1000a8, 0x4

	.global gUnk_081000AC
.set gUnk_081000AC, gNonScriptText_1000AC
	.include "build/assets/text-tables-1000AC.s" @ slot 0x1000ac, 0x4

	.global gUnk_081000B0
gUnk_081000B0:
	.incbin "baserom.gba", 0x1000B0, 0x4

	.global gUnk_081000B4
.set gUnk_081000B4, gNonScriptText_1000B4
	.include "build/assets/text-tables-1000B4.s" @ slot 0x1000b4, 0x8

	.global gUnk_081000BC
.set gUnk_081000BC, gNonScriptText_1000BC
	.include "build/assets/text-tables-1000BC.s" @ slot 0x1000bc, 0x14

	.global gUnk_081000D0
gUnk_081000D0:
	.incbin "baserom.gba", 0x1000D0, 0x4

	.global gUnk_081000D4
.set gUnk_081000D4, gNonScriptText_1000D4
	.include "build/assets/text-tables-1000D4.s" @ slot 0x1000d4, 0x4c

	.global gUnk_08100120
.set gUnk_08100120, gNonScriptText_100120
	.include "build/assets/text-tables-100120.s" @ slot 0x100120, 0x4

	.global gUnk_08100124
.set gUnk_08100124, gNonScriptText_100124
	.include "build/assets/text-tables-100124.s" @ slot 0x100124, 0x4

	.global gUnk_08100128
.set gUnk_08100128, gNonScriptText_100128
	.include "build/assets/text-tables-100128.s" @ slot 0x100128, 0x8

	.global gUnk_08100130
.set gUnk_08100130, gNonScriptText_100130
	.include "build/assets/text-tables-100130.s" @ slot 0x100130, 0x14

	.global gUnk_08100144
gUnk_08100144:
	.incbin "baserom.gba", 0x100144, 0x4

	.global gUnk_08100148
.set gUnk_08100148, gNonScriptText_100148
	.include "build/assets/text-tables-100148.s" @ slot 0x100148, 0x8

	.global gUnk_08100150
.set gUnk_08100150, gNonScriptText_100150
	.include "build/assets/text-tables-100150.s" @ slot 0x100150, 0x18

	.global gUnk_08100168
gUnk_08100168:
	.incbin "baserom.gba", 0x100168, 0x4

	.global gUnk_0810016C
.set gUnk_0810016C, gNonScriptText_10016C
	.include "build/assets/text-tables-10016C.s" @ slot 0x10016c, 0x8

	.global gUnk_08100174
.set gUnk_08100174, gNonScriptText_100174
	.include "build/assets/text-tables-100174.s" @ slot 0x100174, 0x8

	.global gUnk_0810017C
.set gUnk_0810017C, gNonScriptText_10017C
	.include "build/assets/text-tables-10017C.s" @ slot 0x10017c, 0x28

	.global gUnk_081001A4
.set gUnk_081001A4, gNonScriptText_1001A4
	.include "build/assets/text-tables-1001A4.s" @ slot 0x1001a4, 0x30

	.global gUnk_081001D4
.set gUnk_081001D4, gNonScriptText_1001D4
	.include "build/assets/text-tables-1001D4.s" @ slot 0x1001d4, 0x34

	.global gUnk_08100208
.set gUnk_08100208, gNonScriptText_100208
	.include "build/assets/text-tables-100208.s" @ slot 0x100208, 0x1c

	.global gUnk_08100224
.set gUnk_08100224, gNonScriptText_100224
	.include "build/assets/text-tables-100224.s" @ slot 0x100224, 0x48

	.global gUnk_0810026C
.set gUnk_0810026C, gNonScriptText_10026C
	.include "build/assets/text-tables-10026C.s" @ slot 0x10026c, 0x30

	.global gUnk_0810029C
.set gUnk_0810029C, gNonScriptText_10029C
	.include "build/assets/text-tables-10029C.s" @ slot 0x10029c, 0x3c

	.global gUnk_081002D8
.set gUnk_081002D8, gNonScriptText_1002D8
	.include "build/assets/text-tables-1002D8.s" @ slot 0x1002d8, 0x3c

	.global gUnk_08100314
.set gUnk_08100314, gNonScriptText_100314
	.include "build/assets/text-tables-100314.s" @ slot 0x100314, 0x3c

	.global gUnk_08100350
.set gUnk_08100350, gNonScriptText_100350
	.include "build/assets/text-tables-100350.s" @ slot 0x100350, 0x10

	.global gUnk_08100360
.set gUnk_08100360, gNonScriptText_100360
	.include "build/assets/text-tables-100360.s" @ slot 0x100360, 0x8

	.global gUnk_08100368
.set gUnk_08100368, gNonScriptText_100368
	.include "build/assets/text-tables-100368.s" @ slot 0x100368, 0x14

	.global gUnk_0810037C
.set gUnk_0810037C, gNonScriptText_10037C
	.include "build/assets/text-tables-10037C.s" @ slot 0x10037C, 0xC

	.global gUnk_08100388
.set gUnk_08100388, gNonScriptText_100388
	.include "build/assets/text-tables-100388.s" @ slot 0x100388, 0x10

	.global gUnk_08100398
.set gUnk_08100398, gNonScriptText_100398
	.include "build/assets/text-tables-100398.s" @ slot 0x100398, 0x4

	.global gUnk_0810039C
.set gUnk_0810039C, gNonScriptText_10039C
	.include "build/assets/text-tables-10039C.s" @ slot 0x10039C, 0x40

	.global gUnk_081003DC
.set gUnk_081003DC, gNonScriptText_1003DC
	.include "build/assets/text-tables-1003DC.s" @ slot 0x1003dc, 0x4

	.global gUnk_081003E0
.set gUnk_081003E0, gNonScriptText_1003E0
	.include "build/assets/text-tables-1003E0.s" @ slot 0x1003e0, 0x10

	.global gUnk_081003F0
gUnk_081003F0:
	.incbin "baserom.gba", 0x1003F0, 0x4

	.global gUnk_081003F4
.set gUnk_081003F4, gNonScriptText_1003F4
	.include "build/assets/text-tables-1003F4.s" @ slot 0x1003f4, 0x2c

	.global gUnk_08100420
.set gUnk_08100420, gNonScriptText_100420
	.include "build/assets/text-tables-100420.s" @ slot 0x100420, 0x10

	.global gUnk_08100430
.set gUnk_08100430, gNonScriptText_100430
	.include "build/assets/text-tables-100430.s" @ slot 0x100430, 0x4

	.global gUnk_08100434
.set gUnk_08100434, gNonScriptText_100434
	.include "build/assets/text-tables-100434.s" @ slot 0x100434, 0x4

	.global gUnk_08100438
.set gUnk_08100438, gNonScriptText_100438
	.include "build/assets/text-tables-100438.s" @ slot 0x100438, 0x18

	.global gUnk_08100450
.set gUnk_08100450, gNonScriptText_100450
	.include "build/assets/text-tables-100450.s" @ slot 0x100450, 0x8

	.global gUnk_08100458
.set gUnk_08100458, gNonScriptText_100458
	.include "build/assets/text-tables-100458.s" @ slot 0x100458, 0x8

	.global gUnk_08100460
.set gUnk_08100460, gNonScriptText_100460
	.include "build/assets/text-tables-100460.s" @ slot 0x100460, 0x30

	.global gUnk_08100490
.set gUnk_08100490, gNonScriptText_100490
	.include "build/assets/text-tables-100490.s" @ slot 0x100490, 0x2c

	.global gUnk_081004BC
.set gUnk_081004BC, gNonScriptText_1004BC
	.include "build/assets/text-tables-1004BC.s" @ slot 0x1004bc, 0x24

	.global gUnk_081004E0
.set gUnk_081004E0, gNonScriptText_1004E0
	.include "build/assets/text-tables-1004E0.s" @ slot 0x1004e0, 0x44

	.global gUnk_08100524
.set gUnk_08100524, gNonScriptText_100524
	.include "build/assets/text-tables-100524.s" @ slot 0x100524, 0x1c

	.global gUnk_08100540
.set gUnk_08100540, gNonScriptText_100540
	.include "build/assets/text-tables-100540.s" @ slot 0x100540, 0x18

	.global gUnk_08100558
.set gUnk_08100558, gNonScriptText_100558
	.include "build/assets/text-tables-100558.s" @ slot 0x100558, 0x30

	.global gUnk_08100588
.set gUnk_08100588, gNonScriptText_100588
	.include "build/assets/text-tables-100588.s" @ slot 0x100588, 0x4

	.global gUnk_0810058C
.set gUnk_0810058C, gNonScriptText_10058C
	.include "build/assets/text-tables-10058C.s" @ slot 0x10058c, 0x4

	.global gUnk_08100590
.set gUnk_08100590, gNonScriptText_100590
	.include "build/assets/text-tables-100590.s" @ slot 0x100590, 0x4

	.global gUnk_08100594
.set gUnk_08100594, gNonScriptText_100594
	.include "build/assets/text-tables-100594.s" @ slot 0x100594, 0x44

	.global gUnk_081005D8
.set gUnk_081005D8, gNonScriptText_1005D8
	.include "build/assets/text-tables-1005D8.s" @ slot 0x1005d8, 0x14

	.global gUnk_081005EC
.set gUnk_081005EC, gNonScriptText_1005EC
	.include "build/assets/text-tables-1005EC.s" @ slot 0x1005ec, 0x24

	.global gUnk_08100610
.set gUnk_08100610, gNonScriptText_100610
	.include "build/assets/text-tables-100610.s" @ slot 0x100610, 0x28

	.global gUnk_08100638
.set gUnk_08100638, gNonScriptText_100638
	.include "build/assets/text-tables-100638.s" @ slot 0x100638, 0x40

	.global gUnk_08100678
.set gUnk_08100678, gNonScriptText_100678
	.include "build/assets/text-tables-100678.s" @ slot 0x100678, 0x4c

	.global gUnk_081006C4
.set gUnk_081006C4, gNonScriptText_1006C4
	.include "build/assets/text-tables-1006C4.s" @ slot 0x1006c4, 0x78

	.global gUnk_0810073C
.set gUnk_0810073C, gNonScriptText_10073C
	.include "build/assets/text-tables-10073C.s" @ slot 0x10073c, 0x1c

	.global gUnk_08100758
.set gUnk_08100758, gNonScriptText_100758
	.include "build/assets/text-tables-100758.s" @ slot 0x100758, 0x38

	.global gUnk_08100790
.set gUnk_08100790, gNonScriptText_100790
	.include "build/assets/text-tables-100790.s" @ slot 0x100790, 0x1c

	.global gUnk_081007AC
gUnk_081007AC:
	.incbin "baserom.gba", 0x1007AC, 0x28

	.global gUnk_081007D4
gUnk_081007D4:
	.incbin "baserom.gba", 0x1007D4, 0x28

	.global gUnk_081007FC
gUnk_081007FC:
	.incbin "baserom.gba", 0x1007FC, 0x28

	.global gUnk_08100824
gUnk_08100824:
	.incbin "baserom.gba", 0x100824, 0x28

	.global gUnk_0810084C
gUnk_0810084C:
	.incbin "baserom.gba", 0x10084C, 0x28

	.global gUnk_08100874
gUnk_08100874:
	.incbin "baserom.gba", 0x100874, 0x28

	.global gUnk_0810089C
gUnk_0810089C:
	.incbin "baserom.gba", 0x10089C, 0x28

	.global gUnk_081008C4
gUnk_081008C4:
	.incbin "baserom.gba", 0x1008C4, 0x28

	.global gUnk_081008EC
gUnk_081008EC:
	.incbin "baserom.gba", 0x1008EC, 0x28

	.global gUnk_08100914
gUnk_08100914:
	.incbin "baserom.gba", 0x100914, 0x28

	.global gUnk_0810093C
gUnk_0810093C:
	.incbin "baserom.gba", 0x10093C, 0x28

	.global gUnk_08100964
gUnk_08100964:
	.incbin "baserom.gba", 0x100964, 0x28

	.global gUnk_0810098C
gUnk_0810098C:
	.incbin "baserom.gba", 0x10098C, 0x28

	.global gUnk_081009B4
gUnk_081009B4:
	.incbin "baserom.gba", 0x1009B4, 0x28

	.global gUnk_081009DC
gUnk_081009DC:
	.incbin "baserom.gba", 0x1009DC, 0x28

	.global gUnk_08100A04
gUnk_08100A04:
	.incbin "baserom.gba", 0x100A04, 0x32

	.global gUnk_08100A36
.set gUnk_08100A36, gNonScriptText_100A36
	.include "build/assets/text-tables-100A36.s" @ slot 0x100a36, 0x62

	.global gUnk_08100A98
gUnk_08100A98:
	.incbin "baserom.gba", 0x100A98, 0x8

	.global gUnk_08100AA0
gUnk_08100AA0:
	.incbin "baserom.gba", 0x100AA0, 0x20

	.global gUnk_08100AC0
gUnk_08100AC0:
	.incbin "baserom.gba", 0x100AC0, 0x2

	.global gUnk_08100AC2
gUnk_08100AC2:
	.incbin "baserom.gba", 0x100AC2, 0x10

	.global gUnk_08100AD2
.set gUnk_08100AD2, gNonScriptText_100AD2
	.include "build/assets/text-tables-100AD2.s" @ slot 0x100ad2, 0x105

	.global gUnk_08100BD7
.set gUnk_08100BD7, gNonScriptText_100BD7
	.include "build/assets/text-tables-100BD7.s" @ slot 0x100bd7, 0x20d

	.global gUnk_08100DE4
.set gUnk_08100DE4, gNonScriptText_100DE4
	.include "build/assets/text-tables-100DE4.s" @ slot 0x100de4, 0x10

	.global gUnk_08100DF4
.set gUnk_08100DF4, gNonScriptText_100DF4
	.include "build/assets/text-tables-100DF4.s" @ slot 0x100df4, 0x34

	.global gUnk_08100E28
.set gUnk_08100E28, gNonScriptText_100E28
	.include "build/assets/text-tables-100E28.s" @ slot 0x100E28, 0xC

	.global gUnk_08100E34
.set gUnk_08100E34, gNonScriptText_100E34
	.include "build/assets/text-tables-100E34.s" @ slot 0x100e34, 0x14

	.global gUnk_08100E48
.set gUnk_08100E48, gNonScriptText_100E48
	.include "build/assets/text-tables-100E48.s" @ slot 0x100e48, 0x14

	.global gUnk_08100E5C
.set gUnk_08100E5C, gNonScriptText_100E5C
	.include "build/assets/text-tables-100E5C.s" @ slot 0x100e5c, 0x18

	.global gUnk_08100E74
.set gUnk_08100E74, gNonScriptText_100E74
	.include "build/assets/text-tables-100E74.s" @ slot 0x100e74, 0x1c

	.global gUnk_08100E90
.set gUnk_08100E90, gNonScriptText_100E90
	.include "build/assets/text-tables-100E90.s" @ slot 0x100e90, 0x14

	.global gUnk_08100EA4
.set gUnk_08100EA4, gNonScriptText_100EA4
	.include "build/assets/text-tables-100EA4.s" @ slot 0x100ea4, 0x18

	.global gUnk_08100EBC
.set gUnk_08100EBC, gNonScriptText_100EBC
	.include "build/assets/text-tables-100EBC.s" @ slot 0x100ebc, 0x1c

	.global gUnk_08100ED8
.set gUnk_08100ED8, gNonScriptText_100ED8
	.include "build/assets/text-tables-100ED8.s" @ slot 0x100ed8, 0x18

	.global gUnk_08100EF0
.set gUnk_08100EF0, gNonScriptText_100EF0
	.include "build/assets/text-tables-100EF0.s" @ slot 0x100ef0, 0x14

	.global gUnk_08100F04
.set gUnk_08100F04, gNonScriptText_100F04
	.include "build/assets/text-tables-100F04.s" @ slot 0x100f04, 0x2c

	.global gUnk_08100F30
.set gUnk_08100F30, gNonScriptText_100F30
	.include "build/assets/text-tables-100F30.s" @ slot 0x100f30, 0x14

	.global gUnk_08100F44
.set gUnk_08100F44, gNonScriptText_100F44
	.include "build/assets/text-tables-100F44.s" @ slot 0x100f44, 0x34

	.global gUnk_08100F78
.set gUnk_08100F78, gNonScriptText_100F78
	.include "build/assets/text-tables-100F78.s" @ slot 0x100f78, 0x18

	.global gUnk_08100F90
.set gUnk_08100F90, gNonScriptText_100F90
	.include "build/assets/text-tables-100F90.s" @ slot 0x100f90, 0x14

	.global gUnk_08100FA4
.set gUnk_08100FA4, gNonScriptText_100FA4
	.include "build/assets/text-tables-100FA4.s" @ slot 0x100fa4, 0x18

	.global gUnk_08100FBC
.set gUnk_08100FBC, gNonScriptText_100FBC
	.include "build/assets/text-tables-100FBC.s" @ slot 0x100fbc, 0x10

	.global gUnk_08100FCC
.set gUnk_08100FCC, gNonScriptText_100FCC
	.include "build/assets/text-tables-100FCC.s" @ slot 0x100fcc, 0x14

	.global gUnk_08100FE0
.set gUnk_08100FE0, gNonScriptText_100FE0
	.include "build/assets/text-tables-100FE0.s" @ slot 0x100fe0, 0x28

	.global gUnk_08101008
.set gUnk_08101008, gNonScriptText_101008
	.include "build/assets/text-tables-101008.s" @ slot 0x101008, 0x18

	.global gUnk_08101020
.set gUnk_08101020, gNonScriptText_101020
	.include "build/assets/text-tables-101020.s" @ slot 0x101020, 0xC

	.global gUnk_0810102C
.set gUnk_0810102C, gNonScriptText_10102C
	.include "build/assets/text-tables-10102C.s" @ slot 0x10102C, 0xC

	.global gUnk_08101038
.set gUnk_08101038, gNonScriptText_101038
	.include "build/assets/text-tables-101038.s" @ slot 0x101038, 0xC

	.global gUnk_08101044
gUnk_08101044:
	.incbin "baserom.gba", 0x101044, 0x4

	.global gUnk_08101048
.set gUnk_08101048, gNonScriptText_101048
	.include "build/assets/text-tables-101048.s" @ slot 0x101048, 0x11

	.global gUnk_08101059
gUnk_08101059:
	.incbin "baserom.gba", 0x101059, 0xb

	.global gUnk_08101064
gUnk_08101064:
	.include "build/assets/text-tables-101064.s" @ slot 0x101064, 0x84

	.global gUnk_081010E8
gUnk_081010E8:
	.incbin "baserom.gba", 0x1010E8, 0x24

	.global gUnk_0810110C
gUnk_0810110C:
	.incbin "baserom.gba", 0x10110C, 0x254C

	.global gUnk_08103658
.set gUnk_08103658, gNonScriptText_103658
	.include "build/assets/text-tables-103658.s" @ slot 0x103658, 0x8

	.global gUnk_08103660
gUnk_08103660:
	.incbin "baserom.gba", 0x103660, 0x20

	.global gUnk_08103680
gUnk_08103680:
	.incbin "baserom.gba", 0x103680, 0x20

	.global gUnk_081036A0
gUnk_081036A0:
	.incbin "baserom.gba", 0x1036A0, 0x20

	.global gCursedToolProgressThresholds
gCursedToolProgressThresholds:
	.incbin "baserom.gba", 0x1036C0, 0x14

	.global gMapPatchVariants
gMapPatchVariants:
	.include "build/assets/text-tables-1036D4.s" @ slot 0x1036d4, 0x344

	.global gFishingCatchNames
gFishingCatchNames:
	.include "build/assets/text-tables-103A18.s" @ slot 0x103a18, 0xf8

	@ Each column corresponds to an outcome ID in the preceding list.
	@ Starting with a roll from 0 to 255, select the first weight greater
	@ than the remaining roll, subtracting each skipped weight in order.
	@ If no weight is selected, the roll produces no outcome.

	.global gLakeMineDigOutcomeIds
gLakeMineDigOutcomeIds:
	.4byte 1, 2, 4, 5, 6, 7, 8, 9, 11, 3

	.global gLakeMineDigOutcomeWeights
gLakeMineDigOutcomeWeights:
	.byte 25, 40,  0,  0,  0,  0,  0,  0, 25,  0 @ row 0
	.byte 20, 40,  0,  0,  0,  0,  0,  0, 23,  0 @ row 1
	.byte 20, 40,  0,  0,  0,  0,  0,  0, 21,  0 @ row 2
	.byte 20, 40,  0,  0,  0,  0,  0,  0, 21,  0 @ row 3
	.byte 20, 40,  0,  0,  0,  0,  0,  0, 19,  0 @ row 4
	.byte 20, 40,  0,  0,  0,  0,  0,  0, 19,  0 @ row 5
	.byte 20, 40,  0,  0,  0,  0,  0,  0, 17,  0 @ row 6
	.byte 20, 40,  0,  0,  0,  0,  0,  0, 17,  0 @ row 7
	.byte 20, 40,  0,  0,  0,  0,  0,  0, 15,  0 @ row 8
	.byte 10, 40,  0,  0,  0,  0,  0,  0, 15,  0 @ row 9
	.byte 20, 45,  0,  0,  0,  0,  0,  0, 10,  0 @ row 10
	.byte 30, 75,  0,  0,  0,  0,  0,  0,  4, 50 @ row 11
	.byte 20, 50,  0,  0,  0,  0,  0,  0, 20,  0 @ row 12
	.byte 30, 50,  0,  0,  0,  0,  0,  1, 10,  0 @ row 13
	.byte 20, 55,  0,  0,  0,  0,  0,  0, 18,  0 @ row 14
	.byte 30, 55,  0,  1,  0,  0,  0,  0,  8,  0 @ row 15
	.byte 20, 60,  0,  0,  0,  0,  0,  0, 16,  0 @ row 16
	.byte 30, 60,  0,  0,  1,  0,  0,  0,  8,  0 @ row 17
	.byte 20, 65,  0,  0,  0,  0,  0,  0, 14,  0 @ row 18
	.byte 30, 65,  0,  0,  0,  1,  0,  0,  6,  0 @ row 19
	.byte 20, 70,  0,  0,  0,  0,  0,  0, 12,  0 @ row 20
	.byte 30, 70,  0,  0,  0,  0,  1,  0,  6,  0 @ row 21
	.byte 20, 75,  0,  0,  0,  0,  0,  0, 10,  0 @ row 22
	.byte 30, 45,  1,  0,  0,  0,  0,  0, 10,  0 @ row 23
	.byte 15, 80,  0,  0,  0,  0,  0,  0, 10,  0 @ row 24
	.byte  0, 80,  0,  0,  0,  0,  0,  0, 10,  0 @ row 25

	.global gLakeMineRockOutcomeIds
gLakeMineRockOutcomeIds:
	.4byte 33, 12, 21, 22, 19, 20, 24, 25, 26, 27, 28, 29, 30, 31

	.global gLakeMineRockOutcomeWeights
gLakeMineRockOutcomeWeights:
	.byte  1, 70,  0,  0,  0,  0,  0,  0,  1,  1,  5, 10, 20, 30 @ row 0
	.byte  0, 70,  0,  0,  0,  0,  0,  0,  1,  1, 10, 20, 30, 50 @ row 1
	.byte  0, 70,  0,  0,  0,  0,  0,  0,  1,  5, 20, 30, 50, 30 @ row 2
	.byte  0, 70,  0,  0,  0,  0,  0,  0,  5, 10, 30, 50, 30, 20 @ row 3
	.byte  0, 70,  0,  0,  0,  0,  0,  0, 10, 20, 50, 30, 20, 10 @ row 4
	.byte  0, 70,  0,  0,  0,  0,  0,  5,  1,  1,  1,  1,  1,  1 @ row 5
	.byte  0, 70,  0,  0,  0,  0,  0,  0, 30, 50, 20, 10,  5,  1 @ row 6
	.byte  0, 70,  0,  0,  0,  0,  0,  0, 50, 30, 10,  5,  1,  1 @ row 7
	.byte  0, 70,  0,  0, 25,  0,  0,  0,  1,  1,  1,  1,  1,  1 @ row 8
	.byte  0, 70,  0,  0,  0, 25,  0,  0,  1,  1,  1,  1,  1,  1 @ row 9
	.byte  0, 50,  0,  0,  0,  0,  5,  0,  3,  3,  3,  3,  3,  3 @ row 10
	.byte  0, 50,  0,  0,  0,  0,  0,  0,  3,  5, 20, 30, 50, 70 @ row 11
	.byte  0, 50,  0,  0,  0,  0,  0,  0,  5, 10, 30, 50, 70, 50 @ row 12
	.byte  0, 50,  0,  0,  0,  0,  0,  0, 10, 20, 50, 70, 50, 30 @ row 13
	.byte  0, 50,  0,  0,  0,  0,  0,  0, 20, 30, 70, 50, 30, 20 @ row 14
	.byte  0, 50,  0,  0,  0,  0,  0, 10,  3,  3,  3,  3,  3,  3 @ row 15
	.byte  0, 50,  0,  0,  0,  0,  0,  0, 50, 70, 30, 20, 10,  5 @ row 16
	.byte  0, 50,  0,  0,  0,  0,  0,  0, 70, 50, 20, 10,  5,  3 @ row 17
	.byte  0, 50,  0,  0, 30,  0,  0,  0,  3,  3,  3,  3,  3,  3 @ row 18
	.byte  0, 50,  0,  0,  0, 30,  0,  0,  3,  3,  3,  3,  3,  3 @ row 19
	.byte  0, 50,  0,  0,  0,  0, 10,  0,  3,  3,  3,  3,  3,  3 @ row 20
	.byte  0, 20,  0,  0,  0,  0,  0,  0, 10, 10, 10, 20, 30, 90 @ row 21
	.byte  0, 20,  0,  0,  0,  0,  0,  0, 10, 10, 20, 30, 90, 30 @ row 22
	.byte  0, 20,  0,  0,  0,  0,  0,  0, 10, 10, 30, 90, 30, 20 @ row 23
	.byte  0, 20,  0,  0,  0,  0,  0,  0, 10, 20, 90, 30, 20, 10 @ row 24
	.byte  0, 20,  0,  0,  0,  0,  0, 20, 10, 10, 10, 10, 10, 10 @ row 25
	.byte  0, 20,  0,  0,  0,  0,  0,  0, 30, 90, 20, 10, 10, 10 @ row 26
	.byte  0, 20,  0,  0,  0,  0,  0,  0, 90, 30, 10, 10, 10, 10 @ row 27
	.byte  0, 20,  0,  0, 30,  0,  0,  0, 10, 10, 10, 10, 10, 10 @ row 28
	.byte  0, 20,  0,  0,  0, 30,  0,  0, 10, 10, 10, 10, 10, 10 @ row 29
	.byte  0, 20,  1,  0,  0,  0, 20,  0, 10, 10, 10, 10, 10, 10 @ row 30
	.byte  1, 20,  0,  0,  0,  0,  0, 30, 10, 10, 10, 10, 10, 10 @ row 31
	.byte  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 @ row 32
	.byte  0, 10,  0,  0,  0,  0,  0,  0, 10, 10, 20, 30, 50, 90 @ row 33
	.byte  0, 10,  0,  0,  0,  0,  0,  0, 10, 10, 30, 50, 90, 50 @ row 34
	.byte  0, 10,  0,  0,  0,  0,  0,  0, 10, 20, 50, 90, 50, 30 @ row 35
	.byte  0, 10,  0,  0,  0,  0,  0,  0, 20, 30, 90, 50, 30, 20 @ row 36
	.byte  0, 10,  0,  0,  0,  0,  0, 50, 10, 10, 10, 10, 10, 10 @ row 37
	.byte  0, 10,  0,  0,  0,  0,  0,  0, 50, 90, 30, 20, 10, 10 @ row 38
	.byte  0, 10,  0,  0,  0,  0,  0,  0, 90, 50, 20, 10, 10, 10 @ row 39
	.byte  0, 10,  0,  0, 50,  0,  0,  0, 10, 10, 10, 10, 10, 10 @ row 40
	.byte  0, 10,  0,  0,  0, 50,  0,  0, 10, 10, 10, 10, 10, 10 @ row 41
	.byte  0, 10,  1,  0,  0,  0, 50,  0, 10, 10, 10, 10, 10, 10 @ row 42
	.byte  2, 10,  0,  0,  0,  0,  0, 50, 10, 10, 10, 10, 10, 10 @ row 43
	.byte  0,  0,  0,  0,  0,  0, 50, 10, 20, 20, 20, 20, 20, 20 @ row 44
	.byte  0,  0,  0,  0,  0,  0, 30, 20, 20, 20, 20, 20, 20, 20 @ row 45
	.byte  0,  0,  0,  0,  0,  0, 20, 30, 20, 20, 20, 20, 20, 20 @ row 46
	.byte  0,  0,  0,  0,  0,  0, 10, 50, 20, 20, 20, 20, 20, 20 @ row 47
	.byte  0,  0,  0,  0,  0,  0, 10, 70, 20, 20, 20, 20, 20, 20 @ row 48
	.byte  0,  0,  0,  0,  0,  0, 10, 50, 20, 20, 20, 20, 20, 20 @ row 49
	.byte  0,  0,  0,  0,  0,  0, 20, 30, 20, 20, 20, 20, 20, 20 @ row 50
	.byte  0,  0,  0,  0, 50,  0, 30, 20, 20, 20, 20, 20, 20, 20 @ row 51
	.byte  0,  0,  0,  0,  0, 50, 50, 10, 20, 20, 20, 20, 20, 20 @ row 52
	.byte  0,  0,  1,  1,  0,  0, 70, 10, 20, 20, 20, 20, 20, 20 @ row 53
	.byte  0,  0,  1,  1,  0,  0, 30, 30, 30, 30, 30, 30, 30, 30 @ row 54
	.byte 50,  0,  1,  1, 10, 10, 50, 50, 10, 10, 10, 10, 10, 10 @ row 55

	.global gSpringMineDigOutcomeIds
gSpringMineDigOutcomeIds:
	.4byte 1, 2, 11, 3, 34

	.global gSpringMineDigOutcomeWeights
gSpringMineDigOutcomeWeights:
	.byte 50, 40,  5,  0,  0 @ row 0
	.byte 50, 40, 10,  0,  0 @ row 1
	.byte 25, 50, 10,  0,  0 @ row 2
	.byte 25, 50, 15,  0,  0 @ row 3
	.byte 25, 60, 15,  0,  0 @ row 4
	.byte 25, 60, 20,  0,  0 @ row 5
	.byte 25, 70, 20,  0,  0 @ row 6
	.byte 25, 70, 25, 50,  0 @ row 7
	.byte 25, 80,  0,  0,  0 @ row 8
	.byte 25, 80,  0,  0,  0 @ row 9
	.byte 25, 90,  0,  0,  0 @ row 10
	.byte 25, 90,  0,  0,  0 @ row 11
	.byte 25, 99,  0,  0,  0 @ row 12
	.byte 25, 99, 10,  0,  0 @ row 13
	.byte  0, 99, 99,  0, 50 @ row 14
	.byte 0 @ padding

	.global gSpringMineRockOutcomeIds
gSpringMineRockOutcomeIds:
	.4byte 10, 32, 12, 13, 14, 15, 16, 17, 18, 23

	.global gSpringMineRockOutcomeWeights
gSpringMineRockOutcomeWeights:
	.byte  0,  0, 50, 50, 25,  0,  0,  0,  0,  0 @ row 0
	.byte  0,  0, 50, 50, 25,  0,  0,  0,  0,  0 @ row 1
	.byte  0,  0, 50, 50, 25,  0,  0,  0,  0,  0 @ row 2
	.byte  0,  0, 40, 50, 25, 25,  0,  0,  0,  0 @ row 3
	.byte  0,  0, 40, 50, 25, 25,  0,  0,  0,  0 @ row 4
	.byte  0,  0, 30, 50, 50, 25,  0,  0,  0,  0 @ row 5
	.byte  0,  0, 30, 50, 50, 25, 25,  0,  0,  0 @ row 6
	.byte  0,  0, 20, 50, 50, 25, 25,  0,  0,  0 @ row 7
	.byte  0,  0, 20, 50, 50, 50, 25,  0,  0,  0 @ row 8
	.byte  0,  0, 10, 50, 50, 50, 25,  0,  0,  0 @ row 9
	.byte  0,  0, 10, 25, 25, 25, 25, 25, 25,  0 @ row 10
	.byte  0,  0,  5, 50, 50, 50, 50, 25, 25,  0 @ row 11
	.byte  0,  0,  5, 25, 25, 25, 25, 50, 50,  0 @ row 12
	.byte  0,  0,  5, 25, 25, 25, 25, 25, 25,  0 @ row 13
	.byte  0,  0,  5, 25, 25, 25, 25, 50, 50,  0 @ row 14
	.byte  0,  0,  5, 25, 25, 25, 25, 25, 25,  0 @ row 15
	.byte  0,  0,  5, 25, 25, 25, 25, 50, 50,  0 @ row 16
	.byte  0,  0,  5, 25, 25, 25, 25, 25, 25,  0 @ row 17
	.byte  0, 10,  5, 25, 25, 25, 25, 25, 25,  1 @ row 18
	.byte  0,  0,  5, 25, 25, 25, 25, 25, 25,  1 @ row 19
	.byte 50,  0,  5, 25, 25, 25, 25, 25, 25,  1 @ row 20
	.incbin "baserom.gba", 0x1040DE, 0xE

	.global gUnk_081040EC
gUnk_081040EC:
	.incbin "baserom.gba", 0x1040EC, 0x1C

	.global gUnk_08104108
.set gUnk_08104108, gNonScriptText_104108
	.include "build/assets/text-tables-104108.s" @ slot 0x104108, 0x1

	.global gUnk_08104109
gUnk_08104109:
	.incbin "baserom.gba", 0x104109, 0x5

	.global gUnk_0810410E
gUnk_0810410E:
	.incbin "baserom.gba", 0x10410E, 0x5

	.global gUnk_08104113
gUnk_08104113:
	.incbin "baserom.gba", 0x104113, 0x5

	.global gUnk_08104118
gUnk_08104118:
	.incbin "baserom.gba", 0x104118, 0x5

	.global gUnk_0810411D
gUnk_0810411D:
	.incbin "baserom.gba", 0x10411D, 0x5

	.global gUnk_08104122 @CharacterNames
gUnk_08104122:
	.include "build/assets/text-tables-104122.s" @ slot 0x104122, 0x136

	.global gUnk_08104258 @CharacterNamePointers
gUnk_08104258:
	.include "build/assets/text-tables-104258.s" @ slot 0x104258, 0x164

	.global gUnk_081043BC
gUnk_081043BC:
	.incbin "baserom.gba", 0x1043BC, 0x57C

	.global gUnk_08104938
.set gUnk_08104938, gNonScriptText_104938
	.include "build/assets/text-tables-104938.s" @ slot 0x104938, 0x8

	.global gUnk_08104940
.set gUnk_08104940, gNonScriptText_104940
	.include "build/assets/text-tables-104940.s" @ slot 0x104940, 0x8

	.global gUnk_08104948
.set gUnk_08104948, gNonScriptText_104948
	.include "build/assets/text-tables-104948.s" @ slot 0x104948, 0x8

	.global gUnk_08104950
.set gUnk_08104950, gNonScriptText_104950
	.include "build/assets/text-tables-104950.s" @ slot 0x104950, 0x7

	.global gUnk_08104957
gUnk_08104957:
	.incbin "baserom.gba", 0x104957, 0x25

	.global gUnk_0810497C
.set gUnk_0810497C, gNonScriptText_10497C
	.include "build/assets/text-tables-10497C.s" @ slot 0x10497c, 0x48

	.global gUnk_081049C4
.set gUnk_081049C4, gNonScriptText_1049C4
	.include "build/assets/text-tables-1049C4.s" @ slot 0x1049c4, 0x34

	.global gUnk_081049F8
.set gUnk_081049F8, gNonScriptText_1049F8
	.include "build/assets/text-tables-1049F8.s" @ slot 0x1049f8, 0x48

	.global gUnk_08104A40
.set gUnk_08104A40, gNonScriptText_104A40
	.include "build/assets/text-tables-104A40.s" @ slot 0x104a40, 0x44

	.global gUnk_08104A84
.set gUnk_08104A84, gNonScriptText_104A84
	.include "build/assets/text-tables-104A84.s" @ slot 0x104a84, 0x40

	.global gUnk_08104AC4
.set gUnk_08104AC4, gNonScriptText_104AC4
	.include "build/assets/text-tables-104AC4.s" @ slot 0x104ac4, 0x44

	.global gUnk_08104B08
.set gUnk_08104B08, gNonScriptText_104B08
	.include "build/assets/text-tables-104B08.s" @ slot 0x104b08, 0x44

	.global gUnk_08104B4C
.set gUnk_08104B4C, gNonScriptText_104B4C
	.include "build/assets/text-tables-104B4C.s" @ slot 0x104b4c, 0x48

	.global gUnk_08104B94
.set gUnk_08104B94, gNonScriptText_104B94
	.include "build/assets/text-tables-104B94.s" @ slot 0x104b94, 0x40

	.global gUnk_08104BD4
.set gUnk_08104BD4, gNonScriptText_104BD4
	.include "build/assets/text-tables-104BD4.s" @ slot 0x104bd4, 0x44

	.global gUnk_08104C18
.set gUnk_08104C18, gNonScriptText_104C18
	.include "build/assets/text-tables-104C18.s" @ slot 0x104c18, 0x3c

	.global gUnk_08104C54
.set gUnk_08104C54, gNonScriptText_104C54
	.include "build/assets/text-tables-104C54.s" @ slot 0x104c54, 0x44

	.global gUnk_08104C98
.set gUnk_08104C98, gNonScriptText_104C98
	.include "build/assets/text-tables-104C98.s" @ slot 0x104c98, 0x44

	.global gUnk_08104CDC
.set gUnk_08104CDC, gNonScriptText_104CDC
	.include "build/assets/text-tables-104CDC.s" @ slot 0x104cdc, 0x28

	.global gUnk_08104D04
.set gUnk_08104D04, gNonScriptText_104D04
	.include "build/assets/text-tables-104D04.s" @ slot 0x104d04, 0x24

	.global gUnk_08104D28
.set gUnk_08104D28, gNonScriptText_104D28
	.include "build/assets/text-tables-104D28.s" @ slot 0x104d28, 0x30

	.global gUnk_08104D58
.set gUnk_08104D58, gNonScriptText_104D58
	.include "build/assets/text-tables-104D58.s" @ slot 0x104d58, 0x40

	.global gUnk_08104D98
.set gUnk_08104D98, gNonScriptText_104D98
	.include "build/assets/text-tables-104D98.s" @ slot 0x104d98, 0x20

	.global gUnk_08104DB8
.set gUnk_08104DB8, gNonScriptText_104DB8
	.include "build/assets/text-tables-104DB8.s" @ slot 0x104db8, 0x24

	.global gUnk_08104DDC
.set gUnk_08104DDC, gNonScriptText_104DDC
	.include "build/assets/text-tables-104DDC.s" @ slot 0x104ddc, 0x30

	.global gUnk_08104E0C
.set gUnk_08104E0C, gNonScriptText_104E0C
	.include "build/assets/text-tables-104E0C.s" @ slot 0x104e0c, 0x8

	.global gUnk_08104E14
.set gUnk_08104E14, gNonScriptText_104E14
	.include "build/assets/text-tables-104E14.s" @ slot 0x104e14, 0x8

	.global gUnk_08104E1C
.set gUnk_08104E1C, gNonScriptText_104E1C
	.include "build/assets/text-tables-104E1C.s" @ slot 0x104e1c, 0x8

	.global gUnk_08104E24
.set gUnk_08104E24, gNonScriptText_104E24
	.include "build/assets/text-tables-104E24.s" @ slot 0x104e24, 0xc

	.global gUnk_08104E30
.set gUnk_08104E30, gNonScriptText_104E30
	.include "build/assets/text-tables-104E30.s" @ slot 0x104e30, 0x8

	.global gUnk_08104E38
.set gUnk_08104E38, gNonScriptText_104E38
	.include "build/assets/text-tables-104E38.s" @ slot 0x104e38, 0x14

	.global gUnk_08104E4C
gUnk_08104E4C:
	.incbin "baserom.gba", 0x104E4C, 0x8

	.global gUnk_08104E54
gUnk_08104E54:
	.incbin "baserom.gba", 0x104E54, 0x20

	.global gUnk_08104E74
gUnk_08104E74:
	.incbin "baserom.gba", 0x104E74, 0x38

	.global gUnk_08104EAC
gUnk_08104EAC:
	.incbin "baserom.gba", 0x104EAC, 0x24

	.global gUnk_08104ED0
gUnk_08104ED0:
	.incbin "baserom.gba", 0x104ED0, 0x2

	.global gUnk_08104ED2
gUnk_08104ED2:
	.incbin "baserom.gba", 0x104ED2, 0x7

	.global gUnk_08104ED9
gUnk_08104ED9:
	.incbin "baserom.gba", 0x104ED9, 0x7

	.global gUnk_08104EE0
gUnk_08104EE0:
	.incbin "baserom.gba", 0x104EE0, 0x7

	.global gUnk_08104EE7
gUnk_08104EE7:
	.incbin "baserom.gba", 0x104EE7, 0x755

	.global gUnk_0810563C
gUnk_0810563C:
	.incbin "baserom.gba", 0x10563C, 0xCC

	.global gUnk_08105708
gUnk_08105708:
	.incbin "baserom.gba", 0x105708, 0x7D4

	.global gMapDefinitions
gMapDefinitions: @ map data?
	.include "build/assets/graphics-more-table.s"

	.global gUnk_0810692C
gUnk_0810692C:
	.incbin "baserom.gba", 0x10692C, 0x18

	.global gUnk_08106944
gUnk_08106944:
	.incbin "baserom.gba", 0x106944, 0x18

	.global gUnk_0810695C
gUnk_0810695C:
	.incbin "baserom.gba", 0x10695C, 0x18

	.global gUnk_08106974
gUnk_08106974:
	.incbin "baserom.gba", 0x106974, 0x18

	.global gUnk_0810698C
gUnk_0810698C:
	.incbin "baserom.gba", 0x10698C, 0x18

	.global gUnk_081069A4
gUnk_081069A4:
	.incbin "baserom.gba", 0x1069A4, 0x18

	.global gUnk_081069BC
gUnk_081069BC:
	.incbin "baserom.gba", 0x1069BC, 0x18

	.global gUnk_081069D4
gUnk_081069D4:
	.incbin "baserom.gba", 0x1069D4, 0x18

	.global gUnk_081069EC
gUnk_081069EC:
	.incbin "baserom.gba", 0x1069EC, 0x18

	.global gUnk_08106A04
gUnk_08106A04:
	.incbin "baserom.gba", 0x106A04, 0x18

	.global gUnk_08106A1C
gUnk_08106A1C:
	.incbin "baserom.gba", 0x106A1C, 0x18

	.global gUnk_08106A34
gUnk_08106A34:
	.incbin "baserom.gba", 0x106A34, 0x18

	.global gUnk_08106A4C
gUnk_08106A4C:
	.incbin "baserom.gba", 0x106A4C, 0x18

	.global gUnk_08106A64
gUnk_08106A64:
	.incbin "baserom.gba", 0x106A64, 0x18

	.global gMapPatch_08106A7C
gMapPatch_08106A7C:
	.incbin "baserom.gba", 0x106A7C, 0x18

	.global gMapPatch_08106A94
gMapPatch_08106A94:
	.incbin "baserom.gba", 0x106A94, 0x18

	.global gMapPatch_08106AAC
gMapPatch_08106AAC:
	.incbin "baserom.gba", 0x106AAC, 0x18

	.global gMapPatch_08106AC4
gMapPatch_08106AC4:
	.incbin "baserom.gba", 0x106AC4, 0x18

	.global gMapPatch_08106ADC
gMapPatch_08106ADC:
	.incbin "baserom.gba", 0x106ADC, 0x18

	.global gMapPatch_08106AF4
gMapPatch_08106AF4:
	.incbin "baserom.gba", 0x106AF4, 0x18

	.global gUnk_08106B0C
gUnk_08106B0C:
	.incbin "baserom.gba", 0x106B0C, 0x18

	.global gMapPatch_08106B24
gMapPatch_08106B24:
	.incbin "baserom.gba", 0x106B24, 0x18

	.global gMapPatch_08106B3C
gMapPatch_08106B3C:
	.incbin "baserom.gba", 0x106B3C, 0x18

	.global gUnk_08106B54
gUnk_08106B54:
	.incbin "baserom.gba", 0x106B54, 0x18

	.global gUnk_08106B6C
gUnk_08106B6C:
	.incbin "baserom.gba", 0x106B6C, 0x18

	.global gUnk_08106B84
gUnk_08106B84:
	.incbin "baserom.gba", 0x106B84, 0x18

	.global gUnk_08106B9C
gUnk_08106B9C:
	.incbin "baserom.gba", 0x106B9C, 0x18

	.global gUnk_08106BB4
gUnk_08106BB4:
	.incbin "baserom.gba", 0x106BB4, 0x18

	.global gUnk_08106BCC
gUnk_08106BCC:
	.incbin "baserom.gba", 0x106BCC, 0x18

	.global gUnk_08106BE4
gUnk_08106BE4:
	.incbin "baserom.gba", 0x106BE4, 0x48

	.global gUnk_08106C2C
gUnk_08106C2C:
	.incbin "baserom.gba", 0x106C2C, 0x18

	.global gUnk_08106C44
gUnk_08106C44:
	.incbin "baserom.gba", 0x106C44, 0x18

	.global gUnk_08106C5C
gUnk_08106C5C:
	.incbin "baserom.gba", 0x106C5C, 0x18

	.global gUnk_08106C74
gUnk_08106C74:
	.incbin "baserom.gba", 0x106C74, 0x18

	.global gMapIndexedFixturePatch
gMapIndexedFixturePatch:
	.incbin "baserom.gba", 0x106C8C, 0x18

	.global gUnk_08106CA4
gUnk_08106CA4:
	.incbin "baserom.gba", 0x106CA4, 0x18

	.global gUnk_08106CBC
gUnk_08106CBC:
	.incbin "baserom.gba", 0x106CBC, 0x18

	.global gUnk_08106CD4
gUnk_08106CD4:
	.incbin "baserom.gba", 0x106CD4, 0x18

	.global gUnk_08106CEC
gUnk_08106CEC:
	.incbin "baserom.gba", 0x106CEC, 0x18

	.global gUnk_08106D04
gUnk_08106D04:
	.incbin "baserom.gba", 0x106D04, 0x18

	.global gUnk_08106D1C
gUnk_08106D1C:
	.incbin "baserom.gba", 0x106D1C, 0x18

	.global gUnk_08106D34
gUnk_08106D34:
	.incbin "baserom.gba", 0x106D34, 0x18

	.global gUnk_08106D4C
gUnk_08106D4C:
	.incbin "baserom.gba", 0x106D4C, 0x18

	.global gUnk_08106D64
gUnk_08106D64:
	.incbin "baserom.gba", 0x106D64, 0x18

	.global gUnk_08106D7C
gUnk_08106D7C:
	.incbin "baserom.gba", 0x106D7C, 0x18

	.global gUnk_08106D94
gUnk_08106D94:
	.incbin "baserom.gba", 0x106D94, 0x18

	.global gUnk_08106DAC
gUnk_08106DAC:
	.incbin "baserom.gba", 0x106DAC, 0x18

	.global gUnk_08106DC4
gUnk_08106DC4:
	.incbin "baserom.gba", 0x106DC4, 0x18

	.global gUnk_08106DDC
gUnk_08106DDC:
	.incbin "baserom.gba", 0x106DDC, 0x18

	.global gUnk_08106DF4
gUnk_08106DF4:
	.incbin "baserom.gba", 0x106DF4, 0x18

	.global gUnk_08106E0C
gUnk_08106E0C:
	.incbin "baserom.gba", 0x106E0C, 0x288

	.global gWinterDefaultPatchTiles
gWinterDefaultPatchTiles:
	.incbin "baserom.gba", 0x107094, 0x18

	.global gWinterAlternatePatchTiles
gWinterAlternatePatchTiles:
	.incbin "baserom.gba", 0x1070AC, 0x18

	.global gMapBuildingDoorPatch
gMapBuildingDoorPatch:
	.incbin "baserom.gba", 0x1070C4, 0x18

	.global gUnk_081070DC
gUnk_081070DC:
	.incbin "baserom.gba", 0x1070DC, 0x8

	.global gUnk_081070E4
gUnk_081070E4:
	.incbin "baserom.gba", 0x1070E4, 0x8

	.global gUnk_081070EC
gUnk_081070EC:
	.incbin "baserom.gba", 0x1070EC, 0x8

	.global gUnk_081070F4
gUnk_081070F4:
	.incbin "baserom.gba", 0x1070F4, 0x8

	.global gUnk_081070FC
gUnk_081070FC:
	.incbin "baserom.gba", 0x1070FC, 0x8

	.global gUnk_08107104
gUnk_08107104:
	.incbin "baserom.gba", 0x107104, 0x8

	.global gUnk_0810710C
gUnk_0810710C:
	.incbin "baserom.gba", 0x10710C, 0x8

	.global gUnk_08107114
gUnk_08107114:
	.incbin "baserom.gba", 0x107114, 0xC

	.global gUnk_08107120
gUnk_08107120:
	.incbin "baserom.gba", 0x107120, 0xC

	.global gUnk_0810712C
gUnk_0810712C:
	.incbin "baserom.gba", 0x10712C, 0xC

	.global gUnk_08107138
gUnk_08107138:
	.incbin "baserom.gba", 0x107138, 0xC

	.global gUnk_08107144
gUnk_08107144:
	.incbin "baserom.gba", 0x107144, 0x8

	.global gUnk_0810714C
gUnk_0810714C:
	.incbin "baserom.gba", 0x10714C, 0x8

	.global gUnk_08107154
gUnk_08107154:
	.incbin "baserom.gba", 0x107154, 0x8

	.global gUnk_0810715C
gUnk_0810715C:
	.incbin "baserom.gba", 0x10715C, 0xC

	.global gUnk_08107168
gUnk_08107168:
	.incbin "baserom.gba", 0x107168, 0xC

	.global gUnk_08107174
gUnk_08107174:
	.incbin "baserom.gba", 0x107174, 0xC

	.global gUnk_08107180
gUnk_08107180:
	.incbin "baserom.gba", 0x107180, 0xC

	.global gUnk_0810718C
gUnk_0810718C:
	.incbin "baserom.gba", 0x10718C, 0xC

	.global gUnk_08107198
gUnk_08107198:
	.incbin "baserom.gba", 0x107198, 0xC

	.global gUnk_081071A4
gUnk_081071A4:
	.incbin "baserom.gba", 0x1071A4, 0xC

	.global gUnk_081071B0
gUnk_081071B0:
	.incbin "baserom.gba", 0x1071B0, 0xC

	.global gUnk_081071BC
gUnk_081071BC:
	.incbin "baserom.gba", 0x1071BC, 0xC

	.global gUnk_081071C8
gUnk_081071C8:
	.incbin "baserom.gba", 0x1071C8, 0xC

	.global gUnk_081071D4
gUnk_081071D4:
	.incbin "baserom.gba", 0x1071D4, 0xC

	.global gUnk_081071E0
gUnk_081071E0:
	.incbin "baserom.gba", 0x1071E0, 0xC

	.global gUnk_081071EC
gUnk_081071EC:
	.incbin "baserom.gba", 0x1071EC, 0xC

	.global gUnk_081071F8
gUnk_081071F8:
	.incbin "baserom.gba", 0x1071F8, 0xC

	.global gUnk_08107204
gUnk_08107204:
	.include "build/assets/graphics-ui-patch-107204.s"

	.global gUnk_08107230
gUnk_08107230:
	.include "build/assets/graphics-ui-patch-107230.s"

	.global gUnk_0810725C
gUnk_0810725C:
	.include "build/assets/graphics-ui-patch-10725C.s"

	.global gUnk_08107288
gUnk_08107288:
	.include "build/assets/graphics-ui-patch-107288.s"

	.global gUnk_081072B4
gUnk_081072B4:
	.include "build/assets/graphics-ui-patch-1072B4.s"

	.global gUnk_081072E0
gUnk_081072E0:
	.include "build/assets/graphics-ui-patch-1072E0.s"

	.global gUnk_0810730C
gUnk_0810730C:
	.include "build/assets/graphics-ui-patch-10730C.s"

	.global gUnk_08107338
gUnk_08107338:
	.incbin "baserom.gba", 0x107338, 0xC

	.global gUnk_08107344
gUnk_08107344:
	.incbin "baserom.gba", 0x107344, 0x44

	.global gUnk_08107388
gUnk_08107388:
	.incbin "baserom.gba", 0x107388, 0xC

	.global gUnk_08107394
gUnk_08107394:
	.incbin "baserom.gba", 0x107394, 0xC

	.global gUnk_081073A0
gUnk_081073A0:
	.incbin "baserom.gba", 0x1073A0, 0xC

	.global gUnk_081073AC
gUnk_081073AC:
	.incbin "baserom.gba", 0x1073AC, 0xC

	.global gUnk_081073B8
gUnk_081073B8:
	.incbin "baserom.gba", 0x1073B8, 0xC

	.global gMapFixtureColumns
gMapFixtureColumns:
	.incbin "baserom.gba", 0x1073C4, 0x8

	.global gMapSmallFixtureColumns
gMapSmallFixtureColumns:
	.incbin "baserom.gba", 0x1073CC, 0x4

	.global gUnk_081073D0
gUnk_081073D0:
	.incbin "baserom.gba", 0x1073D0, 0x20

	.global gUnk_081073F0
gUnk_081073F0:
	.incbin "baserom.gba", 0x1073F0, 0x10

	.global gUnk_08107400
gUnk_08107400:
	.incbin "baserom.gba", 0x107400, 0x20

	.global gUnk_08107420
gUnk_08107420:
	.incbin "baserom.gba", 0x107420, 0xE

	.global gUnk_0810742E
gUnk_0810742E:
	.incbin "baserom.gba", 0x10742E, 0x3

	.global gUnk_08107431
gUnk_08107431:
	.incbin "baserom.gba", 0x107431, 0x3

	.global gUnk_08107434
gUnk_08107434:
	.incbin "baserom.gba", 0x107434, 0x4

	.global gUnk_08107438
gUnk_08107438:
	.incbin "baserom.gba", 0x107438, 0x18

	.global gUnk_08107450
gUnk_08107450:
	.incbin "baserom.gba", 0x107450, 0x8

	.global gUnk_08107458
gUnk_08107458:
	.incbin "baserom.gba", 0x107458, 0x9E

	.global gUnk_081074F6
gUnk_081074F6:
	.incbin "baserom.gba", 0x1074F6, 0x36

	.global gUnk_0810752C
gUnk_0810752C:
	.incbin "baserom.gba", 0x10752C, 0x14

	.global gUnk_08107540
gUnk_08107540:
	.incbin "baserom.gba", 0x107540, 0x28

	.global gUnk_08107568
gUnk_08107568:
	.incbin "baserom.gba", 0x107568, 0x4

	.global gUnk_0810756C
gUnk_0810756C:
	.incbin "baserom.gba", 0x10756C, 0x1C

	.global gUnk_08107588
gUnk_08107588:
	.incbin "baserom.gba", 0x107588, 0x14

	.global gUnk_0810759C
gUnk_0810759C:
	.incbin "baserom.gba", 0x10759C, 0x14

	.global gUnk_081075B0
.set gUnk_081075B0, gNonScriptText_1075B0
	.include "build/assets/text-tables-1075B0.s" @ slot 0x1075b0, 0x1c

	.global gUnk_081075CC
.set gUnk_081075CC, gNonScriptText_1075CC
	.include "build/assets/text-tables-1075CC.s" @ slot 0x1075cc, 0x4

	.global gUnk_081075D0
.set gUnk_081075D0, gNonScriptText_1075D0
	.include "build/assets/text-tables-1075D0.s" @ slot 0x1075d0, 0x4

	.global gUnk_081075D4
.set gUnk_081075D4, gNonScriptText_1075D4
	.include "build/assets/text-tables-1075D4.s" @ slot 0x1075d4, 0x34

	.global gUnk_08107608
.set gUnk_08107608, gNonScriptText_107608
	.include "build/assets/text-tables-107608.s" @ slot 0x107608, 0xc0

	.global gUnk_081076C8
.set gUnk_081076C8, gNonScriptText_1076C8
	.include "build/assets/text-tables-1076C8.s" @ slot 0x1076c8, 0xdc

	.global gUnk_081077A4
.set gUnk_081077A4, gNonScriptText_1077A4
	.include "build/assets/text-tables-1077A4.s" @ slot 0x1077a4, 0x40

	.global gUnk_081077E4
.set gUnk_081077E4, gNonScriptText_1077E4
	.include "build/assets/text-tables-1077E4.s" @ slot 0x1077e4, 0x14

	.global gUnk_081077F8
.set gUnk_081077F8, gNonScriptText_1077F8
	.include "build/assets/text-tables-1077F8.s" @ slot 0x1077f8, 0x10

	.global gUnk_08107808
.set gUnk_08107808, gNonScriptText_107808
	.include "build/assets/text-tables-107808.s" @ slot 0x107808, 0x10

	.global gUnk_08107818
.set gUnk_08107818, gNonScriptText_107818
	.include "build/assets/text-tables-107818.s" @ slot 0x107818, 0x14

	.global gUnk_0810782C
gUnk_0810782C:
	.incbin "baserom.gba", 0x10782C, 0x8

	.global gUnk_08107834
.set gUnk_08107834, gNonScriptText_107834
	.include "build/assets/text-tables-107834.s" @ slot 0x107834, 0x10

	.global gUnk_08107844
.set gUnk_08107844, gNonScriptText_107844
	.include "build/assets/text-tables-107844.s" @ slot 0x107844, 0xc

	.global gUnk_08107850
.set gUnk_08107850, gNonScriptText_107850
	.include "build/assets/text-tables-107850.s" @ slot 0x107850, 0x2c

	.global gUnk_0810787C
gUnk_0810787C:
	.incbin "baserom.gba", 0x10787C, 0x6

	.global gUnk_08107882
gUnk_08107882:
	.incbin "baserom.gba", 0x107882, 0x8

	.global gUnk_0810788A
gUnk_0810788A:
	.incbin "baserom.gba", 0x10788A, 0x6

	.global gUnk_08107890
gUnk_08107890:
	.incbin "baserom.gba", 0x107890, 0xA

	.global gUnk_0810789A
gUnk_0810789A:
	.incbin "baserom.gba", 0x10789A, 0x6

	.global gUnk_081078A0
gUnk_081078A0:
	.incbin "baserom.gba", 0x1078A0, 0x1C

	.global gUnk_081078BC
gUnk_081078BC:
	.incbin "baserom.gba", 0x1078BC, 0x1

	.global gUnk_081078BD
.set gUnk_081078BD, gNonScriptText_1078BD
	.include "build/assets/text-tables-1078BD.s" @ slot 0x1078bd, 0x107

	.global gUnk_081079C4
.set gUnk_081079C4, gNonScriptText_1079C4
	.include "build/assets/text-tables-1079C4.s" @ slot 0x1079c4, 0x1c

	.global gUnk_081079E0
.set gUnk_081079E0, gNonScriptText_1079E0
	.include "build/assets/text-tables-1079E0.s" @ slot 0x1079e0, 0x50

	.global gUnk_08107A30
.set gUnk_08107A30, gNonScriptText_107A30
	.include "build/assets/text-tables-107A30.s" @ slot 0x107a30, 0x1c

	.global gUnk_08107A4C
.set gUnk_08107A4C, gNonScriptText_107A4C
	.include "build/assets/text-tables-107A4C.s" @ slot 0x107a4c, 0xc

	.global gUnk_08107A58
.set gUnk_08107A58, gNonScriptText_107A58
	.include "build/assets/text-tables-107A58.s" @ slot 0x107a58, 0x10

	.global gUnk_08107A68
.set gUnk_08107A68, gNonScriptText_107A68
	.include "build/assets/text-tables-107A68.s" @ slot 0x107a68, 0x18

	.global gUnk_08107A80
.set gUnk_08107A80, gNonScriptText_107A80
	.include "build/assets/text-tables-107A80.s" @ slot 0x107a80, 0x1c

	.global gUnk_08107A9C
.set gUnk_08107A9C, gNonScriptText_107A9C
	.include "build/assets/text-tables-107A9C.s" @ slot 0x107a9c, 0x18

	.global gUnk_08107AB4
.set gUnk_08107AB4, gNonScriptText_107AB4
	.include "build/assets/text-tables-107AB4.s" @ slot 0x107ab4, 0x8

	.global gUnk_08107ABC
.set gUnk_08107ABC, gNonScriptText_107ABC
	.include "build/assets/text-tables-107ABC.s" @ slot 0x107abc, 0x8

	.global gUnk_08107AC4
.set gUnk_08107AC4, gNonScriptText_107AC4
	.include "build/assets/text-tables-107AC4.s" @ slot 0x107AC4, 0x8

	.global gUnk_08107ACC
gUnk_08107ACC:
	.incbin "baserom.gba", 0x107ACC, 0x30

	.global gUnk_08107AFC
gUnk_08107AFC:
	.incbin "baserom.gba", 0x107AFC, 0x4

	.global gUnk_08107B00
.set gUnk_08107B00, gNonScriptText_107B00
	.include "build/assets/text-tables-107B00.s" @ slot 0x107b00, 0x14

	.global gUnk_08107B14
.set gUnk_08107B14, gNonScriptText_107B14
	.include "build/assets/text-tables-107B14.s" @ slot 0x107b14, 0x8

	.global gUnk_08107B1C
.set gUnk_08107B1C, gNonScriptText_107B1C
	.include "build/assets/text-tables-107B1C.s" @ slot 0x107b1c, 0xc

	.global gUnk_08107B28
.set gUnk_08107B28, gNonScriptText_107B28
	.include "build/assets/text-tables-107B28.s" @ slot 0x107b28, 0x34

	.global gUnk_08107B5C
.set gUnk_08107B5C, gNonScriptText_107B5C
	.include "build/assets/text-tables-107B5C.s" @ slot 0x107b5c, 0xbc

	.global gUnk_08107C18
.set gUnk_08107C18, gNonScriptText_107C18
	.include "build/assets/text-tables-107C18.s" @ slot 0x107c18, 0x98

	.global gUnk_08107CB0
.set gUnk_08107CB0, gNonScriptText_107CB0
	.include "build/assets/text-tables-107CB0.s" @ slot 0x107cb0, 0x30

	.global gUnk_08107CE0
.set gUnk_08107CE0, gNonScriptText_107CE0
	.include "build/assets/text-tables-107CE0.s" @ slot 0x107ce0, 0x1c

	.global gUnk_08107CFC
gUnk_08107CFC:
	.incbin "baserom.gba", 0x107CFC, 0x40

	.global gUnk_08107D3C
gUnk_08107D3C:
	.incbin "baserom.gba", 0x107D3C, 0xA

	.global gUnk_08107D46
gUnk_08107D46:
	.incbin "baserom.gba", 0x107D46, 0x20

	.global gUnk_08107D66
gUnk_08107D66:
	.incbin "baserom.gba", 0x107D66, 0x6

	.global gUnk_08107D6C
gUnk_08107D6C:
	.incbin "baserom.gba", 0x107D6C, 0x4C

	.global gUnk_08107DB8
gUnk_08107DB8:
	.incbin "baserom.gba", 0x107DB8, 0x4

	.global gUnk_08107DBC
gUnk_08107DBC:
	.incbin "baserom.gba", 0x107DBC, 0x1C

	.global gUnk_08107DD8
.set gUnk_08107DD8, gNonScriptText_107DD8
	.include "build/assets/text-tables-107DD8.s" @ slot 0x107dd8, 0x1c

	.global gUnk_08107DF4
.set gUnk_08107DF4, gNonScriptText_107DF4
	.include "build/assets/text-tables-107DF4.s" @ slot 0x107df4, 0x4

	.global gUnk_08107DF8
.set gUnk_08107DF8, gNonScriptText_107DF8
	.include "build/assets/text-tables-107DF8.s" @ slot 0x107df8, 0x4

	.global gUnk_08107DFC
.set gUnk_08107DFC, gNonScriptText_107DFC
	.include "build/assets/text-tables-107DFC.s" @ slot 0x107dfc, 0x28

	.global gUnk_08107E24
.set gUnk_08107E24, gNonScriptText_107E24
	.include "build/assets/text-tables-107E24.s" @ slot 0x107e24, 0x34

	.global gUnk_08107E58
.set gUnk_08107E58, gNonScriptText_107E58
	.include "build/assets/text-tables-107E58.s" @ slot 0x107e58, 0x70

	.global gUnk_08107EC8
.set gUnk_08107EC8, gNonScriptText_107EC8
	.include "build/assets/text-tables-107EC8.s" @ slot 0x107ec8, 0x50

	.global gUnk_08107F18
.set gUnk_08107F18, gNonScriptText_107F18
	.include "build/assets/text-tables-107F18.s" @ slot 0x107f18, 0x14

	.global gUnk_08107F2C
.set gUnk_08107F2C, gNonScriptText_107F2C
	.include "build/assets/text-tables-107F2C.s" @ slot 0x107f2c, 0x10

	.global gUnk_08107F3C
.set gUnk_08107F3C, gNonScriptText_107F3C
	.include "build/assets/text-tables-107F3C.s" @ slot 0x107f3c, 0x10

	.global gUnk_08107F4C
.set gUnk_08107F4C, gNonScriptText_107F4C
	.include "build/assets/text-tables-107F4C.s" @ slot 0x107f4c, 0x14

	.global gUnk_08107F60
gUnk_08107F60:
	.incbin "baserom.gba", 0x107F60, 0x8

	.global gUnk_08107F68
.set gUnk_08107F68, gNonScriptText_107F68
	.include "build/assets/text-tables-107F68.s" @ slot 0x107f68, 0x10

	.global gUnk_08107F78
.set gUnk_08107F78, gNonScriptText_107F78
	.include "build/assets/text-tables-107F78.s" @ slot 0x107f78, 0xc

	.global gUnk_08107F84
.set gUnk_08107F84, gNonScriptText_107F84
	.include "build/assets/text-tables-107F84.s" @ slot 0x107f84, 0x2c

	.global gUnk_08107FB0
gUnk_08107FB0:
	.incbin "baserom.gba", 0x107FB0, 0x16

	.global gUnk_08107FC6
gUnk_08107FC6:
	.incbin "baserom.gba", 0x107FC6, 0x1A

	.global gUnk_08107FE0
gUnk_08107FE0:
	.incbin "baserom.gba", 0x107FE0, 0x20

	.global gUnk_08108000
gUnk_08108000:
	.incbin "baserom.gba", 0x108000, 0x4

	.global gUnk_08108004
gUnk_08108004:
	.incbin "baserom.gba", 0x108004, 0x1C

	.global gUnk_08108020
.set gUnk_08108020, gNonScriptText_108020
	.include "build/assets/text-tables-108020.s" @ slot 0x108020, 0x1c

	.global gUnk_0810803C
.set gUnk_0810803C, gNonScriptText_10803C
	.include "build/assets/text-tables-10803C.s" @ slot 0x10803c, 0x4

	.global gUnk_08108040
.set gUnk_08108040, gNonScriptText_108040
	.include "build/assets/text-tables-108040.s" @ slot 0x108040, 0x4

	.global gUnk_08108044
.set gUnk_08108044, gNonScriptText_108044
	.include "build/assets/text-tables-108044.s" @ slot 0x108044, 0x2c

	.global gUnk_08108070
.set gUnk_08108070, gNonScriptText_108070
	.include "build/assets/text-tables-108070.s" @ slot 0x108070, 0x7c

	.global gUnk_081080EC
.set gUnk_081080EC, gNonScriptText_1080EC
	.include "build/assets/text-tables-1080EC.s" @ slot 0x1080ec, 0x7c

	.global gUnk_08108168
.set gUnk_08108168, gNonScriptText_108168
	.include "build/assets/text-tables-108168.s" @ slot 0x108168, 0x70

	.global gUnk_081081D8
.set gUnk_081081D8, gNonScriptText_1081D8
	.include "build/assets/text-tables-1081D8.s" @ slot 0x1081d8, 0xc

	.global gUnk_081081E4
.set gUnk_081081E4, gNonScriptText_1081E4
	.include "build/assets/text-tables-1081E4.s" @ slot 0x1081e4, 0x10

	.global gUnk_081081F4
.set gUnk_081081F4, gNonScriptText_1081F4
	.include "build/assets/text-tables-1081F4.s" @ slot 0x1081f4, 0x10

	.global gUnk_08108204
.set gUnk_08108204, gNonScriptText_108204
	.include "build/assets/text-tables-108204.s" @ slot 0x108204, 0x14

	.global gUnk_08108218
gUnk_08108218:
	.incbin "baserom.gba", 0x108218, 0x8

	.global gUnk_08108220
.set gUnk_08108220, gNonScriptText_108220
	.include "build/assets/text-tables-108220.s" @ slot 0x108220, 0x10

	.global gUnk_08108230
.set gUnk_08108230, gNonScriptText_108230
	.include "build/assets/text-tables-108230.s" @ slot 0x108230, 0xc

	.global gUnk_0810823C
.set gUnk_0810823C, gNonScriptText_10823C
	.include "build/assets/text-tables-10823C.s" @ slot 0x10823c, 0x2c

	.global gUnk_08108268
gUnk_08108268:
	.incbin "baserom.gba", 0x108268, 0x14

	.global gUnk_0810827C
gUnk_0810827C:
	.incbin "baserom.gba", 0x10827C, 0x10

	.global gUnk_0810828C
gUnk_0810828C:
	.include "build/assets/text-tables-10828C.s" @ slot 0x10828c, 0xf56a

	.global gUnk_081177F6
.set gUnk_081177F6, gNonScriptText_1177F6
	.include "build/assets/text-tables-1177F6.s" @ slot 0x1177f6, 0x16

	.global gUnk_0811780C
.set gUnk_0811780C, gNonScriptText_11780C
	.include "build/assets/text-tables-11780C.s" @ slot 0x11780c, 0x8

	.global gUnk_08117814
.set gUnk_08117814, gNonScriptText_117814
	.include "build/assets/text-tables-117814.s" @ slot 0x117814, 0x14

	.global gUnk_08117828
gUnk_08117828:
	.incbin "baserom.gba", 0x117828, 0x10

	.global gInventorySpecialSlotPosition
gInventorySpecialSlotPosition:
	.incbin "baserom.gba", 0x117838, 0x4

	.global gInventorySlotPositions
gInventorySlotPositions:
	.incbin "baserom.gba", 0x11783C, 0x20

	.global gInventorySpecialSlotCountPosition
gInventorySpecialSlotCountPosition:
	.incbin "baserom.gba", 0x11785C, 0x4

	.global gInventorySlotCountPositions
gInventorySlotCountPositions:
	.incbin "baserom.gba", 0x117860, 0x2C

	.global gUnk_0811788C
gUnk_0811788C:
	.incbin "baserom.gba", 0x11788C, 0x4

	.global gUnk_08117890
gUnk_08117890:
	.incbin "baserom.gba", 0x117890, 0x11C

	.global gUnk_081179AC
.set gUnk_081179AC, gNonScriptText_1179AC
	.include "build/assets/text-tables-1179AC.s" @ slot 0x1179AC, 0x10

	.global gUnk_081179BC
.set gUnk_081179BC, gNonScriptText_1179BC
	.include "build/assets/text-tables-1179BC.s" @ slot 0x1179BC, 0x8

	.global gUnk_081179C4
.set gUnk_081179C4, gNonScriptText_1179C4
	.include "build/assets/text-tables-1179C4.s" @ slot 0x1179C4, 0x4

	.global gUnk_081179C8
.set gUnk_081179C8, gNonScriptText_1179C8
	.include "build/assets/text-tables-1179C8.s" @ slot 0x1179C8, 0x4

	.global gUnk_081179CC
.set gUnk_081179CC, gNonScriptText_1179CC
	.include "build/assets/text-tables-1179CC.s" @ slot 0x1179CC, 0xC

	.global gUnk_081179D8
.set gUnk_081179D8, gNonScriptText_1179D8
	.include "build/assets/text-tables-1179D8.s" @ slot 0x1179D8, 0x8

	.global gUnk_081179E0
.set gUnk_081179E0, gNonScriptText_1179E0
	.include "build/assets/text-tables-1179E0.s" @ slot 0x1179E0, 0x10

	.global gUnk_081179F0
.set gUnk_081179F0, gNonScriptText_1179F0
	.include "build/assets/text-tables-1179F0.s" @ slot 0x1179f0, 0x8

	.global gUnk_081179F8
.set gUnk_081179F8, gNonScriptText_1179F8
	.include "build/assets/text-tables-1179F8.s" @ slot 0x1179F8, 0x4

	.global gUnk_081179FC
.set gUnk_081179FC, gNonScriptText_1179FC
	.include "build/assets/text-tables-1179FC.s" @ slot 0x1179FC, 0x10

	.global gUnk_08117A0C
.set gUnk_08117A0C, gNonScriptText_117A0C
	.include "build/assets/text-tables-117A0C.s" @ slot 0x117a0c, 0x8

	.global gUnk_08117A14
.set gUnk_08117A14, gNonScriptText_117A14
	.include "build/assets/text-tables-117A14.s" @ slot 0x117A14, 0x8

	.global gUnk_08117A1C
.set gUnk_08117A1C, gNonScriptText_117A1C
	.include "build/assets/text-tables-117A1C.s" @ slot 0x117a1c, 0xc

	.global gUnk_08117A28
.set gUnk_08117A28, gNonScriptText_117A28
	.include "build/assets/text-tables-117A28.s" @ slot 0x117A28, 0x8

	.global gUnk_08117A30
.set gUnk_08117A30, gNonScriptText_117A30
	.include "build/assets/text-tables-117A30.s" @ slot 0x117a30, 0x8

	.global gUnk_08117A38
.set gUnk_08117A38, gNonScriptText_117A38
	.include "build/assets/text-tables-117A38.s" @ slot 0x117A38, 0xC

	.global gUnk_08117A44
.set gUnk_08117A44, gNonScriptText_117A44
	.include "build/assets/text-tables-117A44.s" @ slot 0x117A44, 0xC

	.global gUnk_08117A50
.set gUnk_08117A50, gNonScriptText_117A50
	.include "build/assets/text-tables-117A50.s" @ slot 0x117A50, 0xC

	.global gUnk_08117A5C
.set gUnk_08117A5C, gNonScriptText_117A5C
	.include "build/assets/text-tables-117A5C.s" @ slot 0x117A5C, 0x1C

	.global gUnk_08117A78
.set gUnk_08117A78, gNonScriptText_117A78
	.include "build/assets/text-tables-117A78.s" @ slot 0x117A78, 0xC

	.global gUnk_08117A84
gUnk_08117A84:
	.include "build/assets/text-tables-117A84.s" @ slot 0x117a84, 0x20

	.global gUnk_08117AA4
gUnk_08117AA4:
	.include "build/assets/text-tables-117AA4.s" @ slot 0x117aa4, 0x18

	.global gUnk_08117ABC
.set gUnk_08117ABC, gNonScriptText_117ABC
	.include "build/assets/text-tables-117ABC.s" @ slot 0x117abc, 0x20

	.global gUnk_08117ADC
.set gUnk_08117ADC, gNonScriptText_117ADC
	.include "build/assets/text-tables-117ADC.s" @ slot 0x117adc, 0x34

	.global gUnk_08117B10
gUnk_08117B10:
	.incbin "baserom.gba", 0x117B10, 0x10

	.global gUnk_08117B20
gUnk_08117B20:
	.incbin "baserom.gba", 0x117B20, 0xC

	.global gUnk_08117B2C
gUnk_08117B2C:
	.incbin "baserom.gba", 0x117B2C, 0xC

	.global gUnk_08117B38
gUnk_08117B38:
	.incbin "baserom.gba", 0x117B38, 0xC

	.global gUnk_08117B44
gUnk_08117B44:
	.incbin "baserom.gba", 0x117B44, 0xC

	.global gUnk_08117B50
gUnk_08117B50:
	.incbin "baserom.gba", 0x117B50, 0xC

	.global gUnk_08117B5C
gUnk_08117B5C:
	.incbin "baserom.gba", 0x117B5C, 0xC

	.global gUnk_08117B68
gUnk_08117B68:
	.incbin "baserom.gba", 0x117B68, 0xC

	.global gUnk_08117B74
gUnk_08117B74:
	.incbin "baserom.gba", 0x117B74, 0xC

	.global gUnk_08117B80
gUnk_08117B80:
	.incbin "baserom.gba", 0x117B80, 0xC

	.global gUnk_08117B8C
gUnk_08117B8C:
	.incbin "baserom.gba", 0x117B8C, 0xC

	.global gUnk_08117B98
gUnk_08117B98:
	.incbin "baserom.gba", 0x117B98, 0xC

	.global gUnk_08117BA4
gUnk_08117BA4:
	.incbin "baserom.gba", 0x117BA4, 0xC

	.global gUnk_08117BB0
gUnk_08117BB0:
	.incbin "baserom.gba", 0x117BB0, 0xC

	.global gUnk_08117BBC
gUnk_08117BBC:
	.incbin "baserom.gba", 0x117BBC, 0xC

	.global gUnk_08117BC8
gUnk_08117BC8:
	.incbin "baserom.gba", 0x117BC8, 0x118

	.global gMapMeta_117CE0
gMapMeta_117CE0:
	.incbin "baserom.gba", 0x117CE0, 0x30

	.global gMapMeta_117D10
gMapMeta_117D10:
	.incbin "baserom.gba", 0x117D10, 0x413C

	.global gMapMeta_11BE4C
gMapMeta_11BE4C:
	.incbin "baserom.gba", 0x11BE4C, 0x20

	.global gMapMeta_11BE6C
gMapMeta_11BE6C:
	.incbin "baserom.gba", 0x11BE6C, 0x348

	.global gMapMeta_11C1B4
gMapMeta_11C1B4:
	.incbin "baserom.gba", 0x11C1B4, 0x34

	.global gMapMeta_11C1E8
gMapMeta_11C1E8:
	.incbin "baserom.gba", 0x11C1E8, 0x18B0

	.global gMapMeta_11DA98
gMapMeta_11DA98:
	.incbin "baserom.gba", 0x11DA98, 0x34

	.global gMapMeta_11DACC
gMapMeta_11DACC:
	.incbin "baserom.gba", 0x11DACC, 0x348

	.global gMapMeta_11DE14
gMapMeta_11DE14:
	.incbin "baserom.gba", 0x11DE14, 0x30

	.global gMapMeta_11DE44
gMapMeta_11DE44:
	.incbin "baserom.gba", 0x11DE44, 0x370

	.global gMapMeta_11E1B4
gMapMeta_11E1B4:
	.incbin "baserom.gba", 0x11E1B4, 0x28

	.global gMapMeta_11E1DC
gMapMeta_11E1DC:
	.incbin "baserom.gba", 0x11E1DC, 0x78C

	.global gMapMeta_11E968
gMapMeta_11E968:
	.incbin "baserom.gba", 0x11E968, 0x30

	.global gMapMeta_11E998
gMapMeta_11E998:
	.incbin "baserom.gba", 0x11E998, 0x4D0

	.global gMapMeta_11EE68
gMapMeta_11EE68:
	.incbin "baserom.gba", 0x11EE68, 0x48

	.global gMapMeta_11EEB0
gMapMeta_11EEB0:
	.incbin "baserom.gba", 0x11EEB0, 0x3088

	.global gMapMeta_121F38
gMapMeta_121F38:
	.incbin "baserom.gba", 0x121F38, 0x24

	.global gMapMeta_121F5C
gMapMeta_121F5C:
	.incbin "baserom.gba", 0x121F5C, 0x2000

	.global gMapMeta_123F5C
gMapMeta_123F5C:
	.incbin "baserom.gba", 0x123F5C, 0x30

	.global gMapMeta_123F8C
gMapMeta_123F8C:
	.incbin "baserom.gba", 0x123F8C, 0x348

	.global gMapMeta_1242D4
gMapMeta_1242D4:
	.incbin "baserom.gba", 0x1242D4, 0x40

	.global gMapMeta_124314
gMapMeta_124314:
	.incbin "baserom.gba", 0x124314, 0x608

	.global gMapMeta_12491C
gMapMeta_12491C:
	.incbin "baserom.gba", 0x12491C, 0x48

	.global gMapMeta_124964
gMapMeta_124964:
	.incbin "baserom.gba", 0x124964, 0x6A8

	.global gMapMeta_12500C
gMapMeta_12500C:
	.incbin "baserom.gba", 0x12500C, 0x44

	.global gMapMeta_125050
gMapMeta_125050:
	.incbin "baserom.gba", 0x125050, 0x498

	.global gMapMeta_1254E8
gMapMeta_1254E8:
	.incbin "baserom.gba", 0x1254E8, 0x2C

	.global gMapMeta_125514
gMapMeta_125514:
	.incbin "baserom.gba", 0x125514, 0x348

	.global gMapMeta_12585C
gMapMeta_12585C:
	.incbin "baserom.gba", 0x12585C, 0x24

	.global gMapMeta_125880
gMapMeta_125880:
	.incbin "baserom.gba", 0x125880, 0x348

	.global gMapMeta_125BC8
gMapMeta_125BC8:
	.incbin "baserom.gba", 0x125BC8, 0x38

	.global gMapMeta_125C00
gMapMeta_125C00:
	.incbin "baserom.gba", 0x125C00, 0x7B4

	.global gMapMeta_1263B4
gMapMeta_1263B4:
	.incbin "baserom.gba", 0x1263B4, 0x30

	.global gMapMeta_1263E4
gMapMeta_1263E4:
	.incbin "baserom.gba", 0x1263E4, 0x7A0

	.global gMapMeta_126B84
gMapMeta_126B84:
	.incbin "baserom.gba", 0x126B84, 0x30

	.global gMapMeta_126BB4
gMapMeta_126BB4:
	.incbin "baserom.gba", 0x126BB4, 0x7B4

	.global gMapMeta_127368
gMapMeta_127368:
	.incbin "baserom.gba", 0x127368, 0x3C

	.global gMapMeta_1273A4
gMapMeta_1273A4:
	.incbin "baserom.gba", 0x1273A4, 0x7C4

	.global gMapMeta_127B68
gMapMeta_127B68:
	.incbin "baserom.gba", 0x127B68, 0x2C

	.global gMapMeta_127B94
gMapMeta_127B94:
	.incbin "baserom.gba", 0x127B94, 0x78C

	.global gMapMeta_128320
gMapMeta_128320:
	.incbin "baserom.gba", 0x128320, 0x28

	.global gMapMeta_128348
gMapMeta_128348:
	.incbin "baserom.gba", 0x128348, 0x348

	.global gMapMeta_128690
gMapMeta_128690:
	.incbin "baserom.gba", 0x128690, 0x28

	.global gMapMeta_1286B8
gMapMeta_1286B8:
	.incbin "baserom.gba", 0x1286B8, 0x348

	.global gMapMeta_128A00
gMapMeta_128A00:
	.incbin "baserom.gba", 0x128A00, 0x34

	.global gMapMeta_128A34
gMapMeta_128A34:
	.incbin "baserom.gba", 0x128A34, 0x348

	.global gMapMeta_128D7C
gMapMeta_128D7C:
	.incbin "baserom.gba", 0x128D7C, 0x3C

	.global gMapMeta_128DB8
gMapMeta_128DB8:
	.incbin "baserom.gba", 0x128DB8, 0x348

	.global gMapMeta_129100
gMapMeta_129100:
	.incbin "baserom.gba", 0x129100, 0x28

	.global gMapMeta_129128
gMapMeta_129128:
	.incbin "baserom.gba", 0x129128, 0x348

	.global gMapMeta_129470
gMapMeta_129470:
	.incbin "baserom.gba", 0x129470, 0x2C

	.global gMapMeta_12949C
gMapMeta_12949C:
	.incbin "baserom.gba", 0x12949C, 0x458

	.global gMapMeta_1298F4
gMapMeta_1298F4:
	.incbin "baserom.gba", 0x1298F4, 0x34

	.global gMapMeta_129928
gMapMeta_129928:
	.incbin "baserom.gba", 0x129928, 0x684

	.global gMapMeta_129FAC
gMapMeta_129FAC:
	.incbin "baserom.gba", 0x129FAC, 0x34

	.global gMapMeta_129FE0
gMapMeta_129FE0:
	.incbin "baserom.gba", 0x129FE0, 0x5E8

	.global gMapMeta_12A5C8
gMapMeta_12A5C8:
	.incbin "baserom.gba", 0x12A5C8, 0x30

	.global gMapMeta_12A5F8
gMapMeta_12A5F8:
	.incbin "baserom.gba", 0x12A5F8, 0x394

	.global gMapMeta_12A98C
gMapMeta_12A98C:
	.incbin "baserom.gba", 0x12A98C, 0x14

	.global gMapMeta_12A9A0
gMapMeta_12A9A0:
	.incbin "baserom.gba", 0x12A9A0, 0xC00

	.global gMapMeta_12B5A0
gMapMeta_12B5A0:
	.incbin "baserom.gba", 0x12B5A0, 0x84

	.global gMapMeta_12B624
gMapMeta_12B624:
	.incbin "baserom.gba", 0x12B624, 0x3C80

	.global gMapMeta_12F2A4
gMapMeta_12F2A4:
	.incbin "baserom.gba", 0x12F2A4, 0x34

	.global gMapMeta_12F2D8
gMapMeta_12F2D8:
	.incbin "baserom.gba", 0x12F2D8, 0x35C

	.global gMapMeta_12F634
gMapMeta_12F634:
	.incbin "baserom.gba", 0x12F634, 0x28

	.global gMapMeta_12F65C
gMapMeta_12F65C:
	.incbin "baserom.gba", 0x12F65C, 0x348

	.global gMapMeta_12F9A4
gMapMeta_12F9A4:
	.incbin "baserom.gba", 0x12F9A4, 0xC

	.global gMapMeta_12F9B0
gMapMeta_12F9B0:
	.incbin "baserom.gba", 0x12F9B0, 0x30C

	.global gMapMeta_12FCBC
gMapMeta_12FCBC:
	.incbin "baserom.gba", 0x12FCBC, 0x8

	.global gMapMeta_12FCC4
gMapMeta_12FCC4:
	.incbin "baserom.gba", 0x12FCC4, 0x1068

	.global gMapMeta_130D2C
gMapMeta_130D2C:
	.incbin "baserom.gba", 0x130D2C, 0x8

	.global gMapMeta_130D34
gMapMeta_130D34:
	.incbin "baserom.gba", 0x130D34, 0x4EC

	.global gMapMeta_131220
gMapMeta_131220:
	.incbin "baserom.gba", 0x131220, 0x8

	.global gMapMeta_131228
gMapMeta_131228:
	.incbin "baserom.gba", 0x131228, 0x30C

	.global gMapMeta_131534
gMapMeta_131534:
	.incbin "baserom.gba", 0x131534, 0x10

	.global gMapMeta_131544
gMapMeta_131544:
	.incbin "baserom.gba", 0x131544, 0x258

	.global gMapMeta_13179C
gMapMeta_13179C:
	.incbin "baserom.gba", 0x13179C, 0xC

	.global gMapMeta_1317A8
gMapMeta_1317A8:
	.incbin "baserom.gba", 0x1317A8, 0x30C

	.global gMapMeta_131AB4
gMapMeta_131AB4:
	.incbin "baserom.gba", 0x131AB4, 0x8

	.global gMapMeta_131ABC
gMapMeta_131ABC:
	.incbin "baserom.gba", 0x131ABC, 0x18

	.global gMapMeta_131AD4
gMapMeta_131AD4:
	.incbin "baserom.gba", 0x131AD4, 0x28

	.global gMapMeta_131AFC
gMapMeta_131AFC:
	.incbin "baserom.gba", 0x131AFC, 0xD20

	.global gMapMeta_13281C
gMapMeta_13281C:
	.incbin "baserom.gba", 0x13281C, 0x8

	.global gMapMeta_132824
gMapMeta_132824:
	.incbin "baserom.gba", 0x132824, 0x6C

	.global gMapMeta_132890
gMapMeta_132890:
	.incbin "baserom.gba", 0x132890, 0x8

	.global gMapMeta_132898
gMapMeta_132898:
	.incbin "baserom.gba", 0x132898, 0x14

	.global gMapMeta_1328AC
gMapMeta_1328AC:
	.incbin "baserom.gba", 0x1328AC, 0x8

	.global gMapMeta_1328B4
gMapMeta_1328B4:
	.incbin "baserom.gba", 0x1328B4, 0x90

	.global gMapMeta_132944
gMapMeta_132944:
	.incbin "baserom.gba", 0x132944, 0x8

	.global gMapMeta_13294C
gMapMeta_13294C:
	.incbin "baserom.gba", 0x13294C, 0x9C

	.global gMapMeta_1329E8
gMapMeta_1329E8:
	.incbin "baserom.gba", 0x1329E8, 0x8

	.global gMapMeta_1329F0
gMapMeta_1329F0:
	.incbin "baserom.gba", 0x1329F0, 0x288

	.global gMapMeta_132C78
gMapMeta_132C78:
	.incbin "baserom.gba", 0x132C78, 0x20

	.global gMapMeta_132C98
gMapMeta_132C98:
	.incbin "baserom.gba", 0x132C98, 0x348

	.global gMapMeta_132FE0
gMapMeta_132FE0:
	.incbin "baserom.gba", 0x132FE0, 0x1C

	.global gMapMeta_132FFC
gMapMeta_132FFC:
	.incbin "baserom.gba", 0x132FFC, 0x348

	.global gMapMeta_133344
gMapMeta_133344:
	.incbin "baserom.gba", 0x133344, 0x28

	.global gMapMeta_13336C
gMapMeta_13336C:
	.incbin "baserom.gba", 0x13336C, 0x348

	.global gMapMeta_1336B4
gMapMeta_1336B4:
	.incbin "baserom.gba", 0x1336B4, 0x30

	.global gMapMeta_1336E4
gMapMeta_1336E4:
	.incbin "baserom.gba", 0x1336E4, 0x360

	.global gMapMeta_133A44
gMapMeta_133A44:
	.incbin "baserom.gba", 0x133A44, 0x64

	.global gMapMeta_133AA8
gMapMeta_133AA8:
	.incbin "baserom.gba", 0x133AA8, 0xAB0

	.global gMapMeta_134558
gMapMeta_134558:
	.incbin "baserom.gba", 0x134558, 0x3C

	.global gMapMeta_134594
gMapMeta_134594:
	.incbin "baserom.gba", 0x134594, 0x6A4

	.global gMapMeta_134C38
gMapMeta_134C38:
	.incbin "baserom.gba", 0x134C38, 0x30

	.global gMapMeta_134C68
gMapMeta_134C68:
	.incbin "baserom.gba", 0x134C68, 0x348

	.global gMapMeta_134FB0
gMapMeta_134FB0:
	.incbin "baserom.gba", 0x134FB0, 0x4C

	.global gMapMeta_134FFC
gMapMeta_134FFC:
	.incbin "baserom.gba", 0x134FFC, 0x2C30

	.global gMapMeta_137C2C
gMapMeta_137C2C:
	.incbin "baserom.gba", 0x137C2C, 0x10

	.global gMapMeta_137C3C
gMapMeta_137C3C:
	.incbin "baserom.gba", 0x137C3C, 0xE10

	.global gMapMeta_138A4C
gMapMeta_138A4C:
	.incbin "baserom.gba", 0x138A4C, 0x30

	.global gMapMeta_138A7C
gMapMeta_138A7C:
	.incbin "baserom.gba", 0x138A7C, 0x348

	.global gMapMeta_138DC4
gMapMeta_138DC4:
	.incbin "baserom.gba", 0x138DC4, 0x8

	.global gMapMeta_138DCC
gMapMeta_138DCC:
	.incbin "baserom.gba", 0x138DCC, 0x258

	.global gMapMeta_139024
gMapMeta_139024:
	.incbin "baserom.gba", 0x139024, 0x30

	.global gMapMeta_139054
gMapMeta_139054:
	.incbin "baserom.gba", 0x139054, 0x348

	.global gMapMeta_13939C
gMapMeta_13939C:
	.incbin "baserom.gba", 0x13939C, 0x38

	.global gMapMeta_1393D4
gMapMeta_1393D4:
	.incbin "baserom.gba", 0x1393D4, 0x348

	.global gMapMeta_13971C
gMapMeta_13971C:
	.incbin "baserom.gba", 0x13971C, 0x24

	.global gMapMeta_139740
gMapMeta_139740:
	.incbin "baserom.gba", 0x139740, 0x348

	.global gUnk_08139A88
gUnk_08139A88:
	.4byte ply_fine
	.4byte ply_goto
	.4byte ply_patt
	.4byte ply_pend
	.4byte ply_rept
	.4byte ply_fine
	.4byte ply_fine
	.4byte ply_fine
	.4byte ply_fine
	.4byte ply_prio
	.4byte ply_tempo
	.4byte ply_keysh
	.4byte ply_voice
	.4byte ply_vol
	.4byte ply_pan
	.4byte ply_bend
	.4byte ply_bendr
	.4byte ply_lfos
	.4byte ply_lfodl
	.4byte ply_mod
	.4byte ply_modt
	.4byte ply_fine
	.4byte ply_fine
	.4byte ply_tune
	.4byte ply_fine
	.4byte ply_fine
	.4byte ply_fine
	.4byte ply_port
	.4byte ply_fine
	.4byte ply_endtie
	.4byte SampleFreqSet
	.4byte TrackStop
	.4byte FadeOutBody
	.4byte TrkVolPitSet
	.4byte RealClearChain
	.4byte RealClear64byte

	.global gUnk_08139B18
gUnk_08139B18:
	.incbin "baserom.gba", 0x139B18, 0xB4

	.global gUnk_08139BCC
gUnk_08139BCC:
	.incbin "baserom.gba", 0x139BCC, 0x30

	.global gUnk_08139BFC
gUnk_08139BFC:
	.incbin "baserom.gba", 0x139BFC, 0x18

	.global gUnk_08139C14
gUnk_08139C14:
	.incbin "baserom.gba", 0x139C14, 0x84

	.global gUnk_08139C98
gUnk_08139C98:
	.incbin "baserom.gba", 0x139C98, 0x18

	.global gUnk_08139CB0
gUnk_08139CB0:
	.incbin "baserom.gba", 0x139CB0, 0x3C

	.global gUnk_08139CEC
gUnk_08139CEC:
	.incbin "baserom.gba", 0x139CEC, 0x10

	.global gUnk_08139CFC
gUnk_08139CFC:
	.incbin "baserom.gba", 0x139CFC, 0x34

	.global gUnk_08139D30
gUnk_08139D30:
	.4byte ply_xxx
	.4byte ply_xwave
	.4byte ply_xtype
	.4byte ply_xxx
	.4byte ply_xatta
	.4byte ply_xdeca
	.4byte ply_xsust
	.4byte ply_xrele
	.4byte ply_xiecv
	.4byte ply_xiecl
	.4byte ply_xleng
	.4byte ply_xswee
	.include "build/assets/audio-voices.s"
