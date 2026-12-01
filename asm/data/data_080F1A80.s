    .section .rodata

	@ schedules

	@ .incbin "baserom.gba", 0xF1AC0, 0x500

	.incbin "baserom.gba", 0xF1FB4, 12 @ bad_alloc

	.global gPopuriScheduleInfo
gPopuriScheduleInfo:
	.4byte SelectPopuriSchedule
	.4byte 24, .LPopuriSchedules
.LPopuriSchedules: @ In PopuriSchedule order.
	.4byte 0
	.4byte .LPopuriClearWeatherSchedule
	.4byte .LPopuriOtherWeatherSchedule
	.4byte .LPopuriSundayClearSchedule
	.4byte .LPopuriSundayOtherWeatherSchedule
	.4byte .LPopuriSummerSundayClearSchedule
	.4byte .LPopuriMarriedActiveNpcSchedule
	.4byte .LPopuriMarriedActiveNpcVariantSchedule
	.4byte .LPopuriMarriedActiveNpcVariantSundaySchedule
	.4byte .LPopuriMarriedSchedule
	.4byte .LPopuriMarriedVariantSchedule
	.4byte .LPopuriMarriedVariantSundaySchedule
	.4byte .LPopuriMarriedActiveNpcFestivalOrStormSchedule
	.4byte .LPopuriMarriedActiveNpcVariantFestivalOrStormSchedule
	.4byte .LPopuriMarriedFestivalOrStormSchedule
	.4byte .LPopuriMarriedVariantFestivalOrStormSchedule
	.4byte .LPopuriFestivalSchedule
	.4byte .LPopuriAutumn30Schedule
	.4byte .LPopuriWinter14Schedule
	.4byte .LPopuriAfterRivalEventsSummerFestivalSchedule
	.4byte .LPopuriAfterRivalEventsSummerClearSchedule
	.4byte .LPopuriAfterRivalEventsSummerOtherWeatherSchedule
	.4byte .LPopuriMarriedAutumn13Schedule
	.4byte .LPopuriMarriedEventOverrideSchedule

.LPopuriClearWeatherSchedule:
	.2byte 8, 0
	.4byte .LPopuriClearWeatherEntries
.LPopuriOtherWeatherSchedule:
	.2byte 2, 0
	.4byte .LPopuriOtherWeatherEntries
.LPopuriSundayClearSchedule:
	.2byte 11, 0
	.4byte .LPopuriSundayClearEntries
.LPopuriSundayOtherWeatherSchedule:
	.2byte 8, 0
	.4byte .LPopuriSundayOtherWeatherEntries
.LPopuriSummerSundayClearSchedule:
	.2byte 8, 0
	.4byte .LPopuriSummerSundayClearEntries
.LPopuriMarriedActiveNpcSchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedActiveNpcEntries
.LPopuriMarriedActiveNpcVariantSchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedActiveNpcVariantEntries
.LPopuriMarriedActiveNpcVariantSundaySchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedActiveNpcVariantSundayEntries
.LPopuriMarriedSchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedEntries
.LPopuriMarriedVariantSchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedVariantEntries
.LPopuriMarriedVariantSundaySchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedVariantSundayEntries
.LPopuriMarriedActiveNpcFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedActiveNpcFestivalOrStormEntries
.LPopuriMarriedActiveNpcVariantFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedActiveNpcVariantFestivalOrStormEntries
.LPopuriMarriedFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedFestivalOrStormEntries
.LPopuriMarriedVariantFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LPopuriMarriedVariantFestivalOrStormEntries
.LPopuriFestivalSchedule:
	.2byte 1, 0
	.4byte .LPopuriFestivalEntries
.LPopuriAutumn30Schedule:
	.2byte 5, 0
	.4byte .LPopuriAutumn30Entries
.LPopuriWinter14Schedule:
	.2byte 4, 0
	.4byte .LPopuriWinter14Entries
.LPopuriAfterRivalEventsSummerFestivalSchedule:
	.2byte 1, 0
	.4byte .LPopuriAfterRivalEventsSummerFestivalEntries
.LPopuriAfterRivalEventsSummerClearSchedule:
	.2byte 8, 0
	.4byte .LPopuriAfterRivalEventsSummerClearEntries
.LPopuriAfterRivalEventsSummerOtherWeatherSchedule:
	.2byte 2, 0
	.4byte .LPopuriAfterRivalEventsSummerOtherWeatherEntries
.LPopuriMarriedAutumn13Schedule:
	.2byte 3, 0
	.4byte .LPopuriMarriedAutumn13Entries
.LPopuriMarriedEventOverrideSchedule:
	.2byte 1, 0
	.4byte .LPopuriMarriedEventOverrideEntries

	@ Time is minutes since 06:00; route indices refer to the original path records.
	.macro popuri_schedule_entry time, path
	.2byte \time, 0
	.4byte .LPopuriPaths + (\path * 12)
	.endm

.LPopuriClearWeatherEntries:
	popuri_schedule_entry 0, 0
	popuri_schedule_entry 60, 1
	popuri_schedule_entry 98, 2
	popuri_schedule_entry 113, 3
	popuri_schedule_entry 240, 4
	popuri_schedule_entry 256, 5
	popuri_schedule_entry 293, 0
	popuri_schedule_entry 780, 6
.LPopuriOtherWeatherEntries:
	popuri_schedule_entry 0, 0
	popuri_schedule_entry 780, 6
.LPopuriSundayClearEntries:
	popuri_schedule_entry 0, 0
	popuri_schedule_entry 180, 7
	popuri_schedule_entry 227, 8
	popuri_schedule_entry 251, 9
	popuri_schedule_entry 421, 10
	popuri_schedule_entry 446, 11
	popuri_schedule_entry 462, 12
	popuri_schedule_entry 600, 13
	popuri_schedule_entry 608, 14
	popuri_schedule_entry 655, 0
	popuri_schedule_entry 780, 6
.LPopuriSundayOtherWeatherEntries:
	popuri_schedule_entry 0, 0
	popuri_schedule_entry 180, 7
	popuri_schedule_entry 227, 8
	popuri_schedule_entry 251, 9
	popuri_schedule_entry 600, 10
	popuri_schedule_entry 625, 14
	popuri_schedule_entry 672, 0
	popuri_schedule_entry 780, 6
.LPopuriSummerSundayClearEntries:
	popuri_schedule_entry 0, 0
	popuri_schedule_entry 420, 7
	popuri_schedule_entry 467, 15
	popuri_schedule_entry 486, 16
	popuri_schedule_entry 600, 17
	popuri_schedule_entry 620, 14
	popuri_schedule_entry 667, 0
	popuri_schedule_entry 780, 6
.LPopuriMarriedActiveNpcEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 300, 19
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriMarriedActiveNpcVariantEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 180, 0
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriMarriedActiveNpcVariantSundayEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 300, 19
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriMarriedEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 300, 19
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriMarriedVariantEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 180, 0
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriMarriedVariantSundayEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 300, 19
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriMarriedActiveNpcFestivalOrStormEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 300, 19
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriMarriedActiveNpcVariantFestivalOrStormEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 300, 19
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriMarriedFestivalOrStormEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 300, 19
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriMarriedVariantFestivalOrStormEntries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 300, 19
	popuri_schedule_entry 720, 18
	popuri_schedule_entry 840, 20
.LPopuriFestivalEntries:
	popuri_schedule_entry 0, 0
.LPopuriAutumn30Entries:
	popuri_schedule_entry 0, 0
	popuri_schedule_entry 240, 23
	popuri_schedule_entry 250, 21
	popuri_schedule_entry 300, 22
	popuri_schedule_entry 310, 0
.LPopuriWinter14Entries:
	popuri_schedule_entry 0, 23
	popuri_schedule_entry 10, 21
	popuri_schedule_entry 60, 22
	popuri_schedule_entry 70, 0
.LPopuriAfterRivalEventsSummerFestivalEntries:
	popuri_schedule_entry 0, 0
.LPopuriAfterRivalEventsSummerClearEntries:
	popuri_schedule_entry 0, 0
	popuri_schedule_entry 120, 7
	popuri_schedule_entry 167, 15
	popuri_schedule_entry 186, 16
	popuri_schedule_entry 240, 17
	popuri_schedule_entry 260, 14
	popuri_schedule_entry 307, 0
	popuri_schedule_entry 780, 6
.LPopuriAfterRivalEventsSummerOtherWeatherEntries:
	popuri_schedule_entry 0, 0
	popuri_schedule_entry 780, 6
.LPopuriMarriedAutumn13Entries:
	popuri_schedule_entry 0, 18
	popuri_schedule_entry 300, 19
	popuri_schedule_entry 720, 24
.LPopuriMarriedEventOverrideEntries:
	popuri_schedule_entry 0, 20

.LPopuriPaths:
	.4byte .LNpcSchedule_080F2540
	.incbin "baserom.gba", 0xF2418, 0x8
	.4byte .LNpcSchedule_080F2550
	.incbin "baserom.gba", 0xF2424, 0x8
	.4byte .LNpcSchedule_080F2578
	.incbin "baserom.gba", 0xF2430, 0x8
	.4byte .LNpcSchedule_080F25B8
	.incbin "baserom.gba", 0xF243C, 0x8
	.4byte .LNpcSchedule_080F25D8
	.incbin "baserom.gba", 0xF2448, 0x8
	.4byte .LNpcSchedule_080F2618
	.incbin "baserom.gba", 0xF2454, 0x8
	.4byte .LNpcSchedule_080F2640
	.incbin "baserom.gba", 0xF2460, 0x8
	.4byte .LNpcSchedule_080F2650
	.incbin "baserom.gba", 0xF246C, 0x8
	.4byte .LNpcSchedule_080F2688
	.incbin "baserom.gba", 0xF2478, 0x8
	.4byte .LNpcSchedule_080F26B0
	.incbin "baserom.gba", 0xF2484, 0x8
	.4byte .LNpcSchedule_080F26C0
	.incbin "baserom.gba", 0xF2490, 0x8
	.4byte .LNpcSchedule_080F26E8
	.incbin "baserom.gba", 0xF249C, 0x8
	.4byte .LNpcSchedule_080F26F8
	.incbin "baserom.gba", 0xF24A8, 0x8
	.4byte .LNpcSchedule_080F2708
	.incbin "baserom.gba", 0xF24B4, 0x8
	.4byte .LNpcSchedule_080F2718
	.incbin "baserom.gba", 0xF24C0, 0x8
	.4byte .LNpcSchedule_080F2750
	.incbin "baserom.gba", 0xF24CC, 0x14
	.4byte .LNpcSchedule_080F2778
	.incbin "baserom.gba", 0xF24E4, 0x8
	.4byte .LNpcSchedule_080F27A0
	.incbin "baserom.gba", 0xF24F0, 0x8
	.4byte .LNpcSchedule_080F27C0
	.incbin "baserom.gba", 0xF24FC, 0x20
	.4byte .LNpcSchedule_080F27E0
	.incbin "baserom.gba", 0xF2520, 0x8
	.4byte .LNpcSchedule_080F27F0
	.incbin "baserom.gba", 0xF252C, 0x14
.LNpcSchedule_080F2540:
	.incbin "baserom.gba", 0xF2540, 0x10
.LNpcSchedule_080F2550:
	.incbin "baserom.gba", 0xF2550, 0x28
.LNpcSchedule_080F2578:
	.incbin "baserom.gba", 0xF2578, 0x40
.LNpcSchedule_080F25B8:
	.incbin "baserom.gba", 0xF25B8, 0x20
.LNpcSchedule_080F25D8:
	.incbin "baserom.gba", 0xF25D8, 0x40
.LNpcSchedule_080F2618:
	.incbin "baserom.gba", 0xF2618, 0x28
.LNpcSchedule_080F2640:
	.incbin "baserom.gba", 0xF2640, 0x10
.LNpcSchedule_080F2650:
	.incbin "baserom.gba", 0xF2650, 0x38
.LNpcSchedule_080F2688:
	.incbin "baserom.gba", 0xF2688, 0x28
.LNpcSchedule_080F26B0:
	.incbin "baserom.gba", 0xF26B0, 0x10
.LNpcSchedule_080F26C0:
	.incbin "baserom.gba", 0xF26C0, 0x28
.LNpcSchedule_080F26E8:
	.incbin "baserom.gba", 0xF26E8, 0x10
.LNpcSchedule_080F26F8:
	.incbin "baserom.gba", 0xF26F8, 0x10
.LNpcSchedule_080F2708:
	.incbin "baserom.gba", 0xF2708, 0x10
.LNpcSchedule_080F2718:
	.incbin "baserom.gba", 0xF2718, 0x38
.LNpcSchedule_080F2750:
	.incbin "baserom.gba", 0xF2750, 0x28
.LNpcSchedule_080F2778:
	.incbin "baserom.gba", 0xF2778, 0x28
.LNpcSchedule_080F27A0:
	.incbin "baserom.gba", 0xF27A0, 0x20
.LNpcSchedule_080F27C0:
	.incbin "baserom.gba", 0xF27C0, 0x20
.LNpcSchedule_080F27E0:
	.incbin "baserom.gba", 0xF27E0, 0x10
.LNpcSchedule_080F27F0:
	.incbin "baserom.gba", 0xF27F0, 0x1C

	.global gUnk_080F280C
gUnk_080F280C:
	.4byte SelectNpcSchedule_080F280C
	.incbin "baserom.gba", 0xF2810, 0x4
	.4byte .LNpcSchedule_080F2818
.LNpcSchedule_080F2818:
	.incbin "baserom.gba", 0xF2818, 0x4
	.4byte .LNpcSchedule_080F2828
	.4byte .LNpcSchedule_080F2830
	.4byte .LNpcSchedule_080F2838
.LNpcSchedule_080F2828:
	.incbin "baserom.gba", 0xF2828, 0x4
	.4byte .LNpcSchedule_080F2840
.LNpcSchedule_080F2830:
	.incbin "baserom.gba", 0xF2830, 0x4
	.4byte .LNpcSchedule_080F2858
.LNpcSchedule_080F2838:
	.incbin "baserom.gba", 0xF2838, 0x4
	.4byte .LNpcSchedule_080F2898
.LNpcSchedule_080F2840:
	.incbin "baserom.gba", 0xF2840, 0x4
	.4byte .LNpcSchedule_080F28A0
	.incbin "baserom.gba", 0xF2848, 0x4
	.4byte .LNpcSchedule_080F28AC
	.incbin "baserom.gba", 0xF2850, 0x4
	.4byte .LNpcSchedule_080F28A0
.LNpcSchedule_080F2858:
	.incbin "baserom.gba", 0xF2858, 0x4
	.4byte .LNpcSchedule_080F28A0
	.incbin "baserom.gba", 0xF2860, 0x4
	.4byte .LNpcSchedule_080F28AC
	.incbin "baserom.gba", 0xF2868, 0x4
	.4byte .LNpcSchedule_080F28B8
	.incbin "baserom.gba", 0xF2870, 0x4
	.4byte .LNpcSchedule_080F28C4
	.incbin "baserom.gba", 0xF2878, 0x4
	.4byte .LNpcSchedule_080F28D0
	.incbin "baserom.gba", 0xF2880, 0x4
	.4byte .LNpcSchedule_080F28DC
	.incbin "baserom.gba", 0xF2888, 0x4
	.4byte .LNpcSchedule_080F28E8
	.incbin "baserom.gba", 0xF2890, 0x4
	.4byte .LNpcSchedule_080F28A0
.LNpcSchedule_080F2898:
	.incbin "baserom.gba", 0xF2898, 0x4
	.4byte .LNpcSchedule_080F28A0
.LNpcSchedule_080F28A0:
	.incbin "baserom.gba", 0xF28A0, 0xC
.LNpcSchedule_080F28AC:
	.incbin "baserom.gba", 0xF28AC, 0xC
.LNpcSchedule_080F28B8:
	.4byte .LNpcSchedule_080F28F4
	.incbin "baserom.gba", 0xF28BC, 0x8
.LNpcSchedule_080F28C4:
	.4byte .LNpcSchedule_080F292C
	.incbin "baserom.gba", 0xF28C8, 0x8
.LNpcSchedule_080F28D0:
	.incbin "baserom.gba", 0xF28D0, 0xC
.LNpcSchedule_080F28DC:
	.4byte .LNpcSchedule_080F2954
	.incbin "baserom.gba", 0xF28E0, 0x8
.LNpcSchedule_080F28E8:
	.4byte .LNpcSchedule_080F297C
	.incbin "baserom.gba", 0xF28EC, 0x8
.LNpcSchedule_080F28F4:
	.incbin "baserom.gba", 0xF28F4, 0x38
.LNpcSchedule_080F292C:
	.incbin "baserom.gba", 0xF292C, 0x28
.LNpcSchedule_080F2954:
	.incbin "baserom.gba", 0xF2954, 0x28
.LNpcSchedule_080F297C:
	.incbin "baserom.gba", 0xF297C, 0x44

	.global gChildScheduleInfo
gChildScheduleInfo:
	.4byte SelectChildSchedule
	.4byte 6, .LChildSchedules
.LChildSchedules: @ In ChildSchedule order.
	.4byte 0
	.4byte .LChildRegularSchedule
	.4byte .LChildLateMorningSchedule
	.4byte .LChildHomeAllDaySchedule
	.4byte .LChildWalkingAgeSchedule
	.4byte .LChildAutumn13Schedule

.LChildRegularSchedule:
	.2byte 4, 0
	.4byte .LChildRegularEntries
.LChildLateMorningSchedule:
	.2byte 4, 0
	.4byte .LChildLateMorningEntries
.LChildHomeAllDaySchedule:
	.2byte 1, 0
	.4byte .LChildHomeAllDayEntries
.LChildWalkingAgeSchedule:
	.2byte 3, 0
	.4byte .LChildWalkingAgeEntries
.LChildAutumn13Schedule:
	.2byte 2, 0
	.4byte .LChildAutumn13Entries

	@ Time is minutes since 06:00; route indices refer to the original path records.
	.macro child_schedule_entry time, path
	.2byte \time, 0
	.4byte .LChildPaths + (\path * 12)
	.endm

.LChildRegularEntries:
	child_schedule_entry 0, 0
	child_schedule_entry 180, 1
	child_schedule_entry 720, 0
	child_schedule_entry 840, 1
.LChildLateMorningEntries:
	child_schedule_entry 0, 0
	child_schedule_entry 300, 1
	child_schedule_entry 720, 0
	child_schedule_entry 840, 1
.LChildHomeAllDayEntries:
	child_schedule_entry 0, 1
.LChildWalkingAgeEntries:
	child_schedule_entry 0, 2
	child_schedule_entry 300, 3
	child_schedule_entry 720, 1
.LChildAutumn13Entries:
	child_schedule_entry 0, 0
	child_schedule_entry 180, 1

.LChildPaths:
	.incbin "baserom.gba", 0xF2A7C, 0x18
	.4byte .LNpcSchedule_080F2AAC
	.incbin "baserom.gba", 0xF2A98, 0x8
	.4byte .LNpcSchedule_080F2ACC
	.incbin "baserom.gba", 0xF2AA4, 0x8
.LNpcSchedule_080F2AAC:
	.incbin "baserom.gba", 0xF2AAC, 0x20
.LNpcSchedule_080F2ACC:
	.incbin "baserom.gba", 0xF2ACC, 0x2C

	.global gCliffScheduleInfo
gCliffScheduleInfo:
	.4byte SelectCliffSchedule
	.4byte 6, .LCliffSchedules
.LCliffSchedules: @ In CliffSchedule order.
	.4byte 0, .LCliffRegularSchedule, .LCliffWorkingSchedule
	.4byte .LCliffEmployedSaturdaySchedule, .LCliffFestivalSchedule, .LCliffStoryOverrideSchedule

.LCliffRegularSchedule:
	.2byte 5, 0
	.4byte .LCliffRegularEntries
.LCliffWorkingSchedule:
	.2byte 9, 0
	.4byte .LCliffWorkingEntries
.LCliffEmployedSaturdaySchedule:
	.2byte 6, 0
	.4byte .LCliffEmployedSaturdayEntries
.LCliffFestivalSchedule:
	.2byte 1, 0
	.4byte .LCliffFestivalEntries
.LCliffStoryOverrideSchedule:
	.2byte 1, 0
	.4byte .LCliffStoryOverrideEntries

	.macro cliff_schedule_entry time, path
	.2byte \time, 0
	.4byte \path
	.endm

.LCliffRegularEntries:
	cliff_schedule_entry 0, .LCliffStartOfDay
	cliff_schedule_entry 180, .LCliffRegularDeparture
	cliff_schedule_entry 224, .LCliffRegularMidday
	cliff_schedule_entry 605, .LCliffRegularEvening
	cliff_schedule_entry 646, .LCliffStartOfDay
.LCliffWorkingEntries:
	cliff_schedule_entry 0, .LCliffStartOfDay
	cliff_schedule_entry 240, .LCliffWorkDeparture
	cliff_schedule_entry 265, .LCliffWorkMorning
	cliff_schedule_entry 420, .LCliffWorkMidday
	cliff_schedule_entry 427, .LCliffWorkAfternoon
	cliff_schedule_entry 600, .LCliffWorkEvening
	cliff_schedule_entry 667, .LCliffRegularMidday
	cliff_schedule_entry 783, .LCliffRegularEvening
	cliff_schedule_entry 824, .LCliffStartOfDay
.LCliffEmployedSaturdayEntries:
	cliff_schedule_entry 0, .LCliffStartOfDay
	cliff_schedule_entry 420, .LCliffSaturdayOuting
	cliff_schedule_entry 611, .LCliffRegularDeparture
	cliff_schedule_entry 655, .LCliffRegularMidday
	cliff_schedule_entry 780, .LCliffSaturdayReturn
	cliff_schedule_entry 824, .LCliffStartOfDay
.LCliffFestivalEntries:
	cliff_schedule_entry 0, .LCliffStartOfDay
.LCliffStoryOverrideEntries:
	cliff_schedule_entry 0, .LCliffStoryOverridePath

.LCliffStartOfDay:
	.incbin "baserom.gba", 0xF2BF4, 0xC
.LCliffRegularDeparture:
	.4byte .LNpcSchedule_080F2C84
	.incbin "baserom.gba", 0xF2C04, 0x8
.LCliffRegularMidday:
	.incbin "baserom.gba", 0xF2C0C, 0xC
.LCliffRegularEvening:
	.4byte .LNpcSchedule_080F2CBC
	.incbin "baserom.gba", 0xF2C1C, 0x8
.LCliffWorkDeparture:
	.4byte .LNpcSchedule_080F2CE4
	.incbin "baserom.gba", 0xF2C28, 0x8
.LCliffWorkMorning:
	.4byte .LNpcSchedule_080F2D1C
	.incbin "baserom.gba", 0xF2C34, 0x8
.LCliffWorkMidday:
	.4byte .LNpcSchedule_080F2D2C
	.incbin "baserom.gba", 0xF2C40, 0x8
.LCliffWorkAfternoon:
	.incbin "baserom.gba", 0xF2C48, 0xC
.LCliffWorkEvening:
	.4byte .LNpcSchedule_080F2D3C
	.incbin "baserom.gba", 0xF2C58, 0x8
.LCliffSaturdayOuting:
	.incbin "baserom.gba", 0xF2C60, 0xC
.LCliffSaturdayReturn:
	.4byte .LNpcSchedule_080F2D7C
	.incbin "baserom.gba", 0xF2C70, 0x8
.LCliffStoryOverridePath:
	.incbin "baserom.gba", 0xF2C78, 0xC
.LNpcSchedule_080F2C84:
	.incbin "baserom.gba", 0xF2C84, 0x38
.LNpcSchedule_080F2CBC:
	.incbin "baserom.gba", 0xF2CBC, 0x28
.LNpcSchedule_080F2CE4:
	.incbin "baserom.gba", 0xF2CE4, 0x38
.LNpcSchedule_080F2D1C:
	.incbin "baserom.gba", 0xF2D1C, 0x10
.LNpcSchedule_080F2D2C:
	.incbin "baserom.gba", 0xF2D2C, 0x10
.LNpcSchedule_080F2D3C:
	.incbin "baserom.gba", 0xF2D3C, 0x40
.LNpcSchedule_080F2D7C:
	.incbin "baserom.gba", 0xF2D7C, 0x44

	.global gUnk_080F2DC0
gUnk_080F2DC0:
	.4byte SelectNpcSchedule_080F2DC0
	.incbin "baserom.gba", 0xF2DC4, 0x4
	.4byte .LNpcSchedule_080F2DCC
.LNpcSchedule_080F2DCC:
	.incbin "baserom.gba", 0xF2DCC, 0x4
	.4byte .LNpcSchedule_080F2DD8
	.4byte .LNpcSchedule_080F2DE0
.LNpcSchedule_080F2DD8:
	.incbin "baserom.gba", 0xF2DD8, 0x4
	.4byte .LNpcSchedule_080F2DE8
.LNpcSchedule_080F2DE0:
	.incbin "baserom.gba", 0xF2DE0, 0x4
	.4byte .LNpcSchedule_080F2E60
.LNpcSchedule_080F2DE8:
	.incbin "baserom.gba", 0xF2DE8, 0x4
	.4byte .LNpcSchedule_080F2E68
	.incbin "baserom.gba", 0xF2DF0, 0x4
	.4byte .LNpcSchedule_080F2E74
	.incbin "baserom.gba", 0xF2DF8, 0x4
	.4byte .LNpcSchedule_080F2E80
	.incbin "baserom.gba", 0xF2E00, 0x4
	.4byte .LNpcSchedule_080F2E8C
	.incbin "baserom.gba", 0xF2E08, 0x4
	.4byte .LNpcSchedule_080F2E98
	.incbin "baserom.gba", 0xF2E10, 0x4
	.4byte .LNpcSchedule_080F2EA4
	.incbin "baserom.gba", 0xF2E18, 0x4
	.4byte .LNpcSchedule_080F2E68
	.incbin "baserom.gba", 0xF2E20, 0x4
	.4byte .LNpcSchedule_080F2E74
	.incbin "baserom.gba", 0xF2E28, 0x4
	.4byte .LNpcSchedule_080F2EB0
	.incbin "baserom.gba", 0xF2E30, 0x4
	.4byte .LNpcSchedule_080F2EBC
	.incbin "baserom.gba", 0xF2E38, 0x4
	.4byte .LNpcSchedule_080F2EC8
	.incbin "baserom.gba", 0xF2E40, 0x4
	.4byte .LNpcSchedule_080F2ED4
	.incbin "baserom.gba", 0xF2E48, 0x4
	.4byte .LNpcSchedule_080F2EE0
	.incbin "baserom.gba", 0xF2E50, 0x4
	.4byte .LNpcSchedule_080F2EA4
	.incbin "baserom.gba", 0xF2E58, 0x4
	.4byte .LNpcSchedule_080F2E68
.LNpcSchedule_080F2E60:
	.incbin "baserom.gba", 0xF2E60, 0x4
	.4byte .LNpcSchedule_080F2E68
.LNpcSchedule_080F2E68:
	.4byte .LNpcSchedule_080F2EEC
	.incbin "baserom.gba", 0xF2E6C, 0x8
.LNpcSchedule_080F2E74:
	.4byte .LNpcSchedule_080F2EFC
	.incbin "baserom.gba", 0xF2E78, 0x8
.LNpcSchedule_080F2E80:
	.4byte .LNpcSchedule_080F2F2C
	.incbin "baserom.gba", 0xF2E84, 0x8
.LNpcSchedule_080F2E8C:
	.incbin "baserom.gba", 0xF2E8C, 0xC
.LNpcSchedule_080F2E98:
	.4byte .LNpcSchedule_080F2F54
	.incbin "baserom.gba", 0xF2E9C, 0x8
.LNpcSchedule_080F2EA4:
	.4byte .LNpcSchedule_080F2F7C
	.incbin "baserom.gba", 0xF2EA8, 0x8
.LNpcSchedule_080F2EB0:
	.4byte .LNpcSchedule_080F2FAC
	.incbin "baserom.gba", 0xF2EB4, 0x8
.LNpcSchedule_080F2EBC:
	.incbin "baserom.gba", 0xF2EBC, 0xC
.LNpcSchedule_080F2EC8:
	.4byte .LNpcSchedule_080F2FC4
	.incbin "baserom.gba", 0xF2ECC, 0x8
.LNpcSchedule_080F2ED4:
	.incbin "baserom.gba", 0xF2ED4, 0xC
.LNpcSchedule_080F2EE0:
	.4byte .LNpcSchedule_080F2FDC
	.incbin "baserom.gba", 0xF2EE4, 0x8
.LNpcSchedule_080F2EEC:
	.incbin "baserom.gba", 0xF2EEC, 0x10
.LNpcSchedule_080F2EFC:
	.incbin "baserom.gba", 0xF2EFC, 0x30
.LNpcSchedule_080F2F2C:
	.incbin "baserom.gba", 0xF2F2C, 0x28
.LNpcSchedule_080F2F54:
	.incbin "baserom.gba", 0xF2F54, 0x28
.LNpcSchedule_080F2F7C:
	.incbin "baserom.gba", 0xF2F7C, 0x30
.LNpcSchedule_080F2FAC:
	.incbin "baserom.gba", 0xF2FAC, 0x18
.LNpcSchedule_080F2FC4:
	.incbin "baserom.gba", 0xF2FC4, 0x18
.LNpcSchedule_080F2FDC:
	.incbin "baserom.gba", 0xF2FDC, 0x34

	.global gUnk_080F3010
gUnk_080F3010:
	.4byte SelectNpcSchedule_080F3010
	.incbin "baserom.gba", 0xF3014, 0x4
	.4byte .LNpcSchedule_080F301C
.LNpcSchedule_080F301C:
	.incbin "baserom.gba", 0xF301C, 0x4
	.4byte .LNpcSchedule_080F3030
	.4byte .LNpcSchedule_080F3038
	.4byte .LNpcSchedule_080F3040
	.4byte .LNpcSchedule_080F3048
.LNpcSchedule_080F3030:
	.incbin "baserom.gba", 0xF3030, 0x4
	.4byte .LNpcSchedule_080F3050
.LNpcSchedule_080F3038:
	.incbin "baserom.gba", 0xF3038, 0x4
	.4byte .LNpcSchedule_080F3068
.LNpcSchedule_080F3040:
	.incbin "baserom.gba", 0xF3040, 0x4
	.4byte .LNpcSchedule_080F30C8
.LNpcSchedule_080F3048:
	.incbin "baserom.gba", 0xF3048, 0x4
	.4byte .LNpcSchedule_080F3118
.LNpcSchedule_080F3050:
	.incbin "baserom.gba", 0xF3050, 0x4
	.4byte .LNpcSchedule_080F3120
	.incbin "baserom.gba", 0xF3058, 0x4
	.4byte .LNpcSchedule_080F312C
	.incbin "baserom.gba", 0xF3060, 0x4
	.4byte .LNpcSchedule_080F3120
.LNpcSchedule_080F3068:
	.incbin "baserom.gba", 0xF3068, 0x4
	.4byte .LNpcSchedule_080F3120
	.incbin "baserom.gba", 0xF3070, 0x4
	.4byte .LNpcSchedule_080F3138
	.incbin "baserom.gba", 0xF3078, 0x4
	.4byte .LNpcSchedule_080F3144
	.incbin "baserom.gba", 0xF3080, 0x4
	.4byte .LNpcSchedule_080F3150
	.incbin "baserom.gba", 0xF3088, 0x4
	.4byte .LNpcSchedule_080F315C
	.incbin "baserom.gba", 0xF3090, 0x4
	.4byte .LNpcSchedule_080F3168
	.incbin "baserom.gba", 0xF3098, 0x4
	.4byte .LNpcSchedule_080F312C
	.incbin "baserom.gba", 0xF30A0, 0x4
	.4byte .LNpcSchedule_080F3174
	.incbin "baserom.gba", 0xF30A8, 0x4
	.4byte .LNpcSchedule_080F3180
	.incbin "baserom.gba", 0xF30B0, 0x4
	.4byte .LNpcSchedule_080F318C
	.incbin "baserom.gba", 0xF30B8, 0x4
	.4byte .LNpcSchedule_080F312C
	.incbin "baserom.gba", 0xF30C0, 0x4
	.4byte .LNpcSchedule_080F3120
.LNpcSchedule_080F30C8:
	.incbin "baserom.gba", 0xF30C8, 0x4
	.4byte .LNpcSchedule_080F3120
	.incbin "baserom.gba", 0xF30D0, 0x4
	.4byte .LNpcSchedule_080F3198
	.incbin "baserom.gba", 0xF30D8, 0x4
	.4byte .LNpcSchedule_080F31A4
	.incbin "baserom.gba", 0xF30E0, 0x4
	.4byte .LNpcSchedule_080F31B0
	.incbin "baserom.gba", 0xF30E8, 0x4
	.4byte .LNpcSchedule_080F312C
	.incbin "baserom.gba", 0xF30F0, 0x4
	.4byte .LNpcSchedule_080F3174
	.incbin "baserom.gba", 0xF30F8, 0x4
	.4byte .LNpcSchedule_080F3180
	.incbin "baserom.gba", 0xF3100, 0x4
	.4byte .LNpcSchedule_080F318C
	.incbin "baserom.gba", 0xF3108, 0x4
	.4byte .LNpcSchedule_080F312C
	.incbin "baserom.gba", 0xF3110, 0x4
	.4byte .LNpcSchedule_080F3120
.LNpcSchedule_080F3118:
	.incbin "baserom.gba", 0xF3118, 0x4
	.4byte .LNpcSchedule_080F3120
.LNpcSchedule_080F3120:
	.4byte .LNpcSchedule_080F31BC
	.incbin "baserom.gba", 0xF3124, 0x8
.LNpcSchedule_080F312C:
	.incbin "baserom.gba", 0xF312C, 0xC
.LNpcSchedule_080F3138:
	.4byte .LNpcSchedule_080F31DC
	.incbin "baserom.gba", 0xF313C, 0x8
.LNpcSchedule_080F3144:
	.4byte .LNpcSchedule_080F3204
	.incbin "baserom.gba", 0xF3148, 0x8
.LNpcSchedule_080F3150:
	.4byte .LNpcSchedule_080F3284
	.incbin "baserom.gba", 0xF3154, 0x8
.LNpcSchedule_080F315C:
	.4byte .LNpcSchedule_080F32A4
	.incbin "baserom.gba", 0xF3160, 0x8
.LNpcSchedule_080F3168:
	.4byte .LNpcSchedule_080F3324
	.incbin "baserom.gba", 0xF316C, 0x8
.LNpcSchedule_080F3174:
	.4byte .LNpcSchedule_080F334C
	.incbin "baserom.gba", 0xF3178, 0x8
.LNpcSchedule_080F3180:
	.incbin "baserom.gba", 0xF3180, 0xC
.LNpcSchedule_080F318C:
	.4byte .LNpcSchedule_080F3364
	.incbin "baserom.gba", 0xF3190, 0x8
.LNpcSchedule_080F3198:
	.4byte .LNpcSchedule_080F337C
	.incbin "baserom.gba", 0xF319C, 0x8
.LNpcSchedule_080F31A4:
	.incbin "baserom.gba", 0xF31A4, 0xC
.LNpcSchedule_080F31B0:
	.4byte .LNpcSchedule_080F3394
	.incbin "baserom.gba", 0xF31B4, 0x8
.LNpcSchedule_080F31BC:
	.incbin "baserom.gba", 0xF31BC, 0x20
.LNpcSchedule_080F31DC:
	.incbin "baserom.gba", 0xF31DC, 0x28
.LNpcSchedule_080F3204:
	.incbin "baserom.gba", 0xF3204, 0x80
.LNpcSchedule_080F3284:
	.incbin "baserom.gba", 0xF3284, 0x20
.LNpcSchedule_080F32A4:
	.incbin "baserom.gba", 0xF32A4, 0x80
.LNpcSchedule_080F3324:
	.incbin "baserom.gba", 0xF3324, 0x28
.LNpcSchedule_080F334C:
	.incbin "baserom.gba", 0xF334C, 0x18
.LNpcSchedule_080F3364:
	.incbin "baserom.gba", 0xF3364, 0x18
.LNpcSchedule_080F337C:
	.incbin "baserom.gba", 0xF337C, 0x18
.LNpcSchedule_080F3394:
	.incbin "baserom.gba", 0xF3394, 0x24

	.global gUnk_080F33B8
gUnk_080F33B8:
	.4byte SelectNpcSchedule_080F33B8
	.incbin "baserom.gba", 0xF33BC, 0x4
	.4byte .LNpcSchedule_080F33C4
.LNpcSchedule_080F33C4:
	.incbin "baserom.gba", 0xF33C4, 0x4
	.4byte .LNpcSchedule_080F33D0
	.4byte .LNpcSchedule_080F33D8
.LNpcSchedule_080F33D0:
	.incbin "baserom.gba", 0xF33D0, 0x4
	.4byte .LNpcSchedule_080F33E0
.LNpcSchedule_080F33D8:
	.incbin "baserom.gba", 0xF33D8, 0x4
	.4byte .LNpcSchedule_080F33E8
.LNpcSchedule_080F33E0:
	.incbin "baserom.gba", 0xF33E0, 0x4
	.4byte .LNpcSchedule_080F33F0
.LNpcSchedule_080F33E8:
	.incbin "baserom.gba", 0xF33E8, 0x4
	.4byte .LNpcSchedule_080F33F0
.LNpcSchedule_080F33F0:
	.incbin "baserom.gba", 0xF33F0, 0x18

	.global gUnk_080F3408
gUnk_080F3408:
	.4byte SelectNpcSchedule_080F3408
	.incbin "baserom.gba", 0xF340C, 0x4
	.4byte .LNpcSchedule_080F3414
.LNpcSchedule_080F3414:
	.incbin "baserom.gba", 0xF3414, 0x4
	.4byte .LNpcSchedule_080F3428
	.4byte .LNpcSchedule_080F3430
	.4byte .LNpcSchedule_080F3438
	.4byte .LNpcSchedule_080F3440
.LNpcSchedule_080F3428:
	.incbin "baserom.gba", 0xF3428, 0x4
	.4byte .LNpcSchedule_080F3448
.LNpcSchedule_080F3430:
	.incbin "baserom.gba", 0xF3430, 0x4
	.4byte .LNpcSchedule_080F3460
.LNpcSchedule_080F3438:
	.incbin "baserom.gba", 0xF3438, 0x4
	.4byte .LNpcSchedule_080F3498
.LNpcSchedule_080F3440:
	.incbin "baserom.gba", 0xF3440, 0x4
	.4byte .LNpcSchedule_080F34C0
.LNpcSchedule_080F3448:
	.incbin "baserom.gba", 0xF3448, 0x4
	.4byte .LNpcSchedule_080F34C8
	.incbin "baserom.gba", 0xF3450, 0x4
	.4byte .LNpcSchedule_080F34D4
	.incbin "baserom.gba", 0xF3458, 0x4
	.4byte .LNpcSchedule_080F34C8
.LNpcSchedule_080F3460:
	.incbin "baserom.gba", 0xF3460, 0x4
	.4byte .LNpcSchedule_080F34C8
	.incbin "baserom.gba", 0xF3468, 0x4
	.4byte .LNpcSchedule_080F34E0
	.incbin "baserom.gba", 0xF3470, 0x4
	.4byte .LNpcSchedule_080F34EC
	.incbin "baserom.gba", 0xF3478, 0x4
	.4byte .LNpcSchedule_080F34F8
	.incbin "baserom.gba", 0xF3480, 0x4
	.4byte .LNpcSchedule_080F3504
	.incbin "baserom.gba", 0xF3488, 0x4
	.4byte .LNpcSchedule_080F3510
	.incbin "baserom.gba", 0xF3490, 0x4
	.4byte .LNpcSchedule_080F34C8
.LNpcSchedule_080F3498:
	.incbin "baserom.gba", 0xF3498, 0x4
	.4byte .LNpcSchedule_080F34C8
	.incbin "baserom.gba", 0xF34A0, 0x4
	.4byte .LNpcSchedule_080F351C
	.incbin "baserom.gba", 0xF34A8, 0x4
	.4byte .LNpcSchedule_080F3528
	.incbin "baserom.gba", 0xF34B0, 0x4
	.4byte .LNpcSchedule_080F3534
	.incbin "baserom.gba", 0xF34B8, 0x4
	.4byte .LNpcSchedule_080F34C8
.LNpcSchedule_080F34C0:
	.incbin "baserom.gba", 0xF34C0, 0x4
	.4byte .LNpcSchedule_080F34C8
.LNpcSchedule_080F34C8:
	.incbin "baserom.gba", 0xF34C8, 0xC
.LNpcSchedule_080F34D4:
	.incbin "baserom.gba", 0xF34D4, 0xC
.LNpcSchedule_080F34E0:
	.4byte .LNpcSchedule_080F3540
	.incbin "baserom.gba", 0xF34E4, 0x8
.LNpcSchedule_080F34EC:
	.incbin "baserom.gba", 0xF34EC, 0xC
.LNpcSchedule_080F34F8:
	.4byte .LNpcSchedule_080F3558
	.incbin "baserom.gba", 0xF34FC, 0x8
.LNpcSchedule_080F3504:
	.incbin "baserom.gba", 0xF3504, 0xC
.LNpcSchedule_080F3510:
	.4byte .LNpcSchedule_080F3570
	.incbin "baserom.gba", 0xF3514, 0x8
.LNpcSchedule_080F351C:
	.4byte .LNpcSchedule_080F3588
	.incbin "baserom.gba", 0xF3520, 0x8
.LNpcSchedule_080F3528:
	.incbin "baserom.gba", 0xF3528, 0xC
.LNpcSchedule_080F3534:
	.4byte .LNpcSchedule_080F35B0
	.incbin "baserom.gba", 0xF3538, 0x8
.LNpcSchedule_080F3540:
	.incbin "baserom.gba", 0xF3540, 0x18
.LNpcSchedule_080F3558:
	.incbin "baserom.gba", 0xF3558, 0x18
.LNpcSchedule_080F3570:
	.incbin "baserom.gba", 0xF3570, 0x18
.LNpcSchedule_080F3588:
	.incbin "baserom.gba", 0xF3588, 0x28
.LNpcSchedule_080F35B0:
	.incbin "baserom.gba", 0xF35B0, 0x34

	.global gKarenScheduleInfo
gKarenScheduleInfo:
	.4byte SelectKarenSchedule
	.4byte 24, .LKarenSchedules
.LKarenSchedules: @ In KarenSchedule order.
	.4byte 0
	.4byte .LKarenClearSchedule
	.4byte .LKarenOtherWeatherSchedule
	.4byte .LKarenSundaySchedule
	.4byte .LKarenTuesdayClearSchedule
	.4byte .LKarenTuesdayOtherWeatherSchedule
	.4byte .LKarenAfterRivalEventsSchedule
	.4byte .LKarenAfterRivalEventsSundaySchedule
	.4byte .LKarenFestivalSchedule
	.4byte .LKarenWinter14Schedule
	.4byte .LKarenAfterRivalEventsFestivalSchedule
	.4byte .LKarenMarriedActiveNpcSchedule
	.4byte .LKarenMarriedActiveNpcVariantSchedule
	.4byte .LKarenMarriedActiveNpcVariantSundayTuesdaySchedule
	.4byte .LKarenMarriedSchedule
	.4byte .LKarenMarriedVariantSchedule
	.4byte .LKarenMarriedVariantSundayTuesdaySchedule
	.4byte .LKarenMarriedActiveNpcFestivalOrStormSchedule
	.4byte .LKarenMarriedActiveNpcVariantFestivalOrStormSchedule
	.4byte .LKarenMarriedFestivalOrStormSchedule
	.4byte .LKarenMarriedVariantFestivalOrStormSchedule
	.4byte .LKarenMarriedAutumn9Schedule
	.4byte .LKarenMarriedAutumn13Schedule
	.4byte .LKarenMarriedEventOverrideSchedule

.LKarenClearSchedule:
	.2byte 13, 0
	.4byte .LKarenClearEntries
.LKarenOtherWeatherSchedule:
	.2byte 5, 0
	.4byte .LKarenOtherWeatherEntries
.LKarenSundaySchedule:
	.2byte 6, 0
	.4byte .LKarenSundayEntries
.LKarenTuesdayClearSchedule:
	.2byte 15, 0
	.4byte .LKarenTuesdayClearEntries
.LKarenTuesdayOtherWeatherSchedule:
	.2byte 13, 0
	.4byte .LKarenTuesdayOtherWeatherEntries
.LKarenAfterRivalEventsSchedule:
	.2byte 6, 0
	.4byte .LKarenAfterRivalEventsEntries
.LKarenAfterRivalEventsSundaySchedule:
	.2byte 7, 0
	.4byte .LKarenAfterRivalEventsSundayEntries
.LKarenFestivalSchedule:
	.2byte 1, 0
	.4byte .LKarenFestivalEntries
.LKarenWinter14Schedule:
	.2byte 5, 0
	.4byte .LKarenWinter14Entries
.LKarenAfterRivalEventsFestivalSchedule:
	.2byte 1, 0
	.4byte .LKarenAfterRivalEventsFestivalEntries
.LKarenMarriedActiveNpcSchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedActiveNpcEntries
.LKarenMarriedActiveNpcVariantSchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedActiveNpcVariantEntries
.LKarenMarriedActiveNpcVariantSundayTuesdaySchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedActiveNpcVariantSundayTuesdayEntries
.LKarenMarriedSchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedEntries
.LKarenMarriedVariantSchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedVariantEntries
.LKarenMarriedVariantSundayTuesdaySchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedVariantSundayTuesdayEntries
.LKarenMarriedActiveNpcFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedActiveNpcFestivalOrStormEntries
.LKarenMarriedActiveNpcVariantFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedActiveNpcVariantFestivalOrStormEntries
.LKarenMarriedFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedFestivalOrStormEntries
.LKarenMarriedVariantFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LKarenMarriedVariantFestivalOrStormEntries
.LKarenMarriedAutumn9Schedule:
	.2byte 4, 0
	.4byte .LKarenMarriedAutumn9Entries
.LKarenMarriedAutumn13Schedule:
	.2byte 3, 0
	.4byte .LKarenMarriedAutumn13Entries
.LKarenMarriedEventOverrideSchedule:
	.2byte 1, 0
	.4byte .LKarenMarriedEventOverrideEntries

	@ Time is minutes since 06:00; route indices refer to the original path records.
	.macro karen_schedule_entry time, path
	.2byte \time, 0
	.4byte .LKarenPaths + (\path * 12)
	.endm

.LKarenClearEntries:
	karen_schedule_entry 0, 0
	karen_schedule_entry 120, 1
	karen_schedule_entry 126, 2
	karen_schedule_entry 240, 3
	karen_schedule_entry 246, 0
	karen_schedule_entry 420, 4
	karen_schedule_entry 600, 0
	karen_schedule_entry 780, 5
	karen_schedule_entry 826, 6
	karen_schedule_entry 843, 7
	karen_schedule_entry 960, 8
	karen_schedule_entry 978, 9
	karen_schedule_entry 1023, 0
.LKarenOtherWeatherEntries:
	karen_schedule_entry 0, 0
	karen_schedule_entry 120, 4
	karen_schedule_entry 240, 0
	karen_schedule_entry 420, 4
	karen_schedule_entry 600, 0
.LKarenSundayEntries:
	karen_schedule_entry 0, 0
	karen_schedule_entry 120, 4
	karen_schedule_entry 780, 11
	karen_schedule_entry 809, 10
	karen_schedule_entry 969, 12
	karen_schedule_entry 998, 0
.LKarenTuesdayClearEntries:
	karen_schedule_entry 0, 0
	karen_schedule_entry 120, 1
	karen_schedule_entry 126, 2
	karen_schedule_entry 240, 3
	karen_schedule_entry 246, 0
	karen_schedule_entry 420, 5
	karen_schedule_entry 466, 13
	karen_schedule_entry 480, 14
	karen_schedule_entry 600, 15
	karen_schedule_entry 615, 9
	karen_schedule_entry 660, 0
	karen_schedule_entry 780, 11
	karen_schedule_entry 809, 10
	karen_schedule_entry 969, 12
	karen_schedule_entry 998, 0
.LKarenTuesdayOtherWeatherEntries:
	karen_schedule_entry 0, 0
	karen_schedule_entry 120, 4
	karen_schedule_entry 240, 0
	karen_schedule_entry 420, 5
	karen_schedule_entry 466, 16
	karen_schedule_entry 489, 17
	karen_schedule_entry 600, 18
	karen_schedule_entry 623, 9
	karen_schedule_entry 668, 0
	karen_schedule_entry 780, 11
	karen_schedule_entry 809, 10
	karen_schedule_entry 969, 12
	karen_schedule_entry 998, 0
.LKarenAfterRivalEventsEntries:
	karen_schedule_entry 0, 20
	karen_schedule_entry 120, 21
	karen_schedule_entry 125, 22
	karen_schedule_entry 240, 23
	karen_schedule_entry 245, 19
	karen_schedule_entry 780, 20
.LKarenAfterRivalEventsSundayEntries:
	karen_schedule_entry 0, 20
	karen_schedule_entry 65, 24
	karen_schedule_entry 95, 25
	karen_schedule_entry 140, 4
	karen_schedule_entry 780, 32
	karen_schedule_entry 826, 33
	karen_schedule_entry 856, 20
.LKarenFestivalEntries:
	karen_schedule_entry 0, 0
.LKarenWinter14Entries:
	karen_schedule_entry 0, 0
	karen_schedule_entry 360, 26
	karen_schedule_entry 370, 27
	karen_schedule_entry 420, 31
	karen_schedule_entry 430, 0
.LKarenAfterRivalEventsFestivalEntries:
	karen_schedule_entry 0, 19
.LKarenMarriedActiveNpcEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 300, 28
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedActiveNpcVariantEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 180, 4
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedActiveNpcVariantSundayTuesdayEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 300, 28
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 300, 28
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedVariantEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 180, 4
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedVariantSundayTuesdayEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 300, 28
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedActiveNpcFestivalOrStormEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 300, 28
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedActiveNpcVariantFestivalOrStormEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 300, 28
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedFestivalOrStormEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 300, 28
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedVariantFestivalOrStormEntries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 300, 28
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedAutumn9Entries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 240, 34
	karen_schedule_entry 720, 30
	karen_schedule_entry 840, 29
.LKarenMarriedAutumn13Entries:
	karen_schedule_entry 0, 30
	karen_schedule_entry 300, 28
	karen_schedule_entry 720, 34
.LKarenMarriedEventOverrideEntries:
	karen_schedule_entry 0, 29

.LKarenPaths:
	.4byte .LNpcSchedule_080F3C6C
	.incbin "baserom.gba", 0xF3ACC, 0x8
	.4byte .LNpcSchedule_080F3C8C
	.incbin "baserom.gba", 0xF3AD8, 0x14
	.4byte .LNpcSchedule_080F3CA4
	.incbin "baserom.gba", 0xF3AF0, 0x8
	.4byte .LNpcSchedule_080F3CBC
	.incbin "baserom.gba", 0xF3AFC, 0x8
	.4byte .LNpcSchedule_080F3CCC
	.incbin "baserom.gba", 0xF3B08, 0x8
	.4byte .LNpcSchedule_080F3CF4
	.incbin "baserom.gba", 0xF3B14, 0x8
	.4byte .LNpcSchedule_080F3D1C
	.incbin "baserom.gba", 0xF3B20, 0x8
	.4byte .LNpcSchedule_080F3D2C
	.incbin "baserom.gba", 0xF3B2C, 0x8
	.4byte .LNpcSchedule_080F3D54
	.incbin "baserom.gba", 0xF3B38, 0x14
	.4byte .LNpcSchedule_080F3D7C
	.incbin "baserom.gba", 0xF3B50, 0x8
	.4byte .LNpcSchedule_080F3DA4
	.incbin "baserom.gba", 0xF3B5C, 0x8
	.4byte .LNpcSchedule_080F3DCC
	.incbin "baserom.gba", 0xF3B68, 0x14
	.4byte .LNpcSchedule_080F3E0C
	.incbin "baserom.gba", 0xF3B80, 0x8
	.4byte .LNpcSchedule_080F3E4C
	.incbin "baserom.gba", 0xF3B8C, 0x8
	.4byte .LNpcSchedule_080F3E64
	.incbin "baserom.gba", 0xF3B98, 0x8
	.4byte .LNpcSchedule_080F3E74
	.incbin "baserom.gba", 0xF3BA4, 0x20
	.4byte .LNpcSchedule_080F3E8C
	.incbin "baserom.gba", 0xF3BC8, 0x8
	.4byte .LNpcSchedule_080F3EA4
	.incbin "baserom.gba", 0xF3BD4, 0x8
	.4byte .LNpcSchedule_080F3EB4
	.incbin "baserom.gba", 0xF3BE0, 0x8
	.4byte .LNpcSchedule_080F3ECC
	.incbin "baserom.gba", 0xF3BEC, 0x8
	.4byte .LNpcSchedule_080F3EF4
	.incbin "baserom.gba", 0xF3BF8, 0x8
	.4byte .LNpcSchedule_080F3F1C
	.incbin "baserom.gba", 0xF3C04, 0x14
	.4byte .LNpcSchedule_080F3F2C
	.incbin "baserom.gba", 0xF3C1C, 0x14
	.4byte .LNpcSchedule_080F3F4C
	.incbin "baserom.gba", 0xF3C34, 0x8
	.4byte .LNpcSchedule_080F3F6C
	.incbin "baserom.gba", 0xF3C40, 0x8
	.4byte .LNpcSchedule_080F3F7C
	.incbin "baserom.gba", 0xF3C4C, 0x8
	.4byte .LNpcSchedule_080F3FA4
	.incbin "baserom.gba", 0xF3C58, 0x14
.LNpcSchedule_080F3C6C:
	.incbin "baserom.gba", 0xF3C6C, 0x20
.LNpcSchedule_080F3C8C:
	.incbin "baserom.gba", 0xF3C8C, 0x18
.LNpcSchedule_080F3CA4:
	.incbin "baserom.gba", 0xF3CA4, 0x18
.LNpcSchedule_080F3CBC:
	.incbin "baserom.gba", 0xF3CBC, 0x10
.LNpcSchedule_080F3CCC:
	.incbin "baserom.gba", 0xF3CCC, 0x28
.LNpcSchedule_080F3CF4:
	.incbin "baserom.gba", 0xF3CF4, 0x28
.LNpcSchedule_080F3D1C:
	.incbin "baserom.gba", 0xF3D1C, 0x10
.LNpcSchedule_080F3D2C:
	.incbin "baserom.gba", 0xF3D2C, 0x28
.LNpcSchedule_080F3D54:
	.incbin "baserom.gba", 0xF3D54, 0x28
.LNpcSchedule_080F3D7C:
	.incbin "baserom.gba", 0xF3D7C, 0x28
.LNpcSchedule_080F3DA4:
	.incbin "baserom.gba", 0xF3DA4, 0x28
.LNpcSchedule_080F3DCC:
	.incbin "baserom.gba", 0xF3DCC, 0x40
.LNpcSchedule_080F3E0C:
	.incbin "baserom.gba", 0xF3E0C, 0x40
.LNpcSchedule_080F3E4C:
	.incbin "baserom.gba", 0xF3E4C, 0x18
.LNpcSchedule_080F3E64:
	.incbin "baserom.gba", 0xF3E64, 0x10
.LNpcSchedule_080F3E74:
	.incbin "baserom.gba", 0xF3E74, 0x18
.LNpcSchedule_080F3E8C:
	.incbin "baserom.gba", 0xF3E8C, 0x18
.LNpcSchedule_080F3EA4:
	.incbin "baserom.gba", 0xF3EA4, 0x10
.LNpcSchedule_080F3EB4:
	.incbin "baserom.gba", 0xF3EB4, 0x18
.LNpcSchedule_080F3ECC:
	.incbin "baserom.gba", 0xF3ECC, 0x28
.LNpcSchedule_080F3EF4:
	.incbin "baserom.gba", 0xF3EF4, 0x28
.LNpcSchedule_080F3F1C:
	.incbin "baserom.gba", 0xF3F1C, 0x10
.LNpcSchedule_080F3F2C:
	.incbin "baserom.gba", 0xF3F2C, 0x20
.LNpcSchedule_080F3F4C:
	.incbin "baserom.gba", 0xF3F4C, 0x20
.LNpcSchedule_080F3F6C:
	.incbin "baserom.gba", 0xF3F6C, 0x10
.LNpcSchedule_080F3F7C:
	.incbin "baserom.gba", 0xF3F7C, 0x28
.LNpcSchedule_080F3FA4:
	.incbin "baserom.gba", 0xF3FA4, 0x34

	.global gUnk_080F3FD8
gUnk_080F3FD8:
	.4byte SelectNpcSchedule_080F3FD8
	.incbin "baserom.gba", 0xF3FDC, 0x4
	.4byte .LNpcSchedule_080F3FE4
.LNpcSchedule_080F3FE4:
	.incbin "baserom.gba", 0xF3FE4, 0x4
	.4byte .LNpcSchedule_080F3FF8
	.4byte .LNpcSchedule_080F4000
	.4byte .LNpcSchedule_080F4008
	.4byte .LNpcSchedule_080F4010
.LNpcSchedule_080F3FF8:
	.incbin "baserom.gba", 0xF3FF8, 0x4
	.4byte .LNpcSchedule_080F4018
.LNpcSchedule_080F4000:
	.incbin "baserom.gba", 0xF4000, 0x4
	.4byte .LNpcSchedule_080F4050
.LNpcSchedule_080F4008:
	.incbin "baserom.gba", 0xF4008, 0x4
	.4byte .LNpcSchedule_080F4068
.LNpcSchedule_080F4010:
	.incbin "baserom.gba", 0xF4010, 0x4
	.4byte .LNpcSchedule_080F40C0
.LNpcSchedule_080F4018:
	.incbin "baserom.gba", 0xF4018, 0x4
	.4byte .LNpcSchedule_080F40C8
	.incbin "baserom.gba", 0xF4020, 0x4
	.4byte .LNpcSchedule_080F40D4
	.incbin "baserom.gba", 0xF4028, 0x4
	.4byte .LNpcSchedule_080F40E0
	.incbin "baserom.gba", 0xF4030, 0x4
	.4byte .LNpcSchedule_080F40EC
	.incbin "baserom.gba", 0xF4038, 0x4
	.4byte .LNpcSchedule_080F40F8
	.incbin "baserom.gba", 0xF4040, 0x4
	.4byte .LNpcSchedule_080F4104
	.incbin "baserom.gba", 0xF4048, 0x4
	.4byte .LNpcSchedule_080F40C8
.LNpcSchedule_080F4050:
	.incbin "baserom.gba", 0xF4050, 0x4
	.4byte .LNpcSchedule_080F40C8
	.incbin "baserom.gba", 0xF4058, 0x4
	.4byte .LNpcSchedule_080F4158
	.incbin "baserom.gba", 0xF4060, 0x4
	.4byte .LNpcSchedule_080F40C8
.LNpcSchedule_080F4068:
	.incbin "baserom.gba", 0xF4068, 0x4
	.4byte .LNpcSchedule_080F40C8
	.incbin "baserom.gba", 0xF4070, 0x4
	.4byte .LNpcSchedule_080F40D4
	.incbin "baserom.gba", 0xF4078, 0x4
	.4byte .LNpcSchedule_080F4110
	.incbin "baserom.gba", 0xF4080, 0x4
	.4byte .LNpcSchedule_080F411C
	.incbin "baserom.gba", 0xF4088, 0x4
	.4byte .LNpcSchedule_080F4128
	.incbin "baserom.gba", 0xF4090, 0x4
	.4byte .LNpcSchedule_080F4134
	.incbin "baserom.gba", 0xF4098, 0x4
	.4byte .LNpcSchedule_080F4140
	.incbin "baserom.gba", 0xF40A0, 0x4
	.4byte .LNpcSchedule_080F414C
	.incbin "baserom.gba", 0xF40A8, 0x4
	.4byte .LNpcSchedule_080F4164
	.incbin "baserom.gba", 0xF40B0, 0x4
	.4byte .LNpcSchedule_080F4170
	.incbin "baserom.gba", 0xF40B8, 0x4
	.4byte .LNpcSchedule_080F40C8
.LNpcSchedule_080F40C0:
	.incbin "baserom.gba", 0xF40C0, 0x4
	.4byte .LNpcSchedule_080F40C8
.LNpcSchedule_080F40C8:
	.4byte .LNpcSchedule_080F417C
	.incbin "baserom.gba", 0xF40CC, 0x8
.LNpcSchedule_080F40D4:
	.4byte .LNpcSchedule_080F418C
	.incbin "baserom.gba", 0xF40D8, 0x8
.LNpcSchedule_080F40E0:
	.4byte .LNpcSchedule_080F41B4
	.incbin "baserom.gba", 0xF40E4, 0x8
.LNpcSchedule_080F40EC:
	.incbin "baserom.gba", 0xF40EC, 0xC
.LNpcSchedule_080F40F8:
	.4byte .LNpcSchedule_080F41C4
	.incbin "baserom.gba", 0xF40FC, 0x8
.LNpcSchedule_080F4104:
	.4byte .LNpcSchedule_080F41D4
	.incbin "baserom.gba", 0xF4108, 0x8
.LNpcSchedule_080F4110:
	.4byte .LNpcSchedule_080F41FC
	.incbin "baserom.gba", 0xF4114, 0x8
.LNpcSchedule_080F411C:
	.incbin "baserom.gba", 0xF411C, 0xC
.LNpcSchedule_080F4128:
	.4byte .LNpcSchedule_080F4234
	.incbin "baserom.gba", 0xF412C, 0x8
.LNpcSchedule_080F4134:
	.incbin "baserom.gba", 0xF4134, 0xC
.LNpcSchedule_080F4140:
	.4byte .LNpcSchedule_080F426C
	.incbin "baserom.gba", 0xF4144, 0x8
.LNpcSchedule_080F414C:
	.4byte .LNpcSchedule_080F4294
	.incbin "baserom.gba", 0xF4150, 0x8
.LNpcSchedule_080F4158:
	.4byte .LNpcSchedule_080F42BC
	.incbin "baserom.gba", 0xF415C, 0x8
.LNpcSchedule_080F4164:
	.incbin "baserom.gba", 0xF4164, 0xC
.LNpcSchedule_080F4170:
	.4byte .LNpcSchedule_080F42CC
	.incbin "baserom.gba", 0xF4174, 0x8
.LNpcSchedule_080F417C:
	.incbin "baserom.gba", 0xF417C, 0x10
.LNpcSchedule_080F418C:
	.incbin "baserom.gba", 0xF418C, 0x28
.LNpcSchedule_080F41B4:
	.incbin "baserom.gba", 0xF41B4, 0x10
.LNpcSchedule_080F41C4:
	.incbin "baserom.gba", 0xF41C4, 0x10
.LNpcSchedule_080F41D4:
	.incbin "baserom.gba", 0xF41D4, 0x28
.LNpcSchedule_080F41FC:
	.incbin "baserom.gba", 0xF41FC, 0x38
.LNpcSchedule_080F4234:
	.incbin "baserom.gba", 0xF4234, 0x38
.LNpcSchedule_080F426C:
	.incbin "baserom.gba", 0xF426C, 0x28
.LNpcSchedule_080F4294:
	.incbin "baserom.gba", 0xF4294, 0x28
.LNpcSchedule_080F42BC:
	.incbin "baserom.gba", 0xF42BC, 0x10
.LNpcSchedule_080F42CC:
	.incbin "baserom.gba", 0xF42CC, 0x24

	.global gUnk_080F42F0
gUnk_080F42F0:
	.4byte SelectNpcSchedule_080F42F0
	.incbin "baserom.gba", 0xF42F4, 0x4
	.4byte .LNpcSchedule_080F42FC
.LNpcSchedule_080F42FC:
	.incbin "baserom.gba", 0xF42FC, 0x4
	.4byte .LNpcSchedule_080F430C
	.4byte .LNpcSchedule_080F4314
	.4byte .LNpcSchedule_080F431C
.LNpcSchedule_080F430C:
	.incbin "baserom.gba", 0xF430C, 0x4
	.4byte .LNpcSchedule_080F4324
.LNpcSchedule_080F4314:
	.incbin "baserom.gba", 0xF4314, 0x4
	.4byte .LNpcSchedule_080F4354
.LNpcSchedule_080F431C:
	.incbin "baserom.gba", 0xF431C, 0x4
	.4byte .LNpcSchedule_080F435C
.LNpcSchedule_080F4324:
	.incbin "baserom.gba", 0xF4324, 0x4
	.4byte .LNpcSchedule_080F4374
	.incbin "baserom.gba", 0xF432C, 0x4
	.4byte .LNpcSchedule_080F4380
	.incbin "baserom.gba", 0xF4334, 0x4
	.4byte .LNpcSchedule_080F438C
	.incbin "baserom.gba", 0xF433C, 0x4
	.4byte .LNpcSchedule_080F4380
	.incbin "baserom.gba", 0xF4344, 0x4
	.4byte .LNpcSchedule_080F438C
	.incbin "baserom.gba", 0xF434C, 0x4
	.4byte .LNpcSchedule_080F4380
.LNpcSchedule_080F4354:
	.incbin "baserom.gba", 0xF4354, 0x4
	.4byte .LNpcSchedule_080F4374
.LNpcSchedule_080F435C:
	.incbin "baserom.gba", 0xF435C, 0x4
	.4byte .LNpcSchedule_080F4398
	.incbin "baserom.gba", 0xF4364, 0x4
	.4byte .LNpcSchedule_080F43A4
	.incbin "baserom.gba", 0xF436C, 0x4
	.4byte .LNpcSchedule_080F4374
.LNpcSchedule_080F4374:
	.4byte .LNpcSchedule_080F43B0
	.incbin "baserom.gba", 0xF4378, 0x8
.LNpcSchedule_080F4380:
	.incbin "baserom.gba", 0xF4380, 0xC
.LNpcSchedule_080F438C:
	.incbin "baserom.gba", 0xF438C, 0xC
.LNpcSchedule_080F4398:
	.incbin "baserom.gba", 0xF4398, 0xC
.LNpcSchedule_080F43A4:
	.4byte .LNpcSchedule_080F43C0
	.incbin "baserom.gba", 0xF43A8, 0x8
.LNpcSchedule_080F43B0:
	.incbin "baserom.gba", 0xF43B0, 0x10
.LNpcSchedule_080F43C0:
	.incbin "baserom.gba", 0xF43C0, 0x1C

	.global gAnnScheduleInfo
gAnnScheduleInfo:
	.4byte SelectAnnSchedule
	.4byte 19, .LAnnSchedules
.LAnnSchedules: @ In AnnSchedule order.
	.4byte 0
	.4byte .LAnnClearSchedule
	.4byte .LAnnOtherWeatherSchedule
	.4byte .LAnnAfterRivalEventsClearSchedule
	.4byte .LAnnAfterRivalEventsOtherWeatherSchedule
	.4byte .LAnnAutumn5Schedule
	.4byte .LAnnFestivalSchedule
	.4byte .LAnnWinter14Schedule
	.4byte .LAnnMarriedActiveNpcSchedule
	.4byte .LAnnMarriedActiveNpcVariantSchedule
	.4byte .LAnnMarriedSchedule
	.4byte .LAnnMarriedVariantSchedule
	.4byte .LAnnMarriedActiveNpcFestivalOrStormSchedule
	.4byte .LAnnMarriedActiveNpcVariantFestivalOrStormSchedule
	.4byte .LAnnMarriedFestivalOrStormSchedule
	.4byte .LAnnMarriedVariantFestivalOrStormSchedule
	.4byte .LAnnMarriedAutumn9Schedule
	.4byte .LAnnMarriedAutumn13Schedule
	.4byte .LAnnMarriedEventOverrideSchedule

.LAnnClearSchedule:
	.2byte 11, 0
	.4byte .LAnnClearEntries
.LAnnOtherWeatherSchedule:
	.2byte 6, 0
	.4byte .LAnnOtherWeatherEntries
.LAnnAfterRivalEventsClearSchedule:
	.2byte 11, 0
	.4byte .LAnnAfterRivalEventsClearEntries
.LAnnAfterRivalEventsOtherWeatherSchedule:
	.2byte 6, 0
	.4byte .LAnnAfterRivalEventsOtherWeatherEntries
.LAnnAutumn5Schedule:
	.2byte 3, 0
	.4byte .LAnnAutumn5Entries
.LAnnFestivalSchedule:
	.2byte 1, 0
	.4byte .LAnnFestivalEntries
.LAnnWinter14Schedule:
	.2byte 5, 0
	.4byte .LAnnWinter14Entries
.LAnnMarriedActiveNpcSchedule:
	.2byte 4, 0
	.4byte .LAnnMarriedActiveNpcEntries
.LAnnMarriedActiveNpcVariantSchedule:
	.2byte 4, 0
	.4byte .LAnnMarriedActiveNpcVariantEntries
.LAnnMarriedSchedule:
	.2byte 4, 0
	.4byte .LAnnMarriedEntries
.LAnnMarriedVariantSchedule:
	.2byte 4, 0
	.4byte .LAnnMarriedVariantEntries
.LAnnMarriedActiveNpcFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LAnnMarriedActiveNpcFestivalOrStormEntries
.LAnnMarriedActiveNpcVariantFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LAnnMarriedActiveNpcVariantFestivalOrStormEntries
.LAnnMarriedFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LAnnMarriedFestivalOrStormEntries
.LAnnMarriedVariantFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LAnnMarriedVariantFestivalOrStormEntries
.LAnnMarriedAutumn9Schedule:
	.2byte 4, 0
	.4byte .LAnnMarriedAutumn9Entries
.LAnnMarriedAutumn13Schedule:
	.2byte 3, 0
	.4byte .LAnnMarriedAutumn13Entries
.LAnnMarriedEventOverrideSchedule:
	.2byte 1, 0
	.4byte .LAnnMarriedEventOverrideEntries

	@ Time is minutes since 06:00; route indices refer to the original path records.
	.macro ann_schedule_entry time, path
	.2byte \time, 0
	.4byte .LAnnPaths + (\path * 12)
	.endm

.LAnnClearEntries:
	ann_schedule_entry 0, 1
	ann_schedule_entry 60, 3
	ann_schedule_entry 95, 4
	ann_schedule_entry 107, 5
	ann_schedule_entry 240, 6
	ann_schedule_entry 253, 7
	ann_schedule_entry 287, 2
	ann_schedule_entry 420, 0
	ann_schedule_entry 600, 2
	ann_schedule_entry 780, 0
	ann_schedule_entry 960, 1
.LAnnOtherWeatherEntries:
	ann_schedule_entry 0, 1
	ann_schedule_entry 240, 2
	ann_schedule_entry 420, 0
	ann_schedule_entry 600, 2
	ann_schedule_entry 780, 0
	ann_schedule_entry 960, 1
.LAnnAfterRivalEventsClearEntries:
	ann_schedule_entry 0, 1
	ann_schedule_entry 60, 3
	ann_schedule_entry 95, 4
	ann_schedule_entry 107, 5
	ann_schedule_entry 240, 6
	ann_schedule_entry 253, 7
	ann_schedule_entry 287, 2
	ann_schedule_entry 420, 0
	ann_schedule_entry 600, 2
	ann_schedule_entry 780, 0
	ann_schedule_entry 960, 1
.LAnnAfterRivalEventsOtherWeatherEntries:
	ann_schedule_entry 0, 1
	ann_schedule_entry 240, 2
	ann_schedule_entry 420, 0
	ann_schedule_entry 600, 2
	ann_schedule_entry 780, 0
	ann_schedule_entry 960, 1
.LAnnAutumn5Entries:
	ann_schedule_entry 0, 1
	ann_schedule_entry 240, 0
	ann_schedule_entry 660, 1
.LAnnFestivalEntries:
	ann_schedule_entry 0, 1
.LAnnWinter14Entries:
	ann_schedule_entry 0, 1
	ann_schedule_entry 120, 8
	ann_schedule_entry 130, 9
	ann_schedule_entry 180, 13
	ann_schedule_entry 190, 1
.LAnnMarriedActiveNpcEntries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 300, 10
	ann_schedule_entry 720, 12
	ann_schedule_entry 840, 11
.LAnnMarriedActiveNpcVariantEntries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 180, 0
	ann_schedule_entry 720, 12
	ann_schedule_entry 840, 11
.LAnnMarriedEntries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 300, 10
	ann_schedule_entry 720, 12
	ann_schedule_entry 840, 11
.LAnnMarriedVariantEntries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 180, 0
	ann_schedule_entry 720, 12
	ann_schedule_entry 840, 11
.LAnnMarriedActiveNpcFestivalOrStormEntries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 300, 10
	ann_schedule_entry 720, 12
	ann_schedule_entry 840, 11
.LAnnMarriedActiveNpcVariantFestivalOrStormEntries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 300, 10
	ann_schedule_entry 720, 12
	ann_schedule_entry 840, 11
.LAnnMarriedFestivalOrStormEntries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 300, 10
	ann_schedule_entry 720, 12
	ann_schedule_entry 840, 11
.LAnnMarriedVariantFestivalOrStormEntries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 300, 10
	ann_schedule_entry 720, 12
	ann_schedule_entry 840, 11
.LAnnMarriedAutumn9Entries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 240, 14
	ann_schedule_entry 720, 12
	ann_schedule_entry 840, 11
.LAnnMarriedAutumn13Entries:
	ann_schedule_entry 0, 12
	ann_schedule_entry 300, 10
	ann_schedule_entry 720, 14
.LAnnMarriedEventOverrideEntries:
	ann_schedule_entry 0, 11

.LAnnPaths:
	.4byte .LNpcSchedule_080F4810
	.incbin "baserom.gba", 0xF4760, 0x8
	.4byte .LNpcSchedule_080F4838
	.incbin "baserom.gba", 0xF476C, 0x8
	.4byte .LNpcSchedule_080F4848
	.incbin "baserom.gba", 0xF4778, 0x8
	.4byte .LNpcSchedule_080F4858
	.incbin "baserom.gba", 0xF4784, 0x8
	.4byte .LNpcSchedule_080F4870
	.incbin "baserom.gba", 0xF4790, 0x14
	.4byte .LNpcSchedule_080F48B0
	.incbin "baserom.gba", 0xF47A8, 0x8
	.4byte .LNpcSchedule_080F48F0
	.incbin "baserom.gba", 0xF47B4, 0x8
	.4byte .LNpcSchedule_080F4908
	.incbin "baserom.gba", 0xF47C0, 0x14
	.4byte .LNpcSchedule_080F4918
	.incbin "baserom.gba", 0xF47D8, 0x14
	.4byte .LNpcSchedule_080F4938
	.incbin "baserom.gba", 0xF47F0, 0x8
	.4byte .LNpcSchedule_080F4958
	.incbin "baserom.gba", 0xF47FC, 0x14
.LNpcSchedule_080F4810:
	.incbin "baserom.gba", 0xF4810, 0x28
.LNpcSchedule_080F4838:
	.incbin "baserom.gba", 0xF4838, 0x10
.LNpcSchedule_080F4848:
	.incbin "baserom.gba", 0xF4848, 0x10
.LNpcSchedule_080F4858:
	.incbin "baserom.gba", 0xF4858, 0x18
.LNpcSchedule_080F4870:
	.incbin "baserom.gba", 0xF4870, 0x40
.LNpcSchedule_080F48B0:
	.incbin "baserom.gba", 0xF48B0, 0x40
.LNpcSchedule_080F48F0:
	.incbin "baserom.gba", 0xF48F0, 0x18
.LNpcSchedule_080F4908:
	.incbin "baserom.gba", 0xF4908, 0x10
.LNpcSchedule_080F4918:
	.incbin "baserom.gba", 0xF4918, 0x20
.LNpcSchedule_080F4938:
	.incbin "baserom.gba", 0xF4938, 0x20
.LNpcSchedule_080F4958:
	.incbin "baserom.gba", 0xF4958, 0x1C

	.global gUnk_080F4974
gUnk_080F4974:
	.4byte SelectNpcSchedule_080F4974
	.incbin "baserom.gba", 0xF4978, 0x4
	.4byte .LNpcSchedule_080F4980
.LNpcSchedule_080F4980:
	.incbin "baserom.gba", 0xF4980, 0x4
	.4byte .LNpcSchedule_080F4988
.LNpcSchedule_080F4988:
	.incbin "baserom.gba", 0xF4988, 0x4
	.4byte .LNpcSchedule_080F4990
.LNpcSchedule_080F4990:
	.incbin "baserom.gba", 0xF4990, 0x4
	.4byte .LNpcSchedule_080F4998
.LNpcSchedule_080F4998:
	.4byte .LNpcSchedule_080F49A4
	.incbin "baserom.gba", 0xF499C, 0x8
.LNpcSchedule_080F49A4:
	.incbin "baserom.gba", 0xF49A4, 0x1C

	.global gUnk_080F49C0
gUnk_080F49C0:
	.4byte SelectNpcSchedule_080F49C0
	.incbin "baserom.gba", 0xF49C4, 0x4
	.4byte .LNpcSchedule_080F49CC
.LNpcSchedule_080F49CC:
	.incbin "baserom.gba", 0xF49CC, 0x4
	.4byte .LNpcSchedule_080F49E0
	.4byte .LNpcSchedule_080F49E8
	.4byte .LNpcSchedule_080F49F0
	.4byte .LNpcSchedule_080F49F8
.LNpcSchedule_080F49E0:
	.incbin "baserom.gba", 0xF49E0, 0x4
	.4byte .LNpcSchedule_080F4A00
.LNpcSchedule_080F49E8:
	.incbin "baserom.gba", 0xF49E8, 0x4
	.4byte .LNpcSchedule_080F4A40
.LNpcSchedule_080F49F0:
	.incbin "baserom.gba", 0xF49F0, 0x4
	.4byte .LNpcSchedule_080F4AA8
.LNpcSchedule_080F49F8:
	.incbin "baserom.gba", 0xF49F8, 0x4
	.4byte .LNpcSchedule_080F4AE8
.LNpcSchedule_080F4A00:
	.incbin "baserom.gba", 0xF4A00, 0x4
	.4byte .LNpcSchedule_080F4AFC
	.incbin "baserom.gba", 0xF4A08, 0x4
	.4byte .LNpcSchedule_080F4AF0
	.incbin "baserom.gba", 0xF4A10, 0x4
	.4byte .LNpcSchedule_080F4AFC
	.incbin "baserom.gba", 0xF4A18, 0x4
	.4byte .LNpcSchedule_080F4AF0
	.incbin "baserom.gba", 0xF4A20, 0x4
	.4byte .LNpcSchedule_080F4B08
	.incbin "baserom.gba", 0xF4A28, 0x4
	.4byte .LNpcSchedule_080F4B14
	.incbin "baserom.gba", 0xF4A30, 0x4
	.4byte .LNpcSchedule_080F4B20
	.incbin "baserom.gba", 0xF4A38, 0x4
	.4byte .LNpcSchedule_080F4AFC
.LNpcSchedule_080F4A40:
	.incbin "baserom.gba", 0xF4A40, 0x4
	.4byte .LNpcSchedule_080F4AFC
	.incbin "baserom.gba", 0xF4A48, 0x4
	.4byte .LNpcSchedule_080F4B50
	.incbin "baserom.gba", 0xF4A50, 0x4
	.4byte .LNpcSchedule_080F4B2C
	.incbin "baserom.gba", 0xF4A58, 0x4
	.4byte .LNpcSchedule_080F4B38
	.incbin "baserom.gba", 0xF4A60, 0x4
	.4byte .LNpcSchedule_080F4B44
	.incbin "baserom.gba", 0xF4A68, 0x4
	.4byte .LNpcSchedule_080F4B5C
	.incbin "baserom.gba", 0xF4A70, 0x4
	.4byte .LNpcSchedule_080F4AF0
	.incbin "baserom.gba", 0xF4A78, 0x4
	.4byte .LNpcSchedule_080F4AFC
	.incbin "baserom.gba", 0xF4A80, 0x4
	.4byte .LNpcSchedule_080F4AF0
	.incbin "baserom.gba", 0xF4A88, 0x4
	.4byte .LNpcSchedule_080F4B08
	.incbin "baserom.gba", 0xF4A90, 0x4
	.4byte .LNpcSchedule_080F4B14
	.incbin "baserom.gba", 0xF4A98, 0x4
	.4byte .LNpcSchedule_080F4B20
	.incbin "baserom.gba", 0xF4AA0, 0x4
	.4byte .LNpcSchedule_080F4AFC
.LNpcSchedule_080F4AA8:
	.incbin "baserom.gba", 0xF4AA8, 0x4
	.4byte .LNpcSchedule_080F4AFC
	.incbin "baserom.gba", 0xF4AB0, 0x4
	.4byte .LNpcSchedule_080F4AF0
	.incbin "baserom.gba", 0xF4AB8, 0x4
	.4byte .LNpcSchedule_080F4AFC
	.incbin "baserom.gba", 0xF4AC0, 0x4
	.4byte .LNpcSchedule_080F4AF0
	.incbin "baserom.gba", 0xF4AC8, 0x4
	.4byte .LNpcSchedule_080F4B08
	.incbin "baserom.gba", 0xF4AD0, 0x4
	.4byte .LNpcSchedule_080F4B14
	.incbin "baserom.gba", 0xF4AD8, 0x4
	.4byte .LNpcSchedule_080F4B20
	.incbin "baserom.gba", 0xF4AE0, 0x4
	.4byte .LNpcSchedule_080F4AFC
.LNpcSchedule_080F4AE8:
	.incbin "baserom.gba", 0xF4AE8, 0x4
	.4byte .LNpcSchedule_080F4AFC
.LNpcSchedule_080F4AF0:
	.4byte .LNpcSchedule_080F4B68
	.incbin "baserom.gba", 0xF4AF4, 0x8
.LNpcSchedule_080F4AFC:
	.incbin "baserom.gba", 0xF4AFC, 0xC
.LNpcSchedule_080F4B08:
	.4byte .LNpcSchedule_080F4B78
	.incbin "baserom.gba", 0xF4B0C, 0x8
.LNpcSchedule_080F4B14:
	.incbin "baserom.gba", 0xF4B14, 0xC
.LNpcSchedule_080F4B20:
	.4byte .LNpcSchedule_080F4BB0
	.incbin "baserom.gba", 0xF4B24, 0x8
.LNpcSchedule_080F4B2C:
	.4byte .LNpcSchedule_080F4BE8
	.incbin "baserom.gba", 0xF4B30, 0x8
.LNpcSchedule_080F4B38:
	.incbin "baserom.gba", 0xF4B38, 0xC
.LNpcSchedule_080F4B44:
	.4byte .LNpcSchedule_080F4C80
	.incbin "baserom.gba", 0xF4B48, 0x8
.LNpcSchedule_080F4B50:
	.4byte .LNpcSchedule_080F4D18
	.incbin "baserom.gba", 0xF4B54, 0x8
.LNpcSchedule_080F4B5C:
	.4byte .LNpcSchedule_080F4D40
	.incbin "baserom.gba", 0xF4B60, 0x8
.LNpcSchedule_080F4B68:
	.incbin "baserom.gba", 0xF4B68, 0x10
.LNpcSchedule_080F4B78:
	.incbin "baserom.gba", 0xF4B78, 0x38
.LNpcSchedule_080F4BB0:
	.incbin "baserom.gba", 0xF4BB0, 0x38
.LNpcSchedule_080F4BE8:
	.incbin "baserom.gba", 0xF4BE8, 0x98
.LNpcSchedule_080F4C80:
	.incbin "baserom.gba", 0xF4C80, 0x98
.LNpcSchedule_080F4D18:
	.incbin "baserom.gba", 0xF4D18, 0x28
.LNpcSchedule_080F4D40:
	.incbin "baserom.gba", 0xF4D40, 0x34

	.global gMaryScheduleInfo
gMaryScheduleInfo:
	.4byte SelectMarySchedule
	.4byte 19, .LMarySchedules
.LMarySchedules: @ In MarySchedule order.
	.4byte 0
	.4byte .LMaryRegularSchedule
	.4byte .LMaryMondayClearSchedule
	.4byte .LMaryMondayOtherWeatherSchedule
	.4byte .LMaryAfterRivalEventsSchedule
	.4byte .LMaryAfterRivalEventsThursdayClearSchedule
	.4byte .LMaryAfterRivalEventsThursdayOtherWeatherSchedule
	.4byte .LMaryWinter14Schedule
	.4byte .LMaryFestivalSchedule
	.4byte .LMaryAfterRivalEventsFestivalSchedule
	.4byte .LMaryMarriedActiveNpcSchedule
	.4byte .LMaryMarriedActiveNpcMondaySchedule
	.4byte .LMaryMarriedSchedule
	.4byte .LMaryMarriedMondaySchedule
	.4byte .LMaryMarriedActiveNpcFestivalOrStormSchedule
	.4byte .LMaryMarriedFestivalOrStormSchedule
	.4byte .LMaryMarriedAutumn9Schedule
	.4byte .LMaryMarriedAutumn13Schedule
	.4byte .LMaryMarriedEventOverrideSchedule

.LMaryRegularSchedule:
	.2byte 7, 0
	.4byte .LMaryRegularEntries
.LMaryMondayClearSchedule:
	.2byte 12, 0
	.4byte .LMaryMondayClearEntries
.LMaryMondayOtherWeatherSchedule:
	.2byte 7, 0
	.4byte .LMaryMondayOtherWeatherEntries
.LMaryAfterRivalEventsSchedule:
	.2byte 7, 0
	.4byte .LMaryAfterRivalEventsEntries
.LMaryAfterRivalEventsThursdayClearSchedule:
	.2byte 9, 0
	.4byte .LMaryAfterRivalEventsThursdayClearEntries
.LMaryAfterRivalEventsThursdayOtherWeatherSchedule:
	.2byte 9, 0
	.4byte .LMaryAfterRivalEventsThursdayOtherWeatherEntries
.LMaryWinter14Schedule:
	.2byte 5, 0
	.4byte .LMaryWinter14Entries
.LMaryFestivalSchedule:
	.2byte 1, 0
	.4byte .LMaryFestivalEntries
.LMaryAfterRivalEventsFestivalSchedule:
	.2byte 1, 0
	.4byte .LMaryAfterRivalEventsFestivalEntries
.LMaryMarriedActiveNpcSchedule:
	.2byte 4, 0
	.4byte .LMaryMarriedActiveNpcEntries
.LMaryMarriedActiveNpcMondaySchedule:
	.2byte 4, 0
	.4byte .LMaryMarriedActiveNpcMondayEntries
.LMaryMarriedSchedule:
	.2byte 4, 0
	.4byte .LMaryMarriedEntries
.LMaryMarriedMondaySchedule:
	.2byte 4, 0
	.4byte .LMaryMarriedMondayEntries
.LMaryMarriedActiveNpcFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LMaryMarriedActiveNpcFestivalOrStormEntries
.LMaryMarriedFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LMaryMarriedFestivalOrStormEntries
.LMaryMarriedAutumn9Schedule:
	.2byte 4, 0
	.4byte .LMaryMarriedAutumn9Entries
.LMaryMarriedAutumn13Schedule:
	.2byte 3, 0
	.4byte .LMaryMarriedAutumn13Entries
.LMaryMarriedEventOverrideSchedule:
	.2byte 1, 0
	.4byte .LMaryMarriedEventOverrideEntries

	@ Time is minutes since 06:00; route indices refer to the original path records.
	.macro mary_schedule_entry time, path
	.2byte \time, 0
	.4byte .LMaryPaths + (\path * 12)
	.endm

.LMaryRegularEntries:
	mary_schedule_entry 0, 0
	mary_schedule_entry 60, 1
	mary_schedule_entry 240, 2
	mary_schedule_entry 247, 3
	mary_schedule_entry 720, 4
	mary_schedule_entry 727, 1
	mary_schedule_entry 960, 0
.LMaryMondayClearEntries:
	mary_schedule_entry 0, 0
	mary_schedule_entry 63, 5
	mary_schedule_entry 90, 6
	mary_schedule_entry 148, 7
	mary_schedule_entry 240, 8
	mary_schedule_entry 298, 9
	mary_schedule_entry 324, 1
	mary_schedule_entry 420, 10
	mary_schedule_entry 444, 11
	mary_schedule_entry 603, 12
	mary_schedule_entry 627, 1
	mary_schedule_entry 960, 0
.LMaryMondayOtherWeatherEntries:
	mary_schedule_entry 0, 0
	mary_schedule_entry 60, 1
	mary_schedule_entry 420, 10
	mary_schedule_entry 444, 11
	mary_schedule_entry 603, 12
	mary_schedule_entry 627, 1
	mary_schedule_entry 960, 0
.LMaryAfterRivalEventsEntries:
	mary_schedule_entry 0, 0
	mary_schedule_entry 60, 1
	mary_schedule_entry 240, 2
	mary_schedule_entry 247, 3
	mary_schedule_entry 720, 4
	mary_schedule_entry 727, 1
	mary_schedule_entry 960, 0
.LMaryAfterRivalEventsThursdayClearEntries:
	mary_schedule_entry 0, 0
	mary_schedule_entry 60, 1
	mary_schedule_entry 426, 5
	mary_schedule_entry 453, 23
	mary_schedule_entry 462, 24
	mary_schedule_entry 600, 25
	mary_schedule_entry 610, 9
	mary_schedule_entry 636, 1
	mary_schedule_entry 960, 0
.LMaryAfterRivalEventsThursdayOtherWeatherEntries:
	mary_schedule_entry 0, 0
	mary_schedule_entry 60, 1
	mary_schedule_entry 420, 5
	mary_schedule_entry 447, 19
	mary_schedule_entry 463, 20
	mary_schedule_entry 600, 21
	mary_schedule_entry 616, 9
	mary_schedule_entry 642, 1
	mary_schedule_entry 960, 0
.LMaryWinter14Entries:
	mary_schedule_entry 0, 1
	mary_schedule_entry 480, 16
	mary_schedule_entry 490, 17
	mary_schedule_entry 540, 18
	mary_schedule_entry 550, 1
.LMaryFestivalEntries:
	mary_schedule_entry 0, 1
.LMaryAfterRivalEventsFestivalEntries:
	mary_schedule_entry 0, 1
.LMaryMarriedActiveNpcEntries:
	mary_schedule_entry 0, 15
	mary_schedule_entry 180, 3
	mary_schedule_entry 720, 15
	mary_schedule_entry 840, 14
.LMaryMarriedActiveNpcMondayEntries:
	mary_schedule_entry 0, 15
	mary_schedule_entry 300, 13
	mary_schedule_entry 720, 15
	mary_schedule_entry 840, 14
.LMaryMarriedEntries:
	mary_schedule_entry 0, 15
	mary_schedule_entry 180, 3
	mary_schedule_entry 720, 15
	mary_schedule_entry 840, 14
.LMaryMarriedMondayEntries:
	mary_schedule_entry 0, 15
	mary_schedule_entry 300, 13
	mary_schedule_entry 720, 15
	mary_schedule_entry 840, 14
.LMaryMarriedActiveNpcFestivalOrStormEntries:
	mary_schedule_entry 0, 15
	mary_schedule_entry 300, 13
	mary_schedule_entry 720, 15
	mary_schedule_entry 840, 14
.LMaryMarriedFestivalOrStormEntries:
	mary_schedule_entry 0, 15
	mary_schedule_entry 300, 13
	mary_schedule_entry 720, 15
	mary_schedule_entry 840, 14
.LMaryMarriedAutumn9Entries:
	mary_schedule_entry 0, 15
	mary_schedule_entry 240, 22
	mary_schedule_entry 720, 15
	mary_schedule_entry 840, 14
.LMaryMarriedAutumn13Entries:
	mary_schedule_entry 0, 15
	mary_schedule_entry 300, 13
	mary_schedule_entry 720, 22
.LMaryMarriedEventOverrideEntries:
	mary_schedule_entry 0, 14

.LMaryPaths:
	.4byte .LNpcSchedule_080F5264
	.incbin "baserom.gba", 0xF5130, 0x8
	.4byte .LNpcSchedule_080F5274
	.incbin "baserom.gba", 0xF513C, 0x8
	.4byte .LNpcSchedule_080F5284
	.incbin "baserom.gba", 0xF5148, 0x14
	.4byte .LNpcSchedule_080F529C
	.incbin "baserom.gba", 0xF5160, 0x8
	.4byte .LNpcSchedule_080F52B4
	.incbin "baserom.gba", 0xF516C, 0x8
	.4byte .LNpcSchedule_080F52DC
	.incbin "baserom.gba", 0xF5178, 0x8
	.4byte .LNpcSchedule_080F537C
	.incbin "baserom.gba", 0xF5184, 0x8
	.4byte .LNpcSchedule_080F538C
	.incbin "baserom.gba", 0xF5190, 0x8
	.4byte .LNpcSchedule_080F542C
	.incbin "baserom.gba", 0xF519C, 0x8
	.4byte .LNpcSchedule_080F5454
	.incbin "baserom.gba", 0xF51A8, 0x14
	.4byte .LNpcSchedule_080F546C
	.incbin "baserom.gba", 0xF51C0, 0x8
	.4byte .LNpcSchedule_080F5484
	.incbin "baserom.gba", 0xF51CC, 0x14
	.4byte .LNpcSchedule_080F54A4
	.incbin "baserom.gba", 0xF51E4, 0x8
	.4byte .LNpcSchedule_080F54C4
	.incbin "baserom.gba", 0xF51F0, 0x14
	.4byte .LNpcSchedule_080F54D4
	.incbin "baserom.gba", 0xF5208, 0x8
	.4byte .LNpcSchedule_080F54E4
	.incbin "baserom.gba", 0xF5214, 0x14
	.4byte .LNpcSchedule_080F54FC
	.incbin "baserom.gba", 0xF522C, 0x14
	.4byte .LNpcSchedule_080F5514
	.incbin "baserom.gba", 0xF5244, 0x14
	.4byte .LNpcSchedule_080F5524
	.incbin "baserom.gba", 0xF525C, 0x8
.LNpcSchedule_080F5264:
	.incbin "baserom.gba", 0xF5264, 0x10
.LNpcSchedule_080F5274:
	.incbin "baserom.gba", 0xF5274, 0x10
.LNpcSchedule_080F5284:
	.incbin "baserom.gba", 0xF5284, 0x18
.LNpcSchedule_080F529C:
	.incbin "baserom.gba", 0xF529C, 0x18
.LNpcSchedule_080F52B4:
	.incbin "baserom.gba", 0xF52B4, 0x28
.LNpcSchedule_080F52DC:
	.incbin "baserom.gba", 0xF52DC, 0xA0
.LNpcSchedule_080F537C:
	.incbin "baserom.gba", 0xF537C, 0x10
.LNpcSchedule_080F538C:
	.incbin "baserom.gba", 0xF538C, 0xA0
.LNpcSchedule_080F542C:
	.incbin "baserom.gba", 0xF542C, 0x28
.LNpcSchedule_080F5454:
	.incbin "baserom.gba", 0xF5454, 0x18
.LNpcSchedule_080F546C:
	.incbin "baserom.gba", 0xF546C, 0x18
.LNpcSchedule_080F5484:
	.incbin "baserom.gba", 0xF5484, 0x20
.LNpcSchedule_080F54A4:
	.incbin "baserom.gba", 0xF54A4, 0x20
.LNpcSchedule_080F54C4:
	.incbin "baserom.gba", 0xF54C4, 0x10
.LNpcSchedule_080F54D4:
	.incbin "baserom.gba", 0xF54D4, 0x10
.LNpcSchedule_080F54E4:
	.incbin "baserom.gba", 0xF54E4, 0x18
.LNpcSchedule_080F54FC:
	.incbin "baserom.gba", 0xF54FC, 0x18
.LNpcSchedule_080F5514:
	.incbin "baserom.gba", 0xF5514, 0x10
.LNpcSchedule_080F5524:
	.incbin "baserom.gba", 0xF5524, 0x1C

	.global gUnk_080F5540
gUnk_080F5540:
	.4byte SelectNpcSchedule_080F5540
	.incbin "baserom.gba", 0xF5544, 0x4
	.4byte .LNpcSchedule_080F554C
.LNpcSchedule_080F554C:
	.incbin "baserom.gba", 0xF554C, 0x4
	.4byte .LNpcSchedule_080F5564
	.4byte .LNpcSchedule_080F556C
	.4byte .LNpcSchedule_080F5574
	.4byte .LNpcSchedule_080F557C
	.4byte .LNpcSchedule_080F5584
.LNpcSchedule_080F5564:
	.incbin "baserom.gba", 0xF5564, 0x4
	.4byte .LNpcSchedule_080F558C
.LNpcSchedule_080F556C:
	.incbin "baserom.gba", 0xF556C, 0x4
	.4byte .LNpcSchedule_080F55D4
.LNpcSchedule_080F5574:
	.incbin "baserom.gba", 0xF5574, 0x4
	.4byte .LNpcSchedule_080F55EC
.LNpcSchedule_080F557C:
	.incbin "baserom.gba", 0xF557C, 0x4
	.4byte .LNpcSchedule_080F564C
.LNpcSchedule_080F5584:
	.incbin "baserom.gba", 0xF5584, 0x4
	.4byte .LNpcSchedule_080F5684
.LNpcSchedule_080F558C:
	.incbin "baserom.gba", 0xF558C, 0x4
	.4byte .LNpcSchedule_080F568C
	.incbin "baserom.gba", 0xF5594, 0x4
	.4byte .LNpcSchedule_080F5698
	.incbin "baserom.gba", 0xF559C, 0x4
	.4byte .LNpcSchedule_080F56A4
	.incbin "baserom.gba", 0xF55A4, 0x4
	.4byte .LNpcSchedule_080F56B0
	.incbin "baserom.gba", 0xF55AC, 0x4
	.4byte .LNpcSchedule_080F56BC
	.incbin "baserom.gba", 0xF55B4, 0x4
	.4byte .LNpcSchedule_080F56C8
	.incbin "baserom.gba", 0xF55BC, 0x4
	.4byte .LNpcSchedule_080F56D4
	.incbin "baserom.gba", 0xF55C4, 0x4
	.4byte .LNpcSchedule_080F5698
	.incbin "baserom.gba", 0xF55CC, 0x4
	.4byte .LNpcSchedule_080F568C
.LNpcSchedule_080F55D4:
	.incbin "baserom.gba", 0xF55D4, 0x4
	.4byte .LNpcSchedule_080F568C
	.incbin "baserom.gba", 0xF55DC, 0x4
	.4byte .LNpcSchedule_080F5698
	.incbin "baserom.gba", 0xF55E4, 0x4
	.4byte .LNpcSchedule_080F568C
.LNpcSchedule_080F55EC:
	.incbin "baserom.gba", 0xF55EC, 0x4
	.4byte .LNpcSchedule_080F568C
	.incbin "baserom.gba", 0xF55F4, 0x4
	.4byte .LNpcSchedule_080F56E0
	.incbin "baserom.gba", 0xF55FC, 0x4
	.4byte .LNpcSchedule_080F56EC
	.incbin "baserom.gba", 0xF5604, 0x4
	.4byte .LNpcSchedule_080F56F8
	.incbin "baserom.gba", 0xF560C, 0x4
	.4byte .LNpcSchedule_080F5704
	.incbin "baserom.gba", 0xF5614, 0x4
	.4byte .LNpcSchedule_080F5710
	.incbin "baserom.gba", 0xF561C, 0x4
	.4byte .LNpcSchedule_080F5698
	.incbin "baserom.gba", 0xF5624, 0x4
	.4byte .LNpcSchedule_080F571C
	.incbin "baserom.gba", 0xF562C, 0x4
	.4byte .LNpcSchedule_080F5728
	.incbin "baserom.gba", 0xF5634, 0x4
	.4byte .LNpcSchedule_080F5734
	.incbin "baserom.gba", 0xF563C, 0x4
	.4byte .LNpcSchedule_080F5698
	.incbin "baserom.gba", 0xF5644, 0x4
	.4byte .LNpcSchedule_080F568C
.LNpcSchedule_080F564C:
	.incbin "baserom.gba", 0xF564C, 0x4
	.4byte .LNpcSchedule_080F568C
	.incbin "baserom.gba", 0xF5654, 0x4
	.4byte .LNpcSchedule_080F5698
	.incbin "baserom.gba", 0xF565C, 0x4
	.4byte .LNpcSchedule_080F571C
	.incbin "baserom.gba", 0xF5664, 0x4
	.4byte .LNpcSchedule_080F5728
	.incbin "baserom.gba", 0xF566C, 0x4
	.4byte .LNpcSchedule_080F5734
	.incbin "baserom.gba", 0xF5674, 0x4
	.4byte .LNpcSchedule_080F5698
	.incbin "baserom.gba", 0xF567C, 0x4
	.4byte .LNpcSchedule_080F568C
.LNpcSchedule_080F5684:
	.incbin "baserom.gba", 0xF5684, 0x4
	.4byte .LNpcSchedule_080F568C
.LNpcSchedule_080F568C:
	.incbin "baserom.gba", 0xF568C, 0xC
.LNpcSchedule_080F5698:
	.incbin "baserom.gba", 0xF5698, 0xC
.LNpcSchedule_080F56A4:
	.4byte .LNpcSchedule_080F5740
	.incbin "baserom.gba", 0xF56A8, 0x8
.LNpcSchedule_080F56B0:
	.4byte .LNpcSchedule_080F5768
	.incbin "baserom.gba", 0xF56B4, 0x8
.LNpcSchedule_080F56BC:
	.incbin "baserom.gba", 0xF56BC, 0xC
.LNpcSchedule_080F56C8:
	.4byte .LNpcSchedule_080F5778
	.incbin "baserom.gba", 0xF56CC, 0x8
.LNpcSchedule_080F56D4:
	.4byte .LNpcSchedule_080F5788
	.incbin "baserom.gba", 0xF56D8, 0x8
.LNpcSchedule_080F56E0:
	.4byte .LNpcSchedule_080F57B0
	.incbin "baserom.gba", 0xF56E4, 0x8
.LNpcSchedule_080F56EC:
	.4byte .LNpcSchedule_080F57D8
	.incbin "baserom.gba", 0xF56F0, 0x8
.LNpcSchedule_080F56F8:
	.incbin "baserom.gba", 0xF56F8, 0xC
.LNpcSchedule_080F5704:
	.4byte .LNpcSchedule_080F5878
	.incbin "baserom.gba", 0xF5708, 0x8
.LNpcSchedule_080F5710:
	.4byte .LNpcSchedule_080F5918
	.incbin "baserom.gba", 0xF5714, 0x8
.LNpcSchedule_080F571C:
	.4byte .LNpcSchedule_080F5940
	.incbin "baserom.gba", 0xF5720, 0x8
.LNpcSchedule_080F5728:
	.incbin "baserom.gba", 0xF5728, 0xC
.LNpcSchedule_080F5734:
	.4byte .LNpcSchedule_080F5958
	.incbin "baserom.gba", 0xF5738, 0x8
.LNpcSchedule_080F5740:
	.incbin "baserom.gba", 0xF5740, 0x28
.LNpcSchedule_080F5768:
	.incbin "baserom.gba", 0xF5768, 0x10
.LNpcSchedule_080F5778:
	.incbin "baserom.gba", 0xF5778, 0x10
.LNpcSchedule_080F5788:
	.incbin "baserom.gba", 0xF5788, 0x28
.LNpcSchedule_080F57B0:
	.incbin "baserom.gba", 0xF57B0, 0x28
.LNpcSchedule_080F57D8:
	.incbin "baserom.gba", 0xF57D8, 0xA0
.LNpcSchedule_080F5878:
	.incbin "baserom.gba", 0xF5878, 0xA0
.LNpcSchedule_080F5918:
	.incbin "baserom.gba", 0xF5918, 0x28
.LNpcSchedule_080F5940:
	.incbin "baserom.gba", 0xF5940, 0x18
.LNpcSchedule_080F5958:
	.incbin "baserom.gba", 0xF5958, 0x24

	.global gUnk_080F597C
gUnk_080F597C:
	.4byte SelectNpcSchedule_080F597C
	.incbin "baserom.gba", 0xF5980, 0x4
	.4byte .LNpcSchedule_080F5988
.LNpcSchedule_080F5988:
	.incbin "baserom.gba", 0xF5988, 0x4
	.4byte .LNpcSchedule_080F5994
	.4byte .LNpcSchedule_080F599C
.LNpcSchedule_080F5994:
	.incbin "baserom.gba", 0xF5994, 0x4
	.4byte .LNpcSchedule_080F59A4
.LNpcSchedule_080F599C:
	.incbin "baserom.gba", 0xF599C, 0x4
	.4byte .LNpcSchedule_080F59AC
.LNpcSchedule_080F59A4:
	.incbin "baserom.gba", 0xF59A4, 0x4
	.4byte .LNpcSchedule_080F59B4
.LNpcSchedule_080F59AC:
	.incbin "baserom.gba", 0xF59AC, 0x4
	.4byte .LNpcSchedule_080F59B4
.LNpcSchedule_080F59B4:
	.incbin "baserom.gba", 0xF59B4, 0x18

	.global gUnk_080F59CC
gUnk_080F59CC:
	.4byte SelectNpcSchedule_080F59CC
	.incbin "baserom.gba", 0xF59D0, 0x4
	.4byte .LNpcSchedule_080F59D8
.LNpcSchedule_080F59D8:
	.incbin "baserom.gba", 0xF59D8, 0x4
	.4byte .LNpcSchedule_080F59F8
	.4byte .LNpcSchedule_080F5A00
	.4byte .LNpcSchedule_080F5A08
	.4byte .LNpcSchedule_080F5A10
	.4byte .LNpcSchedule_080F5A18
	.4byte .LNpcSchedule_080F5A20
	.4byte .LNpcSchedule_080F5A28
.LNpcSchedule_080F59F8:
	.incbin "baserom.gba", 0xF59F8, 0x4
	.4byte .LNpcSchedule_080F5A30
.LNpcSchedule_080F5A00:
	.incbin "baserom.gba", 0xF5A00, 0x4
	.4byte .LNpcSchedule_080F5A38
.LNpcSchedule_080F5A08:
	.incbin "baserom.gba", 0xF5A08, 0x4
	.4byte .LNpcSchedule_080F5A90
.LNpcSchedule_080F5A10:
	.incbin "baserom.gba", 0xF5A10, 0x4
	.4byte .LNpcSchedule_080F5AD8
.LNpcSchedule_080F5A18:
	.incbin "baserom.gba", 0xF5A18, 0x4
	.4byte .LNpcSchedule_080F5B20
.LNpcSchedule_080F5A20:
	.incbin "baserom.gba", 0xF5A20, 0x4
	.4byte .LNpcSchedule_080F5B58
.LNpcSchedule_080F5A28:
	.incbin "baserom.gba", 0xF5A28, 0x4
	.4byte .LNpcSchedule_080F5B60
.LNpcSchedule_080F5A30:
	.incbin "baserom.gba", 0xF5A30, 0x4
	.4byte .LNpcSchedule_080F5B88
.LNpcSchedule_080F5A38:
	.incbin "baserom.gba", 0xF5A38, 0x4
	.4byte .LNpcSchedule_080F5B88
	.incbin "baserom.gba", 0xF5A40, 0x4
	.4byte .LNpcSchedule_080F5B94
	.incbin "baserom.gba", 0xF5A48, 0x4
	.4byte .LNpcSchedule_080F5BA0
	.incbin "baserom.gba", 0xF5A50, 0x4
	.4byte .LNpcSchedule_080F5BAC
	.incbin "baserom.gba", 0xF5A58, 0x4
	.4byte .LNpcSchedule_080F5BB8
	.incbin "baserom.gba", 0xF5A60, 0x4
	.4byte .LNpcSchedule_080F5BC4
	.incbin "baserom.gba", 0xF5A68, 0x4
	.4byte .LNpcSchedule_080F5BD0
	.incbin "baserom.gba", 0xF5A70, 0x4
	.4byte .LNpcSchedule_080F5BDC
	.incbin "baserom.gba", 0xF5A78, 0x4
	.4byte .LNpcSchedule_080F5BE8
	.incbin "baserom.gba", 0xF5A80, 0x4
	.4byte .LNpcSchedule_080F5BF4
	.incbin "baserom.gba", 0xF5A88, 0x4
	.4byte .LNpcSchedule_080F5B88
.LNpcSchedule_080F5A90:
	.incbin "baserom.gba", 0xF5A90, 0x4
	.4byte .LNpcSchedule_080F5B88
	.incbin "baserom.gba", 0xF5A98, 0x4
	.4byte .LNpcSchedule_080F5B94
	.incbin "baserom.gba", 0xF5AA0, 0x4
	.4byte .LNpcSchedule_080F5BA0
	.incbin "baserom.gba", 0xF5AA8, 0x4
	.4byte .LNpcSchedule_080F5BAC
	.incbin "baserom.gba", 0xF5AB0, 0x4
	.4byte .LNpcSchedule_080F5BB8
	.incbin "baserom.gba", 0xF5AB8, 0x4
	.4byte .LNpcSchedule_080F5C00
	.incbin "baserom.gba", 0xF5AC0, 0x4
	.4byte .LNpcSchedule_080F5C0C
	.incbin "baserom.gba", 0xF5AC8, 0x4
	.4byte .LNpcSchedule_080F5C18
	.incbin "baserom.gba", 0xF5AD0, 0x4
	.4byte .LNpcSchedule_080F5B88
.LNpcSchedule_080F5AD8:
	.incbin "baserom.gba", 0xF5AD8, 0x4
	.4byte .LNpcSchedule_080F5B88
	.incbin "baserom.gba", 0xF5AE0, 0x4
	.4byte .LNpcSchedule_080F5C24
	.incbin "baserom.gba", 0xF5AE8, 0x4
	.4byte .LNpcSchedule_080F5BB8
	.incbin "baserom.gba", 0xF5AF0, 0x4
	.4byte .LNpcSchedule_080F5BC4
	.incbin "baserom.gba", 0xF5AF8, 0x4
	.4byte .LNpcSchedule_080F5BD0
	.incbin "baserom.gba", 0xF5B00, 0x4
	.4byte .LNpcSchedule_080F5BDC
	.incbin "baserom.gba", 0xF5B08, 0x4
	.4byte .LNpcSchedule_080F5BE8
	.incbin "baserom.gba", 0xF5B10, 0x4
	.4byte .LNpcSchedule_080F5BF4
	.incbin "baserom.gba", 0xF5B18, 0x4
	.4byte .LNpcSchedule_080F5B88
.LNpcSchedule_080F5B20:
	.incbin "baserom.gba", 0xF5B20, 0x4
	.4byte .LNpcSchedule_080F5B88
	.incbin "baserom.gba", 0xF5B28, 0x4
	.4byte .LNpcSchedule_080F5C24
	.incbin "baserom.gba", 0xF5B30, 0x4
	.4byte .LNpcSchedule_080F5BB8
	.incbin "baserom.gba", 0xF5B38, 0x4
	.4byte .LNpcSchedule_080F5C00
	.incbin "baserom.gba", 0xF5B40, 0x4
	.4byte .LNpcSchedule_080F5C0C
	.incbin "baserom.gba", 0xF5B48, 0x4
	.4byte .LNpcSchedule_080F5C18
	.incbin "baserom.gba", 0xF5B50, 0x4
	.4byte .LNpcSchedule_080F5B88
.LNpcSchedule_080F5B58:
	.incbin "baserom.gba", 0xF5B58, 0x4
	.4byte .LNpcSchedule_080F5B88
.LNpcSchedule_080F5B60:
	.incbin "baserom.gba", 0xF5B60, 0x4
	.4byte .LNpcSchedule_080F5C54
	.incbin "baserom.gba", 0xF5B68, 0x4
	.4byte .LNpcSchedule_080F5C30
	.incbin "baserom.gba", 0xF5B70, 0x4
	.4byte .LNpcSchedule_080F5C3C
	.incbin "baserom.gba", 0xF5B78, 0x4
	.4byte .LNpcSchedule_080F5C48
	.incbin "baserom.gba", 0xF5B80, 0x4
	.4byte .LNpcSchedule_080F5C54
.LNpcSchedule_080F5B88:
	.incbin "baserom.gba", 0xF5B88, 0xC
.LNpcSchedule_080F5B94:
	.4byte .LNpcSchedule_080F5C60
	.incbin "baserom.gba", 0xF5B98, 0x8
.LNpcSchedule_080F5BA0:
	.incbin "baserom.gba", 0xF5BA0, 0xC
.LNpcSchedule_080F5BAC:
	.4byte .LNpcSchedule_080F5C78
	.incbin "baserom.gba", 0xF5BB0, 0x8
.LNpcSchedule_080F5BB8:
	.incbin "baserom.gba", 0xF5BB8, 0xC
.LNpcSchedule_080F5BC4:
	.4byte .LNpcSchedule_080F5C90
	.incbin "baserom.gba", 0xF5BC8, 0x8
.LNpcSchedule_080F5BD0:
	.4byte .LNpcSchedule_080F5CB8
	.incbin "baserom.gba", 0xF5BD4, 0x8
.LNpcSchedule_080F5BDC:
	.incbin "baserom.gba", 0xF5BDC, 0xC
.LNpcSchedule_080F5BE8:
	.4byte .LNpcSchedule_080F5CC8
	.incbin "baserom.gba", 0xF5BEC, 0x8
.LNpcSchedule_080F5BF4:
	.4byte .LNpcSchedule_080F5CD8
	.incbin "baserom.gba", 0xF5BF8, 0x8
.LNpcSchedule_080F5C00:
	.4byte .LNpcSchedule_080F5D00
	.incbin "baserom.gba", 0xF5C04, 0x8
.LNpcSchedule_080F5C0C:
	.incbin "baserom.gba", 0xF5C0C, 0xC
.LNpcSchedule_080F5C18:
	.4byte .LNpcSchedule_080F5D28
	.incbin "baserom.gba", 0xF5C1C, 0x8
.LNpcSchedule_080F5C24:
	.4byte .LNpcSchedule_080F5D50
	.incbin "baserom.gba", 0xF5C28, 0x8
.LNpcSchedule_080F5C30:
	.4byte .LNpcSchedule_080F5D68
	.incbin "baserom.gba", 0xF5C34, 0x8
.LNpcSchedule_080F5C3C:
	.incbin "baserom.gba", 0xF5C3C, 0xC
.LNpcSchedule_080F5C48:
	.4byte .LNpcSchedule_080F5D78
	.incbin "baserom.gba", 0xF5C4C, 0x8
.LNpcSchedule_080F5C54:
	.incbin "baserom.gba", 0xF5C54, 0xC
.LNpcSchedule_080F5C60:
	.incbin "baserom.gba", 0xF5C60, 0x18
.LNpcSchedule_080F5C78:
	.incbin "baserom.gba", 0xF5C78, 0x18
.LNpcSchedule_080F5C90:
	.incbin "baserom.gba", 0xF5C90, 0x28
.LNpcSchedule_080F5CB8:
	.incbin "baserom.gba", 0xF5CB8, 0x10
.LNpcSchedule_080F5CC8:
	.incbin "baserom.gba", 0xF5CC8, 0x10
.LNpcSchedule_080F5CD8:
	.incbin "baserom.gba", 0xF5CD8, 0x28
.LNpcSchedule_080F5D00:
	.incbin "baserom.gba", 0xF5D00, 0x28
.LNpcSchedule_080F5D28:
	.incbin "baserom.gba", 0xF5D28, 0x28
.LNpcSchedule_080F5D50:
	.incbin "baserom.gba", 0xF5D50, 0x18
.LNpcSchedule_080F5D68:
	.incbin "baserom.gba", 0xF5D68, 0x10
.LNpcSchedule_080F5D78:
	.incbin "baserom.gba", 0xF5D78, 0x1C

	.global gElliScheduleInfo
gElliScheduleInfo:
	.4byte SelectElliSchedule
	.4byte 17, .LElliSchedules
.LElliSchedules: @ In ElliSchedule order.
	.4byte 0
	.4byte .LElliRegularSchedule
	.4byte .LElliWednesdaySchedule
	.4byte .LElliAfterRivalEventsSchedule
	.4byte .LElliAfterRivalEventsWednesdaySchedule
	.4byte .LElliFestivalSchedule
	.4byte .LElliWinter14Schedule
	.4byte .LElliAfterRivalEventsFestivalSchedule
	.4byte .LElliMarriedActiveNpcSchedule
	.4byte .LElliMarriedActiveNpcWednesdaySchedule
	.4byte .LElliMarriedSchedule
	.4byte .LElliMarriedWednesdaySchedule
	.4byte .LElliMarriedActiveNpcFestivalOrStormSchedule
	.4byte .LElliMarriedFestivalOrStormSchedule
	.4byte .LElliMarriedAutumn9Schedule
	.4byte .LElliMarriedAutumn13Schedule
	.4byte .LElliMarriedEventOverrideSchedule

.LElliRegularSchedule:
	.2byte 3, 0
	.4byte .LElliRegularEntries
.LElliWednesdaySchedule:
	.2byte 9, 0
	.4byte .LElliWednesdayEntries
.LElliAfterRivalEventsSchedule:
	.2byte 3, 0
	.4byte .LElliAfterRivalEventsEntries
.LElliAfterRivalEventsWednesdaySchedule:
	.2byte 9, 0
	.4byte .LElliAfterRivalEventsWednesdayEntries
.LElliFestivalSchedule:
	.2byte 1, 0
	.4byte .LElliFestivalEntries
.LElliWinter14Schedule:
	.2byte 5, 0
	.4byte .LElliWinter14Entries
.LElliAfterRivalEventsFestivalSchedule:
	.2byte 1, 0
	.4byte .LElliAfterRivalEventsFestivalEntries
.LElliMarriedActiveNpcSchedule:
	.2byte 4, 0
	.4byte .LElliMarriedActiveNpcEntries
.LElliMarriedActiveNpcWednesdaySchedule:
	.2byte 4, 0
	.4byte .LElliMarriedActiveNpcWednesdayEntries
.LElliMarriedSchedule:
	.2byte 4, 0
	.4byte .LElliMarriedEntries
.LElliMarriedWednesdaySchedule:
	.2byte 4, 0
	.4byte .LElliMarriedWednesdayEntries
.LElliMarriedActiveNpcFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LElliMarriedActiveNpcFestivalOrStormEntries
.LElliMarriedFestivalOrStormSchedule:
	.2byte 4, 0
	.4byte .LElliMarriedFestivalOrStormEntries
.LElliMarriedAutumn9Schedule:
	.2byte 4, 0
	.4byte .LElliMarriedAutumn9Entries
.LElliMarriedAutumn13Schedule:
	.2byte 3, 0
	.4byte .LElliMarriedAutumn13Entries
.LElliMarriedEventOverrideSchedule:
	.2byte 1, 0
	.4byte .LElliMarriedEventOverrideEntries

	@ Time is minutes since 06:00; route indices refer to the original path records.
	.macro elli_schedule_entry time, path
	.2byte \time, 0
	.4byte .LElliPaths + (\path * 12)
	.endm

.LElliRegularEntries:
	elli_schedule_entry 0, 0
	elli_schedule_entry 180, 1
	elli_schedule_entry 780, 0
.LElliWednesdayEntries:
	elli_schedule_entry 0, 0
	elli_schedule_entry 180, 2
	elli_schedule_entry 202, 3
	elli_schedule_entry 420, 4
	elli_schedule_entry 436, 5
	elli_schedule_entry 600, 6
	elli_schedule_entry 616, 3
	elli_schedule_entry 780, 7
	elli_schedule_entry 802, 0
.LElliAfterRivalEventsEntries:
	elli_schedule_entry 0, 0
	elli_schedule_entry 180, 1
	elli_schedule_entry 780, 0
.LElliAfterRivalEventsWednesdayEntries:
	elli_schedule_entry 0, 0
	elli_schedule_entry 180, 2
	elli_schedule_entry 202, 3
	elli_schedule_entry 420, 4
	elli_schedule_entry 436, 5
	elli_schedule_entry 600, 6
	elli_schedule_entry 616, 3
	elli_schedule_entry 780, 7
	elli_schedule_entry 802, 0
.LElliFestivalEntries:
	elli_schedule_entry 0, 0
.LElliWinter14Entries:
	elli_schedule_entry 0, 1
	elli_schedule_entry 240, 8
	elli_schedule_entry 250, 9
	elli_schedule_entry 300, 13
	elli_schedule_entry 310, 1
.LElliAfterRivalEventsFestivalEntries:
	elli_schedule_entry 0, 0
.LElliMarriedActiveNpcEntries:
	elli_schedule_entry 0, 12
	elli_schedule_entry 180, 1
	elli_schedule_entry 720, 12
	elli_schedule_entry 840, 11
.LElliMarriedActiveNpcWednesdayEntries:
	elli_schedule_entry 0, 12
	elli_schedule_entry 300, 10
	elli_schedule_entry 720, 12
	elli_schedule_entry 840, 11
.LElliMarriedEntries:
	elli_schedule_entry 0, 12
	elli_schedule_entry 180, 1
	elli_schedule_entry 720, 12
	elli_schedule_entry 840, 11
.LElliMarriedWednesdayEntries:
	elli_schedule_entry 0, 12
	elli_schedule_entry 300, 10
	elli_schedule_entry 720, 12
	elli_schedule_entry 840, 11
.LElliMarriedActiveNpcFestivalOrStormEntries:
	elli_schedule_entry 0, 12
	elli_schedule_entry 300, 10
	elli_schedule_entry 720, 12
	elli_schedule_entry 840, 11
.LElliMarriedFestivalOrStormEntries:
	elli_schedule_entry 0, 12
	elli_schedule_entry 300, 10
	elli_schedule_entry 720, 12
	elli_schedule_entry 840, 11
.LElliMarriedAutumn9Entries:
	elli_schedule_entry 0, 12
	elli_schedule_entry 240, 14
	elli_schedule_entry 720, 12
	elli_schedule_entry 840, 11
.LElliMarriedAutumn13Entries:
	elli_schedule_entry 0, 12
	elli_schedule_entry 300, 10
	elli_schedule_entry 720, 14
.LElliMarriedEventOverrideEntries:
	elli_schedule_entry 0, 11

.LElliPaths:
	.4byte .LNpcSchedule_080F6110
	.incbin "baserom.gba", 0xF6060, 0x14
	.4byte .LNpcSchedule_080F6120
	.incbin "baserom.gba", 0xF6078, 0x8
	.4byte .LNpcSchedule_080F6138
	.incbin "baserom.gba", 0xF6084, 0x8
	.4byte .LNpcSchedule_080F6148
	.incbin "baserom.gba", 0xF6090, 0x14
	.4byte .LNpcSchedule_080F6160
	.incbin "baserom.gba", 0xF60A8, 0x8
	.4byte .LNpcSchedule_080F6178
	.incbin "baserom.gba", 0xF60B4, 0x8
	.4byte .LNpcSchedule_080F6190
	.incbin "baserom.gba", 0xF60C0, 0x14
	.4byte .LNpcSchedule_080F61A0
	.incbin "baserom.gba", 0xF60D8, 0x14
	.4byte .LNpcSchedule_080F61C0
	.incbin "baserom.gba", 0xF60F0, 0x8
	.4byte .LNpcSchedule_080F61E0
	.incbin "baserom.gba", 0xF60FC, 0x14
.LNpcSchedule_080F6110:
	.incbin "baserom.gba", 0xF6110, 0x10
.LNpcSchedule_080F6120:
	.incbin "baserom.gba", 0xF6120, 0x18
.LNpcSchedule_080F6138:
	.incbin "baserom.gba", 0xF6138, 0x10
.LNpcSchedule_080F6148:
	.incbin "baserom.gba", 0xF6148, 0x18
.LNpcSchedule_080F6160:
	.incbin "baserom.gba", 0xF6160, 0x18
.LNpcSchedule_080F6178:
	.incbin "baserom.gba", 0xF6178, 0x18
.LNpcSchedule_080F6190:
	.incbin "baserom.gba", 0xF6190, 0x10
.LNpcSchedule_080F61A0:
	.incbin "baserom.gba", 0xF61A0, 0x20
.LNpcSchedule_080F61C0:
	.incbin "baserom.gba", 0xF61C0, 0x20
.LNpcSchedule_080F61E0:
	.incbin "baserom.gba", 0xF61E0, 0x1C

	.global gUnk_080F61FC
gUnk_080F61FC:
	.4byte SelectNpcSchedule_080F61FC
	.incbin "baserom.gba", 0xF6200, 0x4
	.4byte .LNpcSchedule_080F6208
.LNpcSchedule_080F6208:
	.incbin "baserom.gba", 0xF6208, 0x4
	.4byte .LNpcSchedule_080F6220
	.4byte .LNpcSchedule_080F6228
	.4byte .LNpcSchedule_080F6230
	.4byte .LNpcSchedule_080F6238
	.4byte .LNpcSchedule_080F6240
.LNpcSchedule_080F6220:
	.incbin "baserom.gba", 0xF6220, 0x4
	.4byte .LNpcSchedule_080F6248
.LNpcSchedule_080F6228:
	.incbin "baserom.gba", 0xF6228, 0x4
	.4byte .LNpcSchedule_080F6270
.LNpcSchedule_080F6230:
	.incbin "baserom.gba", 0xF6230, 0x4
	.4byte .LNpcSchedule_080F6278
.LNpcSchedule_080F6238:
	.incbin "baserom.gba", 0xF6238, 0x4
	.4byte .LNpcSchedule_080F6280
.LNpcSchedule_080F6240:
	.incbin "baserom.gba", 0xF6240, 0x4
	.4byte .LNpcSchedule_080F6288
.LNpcSchedule_080F6248:
	.incbin "baserom.gba", 0xF6248, 0x4
	.4byte .LNpcSchedule_080F62B0
	.incbin "baserom.gba", 0xF6250, 0x4
	.4byte .LNpcSchedule_080F62BC
	.incbin "baserom.gba", 0xF6258, 0x4
	.4byte .LNpcSchedule_080F62C8
	.incbin "baserom.gba", 0xF6260, 0x4
	.4byte .LNpcSchedule_080F62D4
	.incbin "baserom.gba", 0xF6268, 0x4
	.4byte .LNpcSchedule_080F62B0
.LNpcSchedule_080F6270:
	.incbin "baserom.gba", 0xF6270, 0x4
	.4byte .LNpcSchedule_080F62B0
.LNpcSchedule_080F6278:
	.incbin "baserom.gba", 0xF6278, 0x4
	.4byte .LNpcSchedule_080F62B0
.LNpcSchedule_080F6280:
	.incbin "baserom.gba", 0xF6280, 0x4
	.4byte .LNpcSchedule_080F62B0
.LNpcSchedule_080F6288:
	.incbin "baserom.gba", 0xF6288, 0x4
	.4byte .LNpcSchedule_080F62B0
	.incbin "baserom.gba", 0xF6290, 0x4
	.4byte .LNpcSchedule_080F62F8
	.incbin "baserom.gba", 0xF6298, 0x4
	.4byte .LNpcSchedule_080F62E0
	.incbin "baserom.gba", 0xF62A0, 0x4
	.4byte .LNpcSchedule_080F62EC
	.incbin "baserom.gba", 0xF62A8, 0x4
	.4byte .LNpcSchedule_080F62B0
.LNpcSchedule_080F62B0:
	.4byte .LNpcSchedule_080F6304
	.incbin "baserom.gba", 0xF62B4, 0x8
.LNpcSchedule_080F62BC:
	.4byte .LNpcSchedule_080F6314
	.incbin "baserom.gba", 0xF62C0, 0x8
.LNpcSchedule_080F62C8:
	.incbin "baserom.gba", 0xF62C8, 0xC
.LNpcSchedule_080F62D4:
	.4byte .LNpcSchedule_080F632C
	.incbin "baserom.gba", 0xF62D8, 0x8
.LNpcSchedule_080F62E0:
	.incbin "baserom.gba", 0xF62E0, 0xC
.LNpcSchedule_080F62EC:
	.4byte .LNpcSchedule_080F6344
	.incbin "baserom.gba", 0xF62F0, 0x8
.LNpcSchedule_080F62F8:
	.4byte .LNpcSchedule_080F6354
	.incbin "baserom.gba", 0xF62FC, 0x8
.LNpcSchedule_080F6304:
	.incbin "baserom.gba", 0xF6304, 0x10
.LNpcSchedule_080F6314:
	.incbin "baserom.gba", 0xF6314, 0x18
.LNpcSchedule_080F632C:
	.incbin "baserom.gba", 0xF632C, 0x18
.LNpcSchedule_080F6344:
	.incbin "baserom.gba", 0xF6344, 0x10
.LNpcSchedule_080F6354:
	.incbin "baserom.gba", 0xF6354, 0x1C

	.global gUnk_080F6370
gUnk_080F6370:
	.4byte SelectNpcSchedule_080F6370
	.incbin "baserom.gba", 0xF6374, 0x4
	.4byte .LNpcSchedule_080F637C
.LNpcSchedule_080F637C:
	.incbin "baserom.gba", 0xF637C, 0x4
	.4byte .LNpcSchedule_080F6394
	.4byte .LNpcSchedule_080F639C
	.4byte .LNpcSchedule_080F63A4
	.4byte .LNpcSchedule_080F63AC
	.4byte .LNpcSchedule_080F63B4
.LNpcSchedule_080F6394:
	.incbin "baserom.gba", 0xF6394, 0x4
	.4byte .LNpcSchedule_080F63BC
.LNpcSchedule_080F639C:
	.incbin "baserom.gba", 0xF639C, 0x4
	.4byte .LNpcSchedule_080F641C
.LNpcSchedule_080F63A4:
	.incbin "baserom.gba", 0xF63A4, 0x4
	.4byte .LNpcSchedule_080F6454
.LNpcSchedule_080F63AC:
	.incbin "baserom.gba", 0xF63AC, 0x4
	.4byte .LNpcSchedule_080F64B4
.LNpcSchedule_080F63B4:
	.incbin "baserom.gba", 0xF63B4, 0x4
	.4byte .LNpcSchedule_080F64FC
.LNpcSchedule_080F63BC:
	.incbin "baserom.gba", 0xF63BC, 0x4
	.4byte .LNpcSchedule_080F6510
	.incbin "baserom.gba", 0xF63C4, 0x4
	.4byte .LNpcSchedule_080F6504
	.incbin "baserom.gba", 0xF63CC, 0x4
	.4byte .LNpcSchedule_080F6540
	.incbin "baserom.gba", 0xF63D4, 0x4
	.4byte .LNpcSchedule_080F651C
	.incbin "baserom.gba", 0xF63DC, 0x4
	.4byte .LNpcSchedule_080F6528
	.incbin "baserom.gba", 0xF63E4, 0x4
	.4byte .LNpcSchedule_080F6534
	.incbin "baserom.gba", 0xF63EC, 0x4
	.4byte .LNpcSchedule_080F654C
	.incbin "baserom.gba", 0xF63F4, 0x4
	.4byte .LNpcSchedule_080F6504
	.incbin "baserom.gba", 0xF63FC, 0x4
	.4byte .LNpcSchedule_080F6558
	.incbin "baserom.gba", 0xF6404, 0x4
	.4byte .LNpcSchedule_080F6564
	.incbin "baserom.gba", 0xF640C, 0x4
	.4byte .LNpcSchedule_080F6570
	.incbin "baserom.gba", 0xF6414, 0x4
	.4byte .LNpcSchedule_080F6510
.LNpcSchedule_080F641C:
	.incbin "baserom.gba", 0xF641C, 0x4
	.4byte .LNpcSchedule_080F6510
	.incbin "baserom.gba", 0xF6424, 0x4
	.4byte .LNpcSchedule_080F6504
	.incbin "baserom.gba", 0xF642C, 0x4
	.4byte .LNpcSchedule_080F6558
	.incbin "baserom.gba", 0xF6434, 0x4
	.4byte .LNpcSchedule_080F6564
	.incbin "baserom.gba", 0xF643C, 0x4
	.4byte .LNpcSchedule_080F6570
	.incbin "baserom.gba", 0xF6444, 0x4
	.4byte .LNpcSchedule_080F6504
	.incbin "baserom.gba", 0xF644C, 0x4
	.4byte .LNpcSchedule_080F6510
.LNpcSchedule_080F6454:
	.incbin "baserom.gba", 0xF6454, 0x4
	.4byte .LNpcSchedule_080F6510
	.incbin "baserom.gba", 0xF645C, 0x4
	.4byte .LNpcSchedule_080F6504
	.incbin "baserom.gba", 0xF6464, 0x4
	.4byte .LNpcSchedule_080F6540
	.incbin "baserom.gba", 0xF646C, 0x4
	.4byte .LNpcSchedule_080F651C
	.incbin "baserom.gba", 0xF6474, 0x4
	.4byte .LNpcSchedule_080F6528
	.incbin "baserom.gba", 0xF647C, 0x4
	.4byte .LNpcSchedule_080F6534
	.incbin "baserom.gba", 0xF6484, 0x4
	.4byte .LNpcSchedule_080F654C
	.incbin "baserom.gba", 0xF648C, 0x4
	.4byte .LNpcSchedule_080F6504
	.incbin "baserom.gba", 0xF6494, 0x4
	.4byte .LNpcSchedule_080F6558
	.incbin "baserom.gba", 0xF649C, 0x4
	.4byte .LNpcSchedule_080F6564
	.incbin "baserom.gba", 0xF64A4, 0x4
	.4byte .LNpcSchedule_080F6570
	.incbin "baserom.gba", 0xF64AC, 0x4
	.4byte .LNpcSchedule_080F6510
.LNpcSchedule_080F64B4:
	.incbin "baserom.gba", 0xF64B4, 0x4
	.4byte .LNpcSchedule_080F6510
	.incbin "baserom.gba", 0xF64BC, 0x4
	.4byte .LNpcSchedule_080F6504
	.incbin "baserom.gba", 0xF64C4, 0x4
	.4byte .LNpcSchedule_080F6558
	.incbin "baserom.gba", 0xF64CC, 0x4
	.4byte .LNpcSchedule_080F6564
	.incbin "baserom.gba", 0xF64D4, 0x4
	.4byte .LNpcSchedule_080F657C
	.incbin "baserom.gba", 0xF64DC, 0x4
	.4byte .LNpcSchedule_080F6588
	.incbin "baserom.gba", 0xF64E4, 0x4
	.4byte .LNpcSchedule_080F6594
	.incbin "baserom.gba", 0xF64EC, 0x4
	.4byte .LNpcSchedule_080F6504
	.incbin "baserom.gba", 0xF64F4, 0x4
	.4byte .LNpcSchedule_080F6510
.LNpcSchedule_080F64FC:
	.incbin "baserom.gba", 0xF64FC, 0x4
	.4byte .LNpcSchedule_080F6510
.LNpcSchedule_080F6504:
	.4byte .LNpcSchedule_080F65A0
	.incbin "baserom.gba", 0xF6508, 0x8
.LNpcSchedule_080F6510:
	.incbin "baserom.gba", 0xF6510, 0xC
.LNpcSchedule_080F651C:
	.4byte .LNpcSchedule_080F65B0
	.incbin "baserom.gba", 0xF6520, 0x8
.LNpcSchedule_080F6528:
	.4byte .LNpcSchedule_080F65C0
	.incbin "baserom.gba", 0xF652C, 0x8
.LNpcSchedule_080F6534:
	.incbin "baserom.gba", 0xF6534, 0xC
.LNpcSchedule_080F6540:
	.4byte .LNpcSchedule_080F65D0
	.incbin "baserom.gba", 0xF6544, 0x8
.LNpcSchedule_080F654C:
	.4byte .LNpcSchedule_080F65F8
	.incbin "baserom.gba", 0xF6550, 0x8
.LNpcSchedule_080F6558:
	.4byte .LNpcSchedule_080F6618
	.incbin "baserom.gba", 0xF655C, 0x8
.LNpcSchedule_080F6564:
	.incbin "baserom.gba", 0xF6564, 0xC
.LNpcSchedule_080F6570:
	.4byte .LNpcSchedule_080F6630
	.incbin "baserom.gba", 0xF6574, 0x8
.LNpcSchedule_080F657C:
	.4byte .LNpcSchedule_080F6648
	.incbin "baserom.gba", 0xF6580, 0x8
.LNpcSchedule_080F6588:
	.incbin "baserom.gba", 0xF6588, 0xC
.LNpcSchedule_080F6594:
	.4byte .LNpcSchedule_080F6680
	.incbin "baserom.gba", 0xF6598, 0x8
.LNpcSchedule_080F65A0:
	.incbin "baserom.gba", 0xF65A0, 0x10
.LNpcSchedule_080F65B0:
	.incbin "baserom.gba", 0xF65B0, 0x10
.LNpcSchedule_080F65C0:
	.incbin "baserom.gba", 0xF65C0, 0x10
.LNpcSchedule_080F65D0:
	.incbin "baserom.gba", 0xF65D0, 0x28
.LNpcSchedule_080F65F8:
	.incbin "baserom.gba", 0xF65F8, 0x20
.LNpcSchedule_080F6618:
	.incbin "baserom.gba", 0xF6618, 0x18
.LNpcSchedule_080F6630:
	.incbin "baserom.gba", 0xF6630, 0x18
.LNpcSchedule_080F6648:
	.incbin "baserom.gba", 0xF6648, 0x38
.LNpcSchedule_080F6680:
	.incbin "baserom.gba", 0xF6680, 0x44

	.global gUnk_080F66C4
gUnk_080F66C4:
	.4byte SelectNpcSchedule_080F66C4
	.incbin "baserom.gba", 0xF66C8, 0x4
	.4byte .LNpcSchedule_080F66D0
.LNpcSchedule_080F66D0:
	.incbin "baserom.gba", 0xF66D0, 0x4
	.4byte .LNpcSchedule_080F66E8
	.4byte .LNpcSchedule_080F66F0
	.4byte .LNpcSchedule_080F66F8
	.4byte .LNpcSchedule_080F6700
	.4byte .LNpcSchedule_080F6708
.LNpcSchedule_080F66E8:
	.incbin "baserom.gba", 0xF66E8, 0x4
	.4byte .LNpcSchedule_080F6710
.LNpcSchedule_080F66F0:
	.incbin "baserom.gba", 0xF66F0, 0x4
	.4byte .LNpcSchedule_080F6758
.LNpcSchedule_080F66F8:
	.incbin "baserom.gba", 0xF66F8, 0x4
	.4byte .LNpcSchedule_080F6790
.LNpcSchedule_080F6700:
	.incbin "baserom.gba", 0xF6700, 0x4
	.4byte .LNpcSchedule_080F67E8
.LNpcSchedule_080F6708:
	.incbin "baserom.gba", 0xF6708, 0x4
	.4byte .LNpcSchedule_080F6840
.LNpcSchedule_080F6710:
	.incbin "baserom.gba", 0xF6710, 0x4
	.4byte .LNpcSchedule_080F6848
	.incbin "baserom.gba", 0xF6718, 0x4
	.4byte .LNpcSchedule_080F6854
	.incbin "baserom.gba", 0xF6720, 0x4
	.4byte .LNpcSchedule_080F6860
	.incbin "baserom.gba", 0xF6728, 0x4
	.4byte .LNpcSchedule_080F686C
	.incbin "baserom.gba", 0xF6730, 0x4
	.4byte .LNpcSchedule_080F6878
	.incbin "baserom.gba", 0xF6738, 0x4
	.4byte .LNpcSchedule_080F6884
	.incbin "baserom.gba", 0xF6740, 0x4
	.4byte .LNpcSchedule_080F6890
	.incbin "baserom.gba", 0xF6748, 0x4
	.4byte .LNpcSchedule_080F6920
	.incbin "baserom.gba", 0xF6750, 0x4
	.4byte .LNpcSchedule_080F6848
.LNpcSchedule_080F6758:
	.incbin "baserom.gba", 0xF6758, 0x4
	.4byte .LNpcSchedule_080F6848
	.incbin "baserom.gba", 0xF6760, 0x4
	.4byte .LNpcSchedule_080F6854
	.incbin "baserom.gba", 0xF6768, 0x4
	.4byte .LNpcSchedule_080F689C
	.incbin "baserom.gba", 0xF6770, 0x4
	.4byte .LNpcSchedule_080F68A8
	.incbin "baserom.gba", 0xF6778, 0x4
	.4byte .LNpcSchedule_080F68B4
	.incbin "baserom.gba", 0xF6780, 0x4
	.4byte .LNpcSchedule_080F6920
	.incbin "baserom.gba", 0xF6788, 0x4
	.4byte .LNpcSchedule_080F6848
.LNpcSchedule_080F6790:
	.incbin "baserom.gba", 0xF6790, 0x4
	.4byte .LNpcSchedule_080F6848
	.incbin "baserom.gba", 0xF6798, 0x4
	.4byte .LNpcSchedule_080F6920
	.incbin "baserom.gba", 0xF67A0, 0x4
	.4byte .LNpcSchedule_080F68C0
	.incbin "baserom.gba", 0xF67A8, 0x4
	.4byte .LNpcSchedule_080F68CC
	.incbin "baserom.gba", 0xF67B0, 0x4
	.4byte .LNpcSchedule_080F68D8
	.incbin "baserom.gba", 0xF67B8, 0x4
	.4byte .LNpcSchedule_080F686C
	.incbin "baserom.gba", 0xF67C0, 0x4
	.4byte .LNpcSchedule_080F6878
	.incbin "baserom.gba", 0xF67C8, 0x4
	.4byte .LNpcSchedule_080F6884
	.incbin "baserom.gba", 0xF67D0, 0x4
	.4byte .LNpcSchedule_080F6890
	.incbin "baserom.gba", 0xF67D8, 0x4
	.4byte .LNpcSchedule_080F6920
	.incbin "baserom.gba", 0xF67E0, 0x4
	.4byte .LNpcSchedule_080F6848
.LNpcSchedule_080F67E8:
	.incbin "baserom.gba", 0xF67E8, 0x4
	.4byte .LNpcSchedule_080F6848
	.incbin "baserom.gba", 0xF67F0, 0x4
	.4byte .LNpcSchedule_080F6920
	.incbin "baserom.gba", 0xF67F8, 0x4
	.4byte .LNpcSchedule_080F68C0
	.incbin "baserom.gba", 0xF6800, 0x4
	.4byte .LNpcSchedule_080F68CC
	.incbin "baserom.gba", 0xF6808, 0x4
	.4byte .LNpcSchedule_080F68E4
	.incbin "baserom.gba", 0xF6810, 0x4
	.4byte .LNpcSchedule_080F68F0
	.incbin "baserom.gba", 0xF6818, 0x4
	.4byte .LNpcSchedule_080F68FC
	.incbin "baserom.gba", 0xF6820, 0x4
	.4byte .LNpcSchedule_080F6908
	.incbin "baserom.gba", 0xF6828, 0x4
	.4byte .LNpcSchedule_080F6914
	.incbin "baserom.gba", 0xF6830, 0x4
	.4byte .LNpcSchedule_080F6920
	.incbin "baserom.gba", 0xF6838, 0x4
	.4byte .LNpcSchedule_080F6848
.LNpcSchedule_080F6840:
	.incbin "baserom.gba", 0xF6840, 0x4
	.4byte .LNpcSchedule_080F6848
.LNpcSchedule_080F6848:
	.4byte .LNpcSchedule_080F692C
	.incbin "baserom.gba", 0xF684C, 0x8
.LNpcSchedule_080F6854:
	.incbin "baserom.gba", 0xF6854, 0xC
.LNpcSchedule_080F6860:
	.4byte .LNpcSchedule_080F693C
	.incbin "baserom.gba", 0xF6864, 0x8
.LNpcSchedule_080F686C:
	.4byte .LNpcSchedule_080F6954
	.incbin "baserom.gba", 0xF6870, 0x8
.LNpcSchedule_080F6878:
	.incbin "baserom.gba", 0xF6878, 0xC
.LNpcSchedule_080F6884:
	.4byte .LNpcSchedule_080F6964
	.incbin "baserom.gba", 0xF6888, 0x8
.LNpcSchedule_080F6890:
	.4byte .LNpcSchedule_080F6974
	.incbin "baserom.gba", 0xF6894, 0x8
.LNpcSchedule_080F689C:
	.4byte .LNpcSchedule_080F698C
	.incbin "baserom.gba", 0xF68A0, 0x8
.LNpcSchedule_080F68A8:
	.incbin "baserom.gba", 0xF68A8, 0xC
.LNpcSchedule_080F68B4:
	.4byte .LNpcSchedule_080F69B4
	.incbin "baserom.gba", 0xF68B8, 0x8
.LNpcSchedule_080F68C0:
	.4byte .LNpcSchedule_080F69EC
	.incbin "baserom.gba", 0xF68C4, 0x8
.LNpcSchedule_080F68CC:
	.incbin "baserom.gba", 0xF68CC, 0xC
.LNpcSchedule_080F68D8:
	.4byte .LNpcSchedule_080F6A24
	.incbin "baserom.gba", 0xF68DC, 0x8
.LNpcSchedule_080F68E4:
	.4byte .LNpcSchedule_080F6A4C
	.incbin "baserom.gba", 0xF68E8, 0x8
.LNpcSchedule_080F68F0:
	.incbin "baserom.gba", 0xF68F0, 0xC
.LNpcSchedule_080F68FC:
	.4byte .LNpcSchedule_080F6A84
	.incbin "baserom.gba", 0xF6900, 0x8
.LNpcSchedule_080F6908:
	.incbin "baserom.gba", 0xF6908, 0xC
.LNpcSchedule_080F6914:
	.4byte .LNpcSchedule_080F6ABC
	.incbin "baserom.gba", 0xF6918, 0x8
.LNpcSchedule_080F6920:
	.4byte .LNpcSchedule_080F6AF4
	.incbin "baserom.gba", 0xF6924, 0x8
.LNpcSchedule_080F692C:
	.incbin "baserom.gba", 0xF692C, 0x10
.LNpcSchedule_080F693C:
	.incbin "baserom.gba", 0xF693C, 0x18
.LNpcSchedule_080F6954:
	.incbin "baserom.gba", 0xF6954, 0x10
.LNpcSchedule_080F6964:
	.incbin "baserom.gba", 0xF6964, 0x10
.LNpcSchedule_080F6974:
	.incbin "baserom.gba", 0xF6974, 0x18
.LNpcSchedule_080F698C:
	.incbin "baserom.gba", 0xF698C, 0x28
.LNpcSchedule_080F69B4:
	.incbin "baserom.gba", 0xF69B4, 0x38
.LNpcSchedule_080F69EC:
	.incbin "baserom.gba", 0xF69EC, 0x38
.LNpcSchedule_080F6A24:
	.incbin "baserom.gba", 0xF6A24, 0x28
.LNpcSchedule_080F6A4C:
	.incbin "baserom.gba", 0xF6A4C, 0x38
.LNpcSchedule_080F6A84:
	.incbin "baserom.gba", 0xF6A84, 0x38
.LNpcSchedule_080F6ABC:
	.incbin "baserom.gba", 0xF6ABC, 0x38
.LNpcSchedule_080F6AF4:
	.incbin "baserom.gba", 0xF6AF4, 0x1C

	.global gUnk_080F6B10
gUnk_080F6B10:
	.4byte SelectNpcSchedule_080F6B10
	.incbin "baserom.gba", 0xF6B14, 0x4
	.4byte .LNpcSchedule_080F6B1C
.LNpcSchedule_080F6B1C:
	.incbin "baserom.gba", 0xF6B1C, 0x4
	.4byte .LNpcSchedule_080F6B24
.LNpcSchedule_080F6B24:
	.incbin "baserom.gba", 0xF6B24, 0x4
	.4byte .LNpcSchedule_080F6B2C
.LNpcSchedule_080F6B2C:
	.incbin "baserom.gba", 0xF6B2C, 0x4
	.4byte .LNpcSchedule_080F6B34
.LNpcSchedule_080F6B34:
	.incbin "baserom.gba", 0xF6B34, 0x18

	.global gUnk_080F6B4C
gUnk_080F6B4C:
	.4byte SelectNpcSchedule_080F6B4C
	.incbin "baserom.gba", 0xF6B50, 0x4
	.4byte .LNpcSchedule_080F6B58
.LNpcSchedule_080F6B58:
	.incbin "baserom.gba", 0xF6B58, 0x4
	.4byte .LNpcSchedule_080F6B64
	.4byte .LNpcSchedule_080F6B6C
.LNpcSchedule_080F6B64:
	.incbin "baserom.gba", 0xF6B64, 0x4
	.4byte .LNpcSchedule_080F6B74
.LNpcSchedule_080F6B6C:
	.incbin "baserom.gba", 0xF6B6C, 0x4
	.4byte .LNpcSchedule_080F6BF4
.LNpcSchedule_080F6B74:
	.incbin "baserom.gba", 0xF6B74, 0x4
	.4byte .LNpcSchedule_080F6BFC
	.incbin "baserom.gba", 0xF6B7C, 0x4
	.4byte .LNpcSchedule_080F6C08
	.incbin "baserom.gba", 0xF6B84, 0x4
	.4byte .LNpcSchedule_080F6C14
	.incbin "baserom.gba", 0xF6B8C, 0x4
	.4byte .LNpcSchedule_080F6C2C
	.incbin "baserom.gba", 0xF6B94, 0x4
	.4byte .LNpcSchedule_080F6C20
	.incbin "baserom.gba", 0xF6B9C, 0x4
	.4byte .LNpcSchedule_080F6C38
	.incbin "baserom.gba", 0xF6BA4, 0x4
	.4byte .LNpcSchedule_080F6C44
	.incbin "baserom.gba", 0xF6BAC, 0x4
	.4byte .LNpcSchedule_080F6C50
	.incbin "baserom.gba", 0xF6BB4, 0x4
	.4byte .LNpcSchedule_080F6C5C
	.incbin "baserom.gba", 0xF6BBC, 0x4
	.4byte .LNpcSchedule_080F6C68
	.incbin "baserom.gba", 0xF6BC4, 0x4
	.4byte .LNpcSchedule_080F6C74
	.incbin "baserom.gba", 0xF6BCC, 0x4
	.4byte .LNpcSchedule_080F6BFC
	.incbin "baserom.gba", 0xF6BD4, 0x4
	.4byte .LNpcSchedule_080F6C80
	.incbin "baserom.gba", 0xF6BDC, 0x4
	.4byte .LNpcSchedule_080F6C8C
	.incbin "baserom.gba", 0xF6BE4, 0x4
	.4byte .LNpcSchedule_080F6C98
	.incbin "baserom.gba", 0xF6BEC, 0x4
	.4byte .LNpcSchedule_080F6BFC
.LNpcSchedule_080F6BF4:
	.incbin "baserom.gba", 0xF6BF4, 0x4
	.4byte .LNpcSchedule_080F6BFC
.LNpcSchedule_080F6BFC:
	.4byte .LNpcSchedule_080F6CA4
	.incbin "baserom.gba", 0xF6C00, 0x8
.LNpcSchedule_080F6C08:
	.4byte .LNpcSchedule_080F6CB4
	.incbin "baserom.gba", 0xF6C0C, 0x8
.LNpcSchedule_080F6C14:
	.4byte .LNpcSchedule_080F6CDC
	.incbin "baserom.gba", 0xF6C18, 0x8
.LNpcSchedule_080F6C20:
	.4byte .LNpcSchedule_080F6D14
	.incbin "baserom.gba", 0xF6C24, 0x8
.LNpcSchedule_080F6C2C:
	.incbin "baserom.gba", 0xF6C2C, 0xC
.LNpcSchedule_080F6C38:
	.4byte .LNpcSchedule_080F6D3C
	.incbin "baserom.gba", 0xF6C3C, 0x8
.LNpcSchedule_080F6C44:
	.incbin "baserom.gba", 0xF6C44, 0xC
.LNpcSchedule_080F6C50:
	.4byte .LNpcSchedule_080F6D54
	.incbin "baserom.gba", 0xF6C54, 0x8
.LNpcSchedule_080F6C5C:
	.4byte .LNpcSchedule_080F6D6C
	.incbin "baserom.gba", 0xF6C60, 0x8
.LNpcSchedule_080F6C68:
	.incbin "baserom.gba", 0xF6C68, 0xC
.LNpcSchedule_080F6C74:
	.4byte .LNpcSchedule_080F6D84
	.incbin "baserom.gba", 0xF6C78, 0x8
.LNpcSchedule_080F6C80:
	.4byte .LNpcSchedule_080F6DAC
	.incbin "baserom.gba", 0xF6C84, 0x8
.LNpcSchedule_080F6C8C:
	.incbin "baserom.gba", 0xF6C8C, 0xC
.LNpcSchedule_080F6C98:
	.4byte .LNpcSchedule_080F6DC4
	.incbin "baserom.gba", 0xF6C9C, 0x8
.LNpcSchedule_080F6CA4:
	.incbin "baserom.gba", 0xF6CA4, 0x10
.LNpcSchedule_080F6CB4:
	.incbin "baserom.gba", 0xF6CB4, 0x28
.LNpcSchedule_080F6CDC:
	.incbin "baserom.gba", 0xF6CDC, 0x38
.LNpcSchedule_080F6D14:
	.incbin "baserom.gba", 0xF6D14, 0x28
.LNpcSchedule_080F6D3C:
	.incbin "baserom.gba", 0xF6D3C, 0x18
.LNpcSchedule_080F6D54:
	.incbin "baserom.gba", 0xF6D54, 0x18
.LNpcSchedule_080F6D6C:
	.incbin "baserom.gba", 0xF6D6C, 0x18
.LNpcSchedule_080F6D84:
	.incbin "baserom.gba", 0xF6D84, 0x28
.LNpcSchedule_080F6DAC:
	.incbin "baserom.gba", 0xF6DAC, 0x18
.LNpcSchedule_080F6DC4:
	.incbin "baserom.gba", 0xF6DC4, 0x24

	.global gUnk_080F6DE8
gUnk_080F6DE8:
	.4byte SelectNpcSchedule_080F6DE8
	.incbin "baserom.gba", 0xF6DEC, 0x4
	.4byte .LNpcSchedule_080F6DF4
.LNpcSchedule_080F6DF4:
	.incbin "baserom.gba", 0xF6DF4, 0x4
	.4byte .LNpcSchedule_080F6E1C
	.4byte .LNpcSchedule_080F6E24
	.4byte .LNpcSchedule_080F6E2C
	.4byte .LNpcSchedule_080F6E34
	.4byte .LNpcSchedule_080F6E3C
	.4byte .LNpcSchedule_080F6E44
	.4byte .LNpcSchedule_080F6E4C
	.4byte .LNpcSchedule_080F6E54
	.4byte .LNpcSchedule_080F6E5C
.LNpcSchedule_080F6E1C:
	.incbin "baserom.gba", 0xF6E1C, 0x4
	.4byte .LNpcSchedule_080F6E64
.LNpcSchedule_080F6E24:
	.incbin "baserom.gba", 0xF6E24, 0x4
	.4byte .LNpcSchedule_080F6E8C
.LNpcSchedule_080F6E2C:
	.incbin "baserom.gba", 0xF6E2C, 0x4
	.4byte .LNpcSchedule_080F6EC4
.LNpcSchedule_080F6E34:
	.incbin "baserom.gba", 0xF6E34, 0x4
	.4byte .LNpcSchedule_080F6ECC
.LNpcSchedule_080F6E3C:
	.incbin "baserom.gba", 0xF6E3C, 0x4
	.4byte .LNpcSchedule_080F6ED4
.LNpcSchedule_080F6E44:
	.incbin "baserom.gba", 0xF6E44, 0x4
	.4byte .LNpcSchedule_080F6EDC
.LNpcSchedule_080F6E4C:
	.incbin "baserom.gba", 0xF6E4C, 0x4
	.4byte .LNpcSchedule_080F6EE4
.LNpcSchedule_080F6E54:
	.incbin "baserom.gba", 0xF6E54, 0x4
	.4byte .LNpcSchedule_080F6EEC
.LNpcSchedule_080F6E5C:
	.incbin "baserom.gba", 0xF6E5C, 0x4
	.4byte .LNpcSchedule_080F6EF4
.LNpcSchedule_080F6E64:
	.incbin "baserom.gba", 0xF6E64, 0x4
	.4byte .LNpcSchedule_080F6F1C
	.incbin "baserom.gba", 0xF6E6C, 0x4
	.4byte .LNpcSchedule_080F6F28
	.incbin "baserom.gba", 0xF6E74, 0x4
	.4byte .LNpcSchedule_080F6F34
	.incbin "baserom.gba", 0xF6E7C, 0x4
	.4byte .LNpcSchedule_080F6F40
	.incbin "baserom.gba", 0xF6E84, 0x4
	.4byte .LNpcSchedule_080F6F34
.LNpcSchedule_080F6E8C:
	.incbin "baserom.gba", 0xF6E8C, 0x4
	.4byte .LNpcSchedule_080F6F1C
	.incbin "baserom.gba", 0xF6E94, 0x4
	.4byte .LNpcSchedule_080F6F28
	.incbin "baserom.gba", 0xF6E9C, 0x4
	.4byte .LNpcSchedule_080F6F34
	.incbin "baserom.gba", 0xF6EA4, 0x4
	.4byte .LNpcSchedule_080F6F4C
	.incbin "baserom.gba", 0xF6EAC, 0x4
	.4byte .LNpcSchedule_080F6F58
	.incbin "baserom.gba", 0xF6EB4, 0x4
	.4byte .LNpcSchedule_080F6F64
	.incbin "baserom.gba", 0xF6EBC, 0x4
	.4byte .LNpcSchedule_080F6F34
.LNpcSchedule_080F6EC4:
	.incbin "baserom.gba", 0xF6EC4, 0x4
	.4byte .LNpcSchedule_080F6F34
.LNpcSchedule_080F6ECC:
	.incbin "baserom.gba", 0xF6ECC, 0x4
	.4byte .LNpcSchedule_080F6F34
.LNpcSchedule_080F6ED4:
	.incbin "baserom.gba", 0xF6ED4, 0x4
	.4byte .LNpcSchedule_080F6F34
.LNpcSchedule_080F6EDC:
	.incbin "baserom.gba", 0xF6EDC, 0x4
	.4byte .LNpcSchedule_080F6F34
.LNpcSchedule_080F6EE4:
	.incbin "baserom.gba", 0xF6EE4, 0x4
	.4byte .LNpcSchedule_080F6F34
.LNpcSchedule_080F6EEC:
	.incbin "baserom.gba", 0xF6EEC, 0x4
	.4byte .LNpcSchedule_080F6F34
.LNpcSchedule_080F6EF4:
	.incbin "baserom.gba", 0xF6EF4, 0x4
	.4byte .LNpcSchedule_080F6F34
	.incbin "baserom.gba", 0xF6EFC, 0x4
	.4byte .LNpcSchedule_080F6F70
	.incbin "baserom.gba", 0xF6F04, 0x4
	.4byte .LNpcSchedule_080F6F7C
	.incbin "baserom.gba", 0xF6F0C, 0x4
	.4byte .LNpcSchedule_080F6F88
	.incbin "baserom.gba", 0xF6F14, 0x4
	.4byte .LNpcSchedule_080F6F34
.LNpcSchedule_080F6F1C:
	.4byte .LNpcSchedule_080F6F94
	.incbin "baserom.gba", 0xF6F20, 0x8
.LNpcSchedule_080F6F28:
	.4byte .LNpcSchedule_080F6FA4
	.incbin "baserom.gba", 0xF6F2C, 0x8
.LNpcSchedule_080F6F34:
	.incbin "baserom.gba", 0xF6F34, 0xC
.LNpcSchedule_080F6F40:
	.incbin "baserom.gba", 0xF6F40, 0xC
.LNpcSchedule_080F6F4C:
	.4byte .LNpcSchedule_080F6FBC
	.incbin "baserom.gba", 0xF6F50, 0x8
.LNpcSchedule_080F6F58:
	.incbin "baserom.gba", 0xF6F58, 0xC
.LNpcSchedule_080F6F64:
	.4byte .LNpcSchedule_080F6FCC
	.incbin "baserom.gba", 0xF6F68, 0x8
.LNpcSchedule_080F6F70:
	.4byte .LNpcSchedule_080F6FDC
	.incbin "baserom.gba", 0xF6F74, 0x8
.LNpcSchedule_080F6F7C:
	.incbin "baserom.gba", 0xF6F7C, 0xC
.LNpcSchedule_080F6F88:
	.4byte .LNpcSchedule_080F6FE4
	.incbin "baserom.gba", 0xF6F8C, 0x8
.LNpcSchedule_080F6F94:
	.incbin "baserom.gba", 0xF6F94, 0x10
.LNpcSchedule_080F6FA4:
	.incbin "baserom.gba", 0xF6FA4, 0x18
.LNpcSchedule_080F6FBC:
	.incbin "baserom.gba", 0xF6FBC, 0x10
.LNpcSchedule_080F6FCC:
	.incbin "baserom.gba", 0xF6FCC, 0x10
.LNpcSchedule_080F6FDC:
	.incbin "baserom.gba", 0xF6FDC, 0x8
.LNpcSchedule_080F6FE4:
	.incbin "baserom.gba", 0xF6FE4, 0x14

	.global gUnk_080F6FF8
gUnk_080F6FF8:
	.4byte SelectNpcSchedule_080F6FF8
	.incbin "baserom.gba", 0xF6FFC, 0x4
	.4byte .LNpcSchedule_080F7004
.LNpcSchedule_080F7004:
	.incbin "baserom.gba", 0xF7004, 0x4
	.4byte .LNpcSchedule_080F7018
	.4byte .LNpcSchedule_080F7020
	.4byte .LNpcSchedule_080F7028
	.4byte .LNpcSchedule_080F7030
.LNpcSchedule_080F7018:
	.incbin "baserom.gba", 0xF7018, 0x4
	.4byte .LNpcSchedule_080F7038
.LNpcSchedule_080F7020:
	.incbin "baserom.gba", 0xF7020, 0x4
	.4byte .LNpcSchedule_080F70A0
.LNpcSchedule_080F7028:
	.incbin "baserom.gba", 0xF7028, 0x4
	.4byte .LNpcSchedule_080F70D8
.LNpcSchedule_080F7030:
	.incbin "baserom.gba", 0xF7030, 0x4
	.4byte .LNpcSchedule_080F70E0
.LNpcSchedule_080F7038:
	.incbin "baserom.gba", 0xF7038, 0x4
	.4byte .LNpcSchedule_080F70E8
	.incbin "baserom.gba", 0xF7040, 0x4
	.4byte .LNpcSchedule_080F70F4
	.incbin "baserom.gba", 0xF7048, 0x4
	.4byte .LNpcSchedule_080F7100
	.incbin "baserom.gba", 0xF7050, 0x4
	.4byte .LNpcSchedule_080F710C
	.incbin "baserom.gba", 0xF7058, 0x4
	.4byte .LNpcSchedule_080F7118
	.incbin "baserom.gba", 0xF7060, 0x4
	.4byte .LNpcSchedule_080F7124
	.incbin "baserom.gba", 0xF7068, 0x4
	.4byte .LNpcSchedule_080F7130
	.incbin "baserom.gba", 0xF7070, 0x4
	.4byte .LNpcSchedule_080F710C
	.incbin "baserom.gba", 0xF7078, 0x4
	.4byte .LNpcSchedule_080F7118
	.incbin "baserom.gba", 0xF7080, 0x4
	.4byte .LNpcSchedule_080F7124
	.incbin "baserom.gba", 0xF7088, 0x4
	.4byte .LNpcSchedule_080F713C
	.incbin "baserom.gba", 0xF7090, 0x4
	.4byte .LNpcSchedule_080F7148
	.incbin "baserom.gba", 0xF7098, 0x4
	.4byte .LNpcSchedule_080F70E8
.LNpcSchedule_080F70A0:
	.incbin "baserom.gba", 0xF70A0, 0x4
	.4byte .LNpcSchedule_080F70E8
	.incbin "baserom.gba", 0xF70A8, 0x4
	.4byte .LNpcSchedule_080F70F4
	.incbin "baserom.gba", 0xF70B0, 0x4
	.4byte .LNpcSchedule_080F7154
	.incbin "baserom.gba", 0xF70B8, 0x4
	.4byte .LNpcSchedule_080F7160
	.incbin "baserom.gba", 0xF70C0, 0x4
	.4byte .LNpcSchedule_080F716C
	.incbin "baserom.gba", 0xF70C8, 0x4
	.4byte .LNpcSchedule_080F7148
	.incbin "baserom.gba", 0xF70D0, 0x4
	.4byte .LNpcSchedule_080F70E8
.LNpcSchedule_080F70D8:
	.incbin "baserom.gba", 0xF70D8, 0x4
	.4byte .LNpcSchedule_080F70E8
.LNpcSchedule_080F70E0:
	.incbin "baserom.gba", 0xF70E0, 0x4
	.4byte .LNpcSchedule_080F70E8
.LNpcSchedule_080F70E8:
	.incbin "baserom.gba", 0xF70E8, 0xC
.LNpcSchedule_080F70F4:
	.4byte .LNpcSchedule_080F7178
	.incbin "baserom.gba", 0xF70F8, 0x8
.LNpcSchedule_080F7100:
	.4byte .LNpcSchedule_080F7190
	.incbin "baserom.gba", 0xF7104, 0x8
.LNpcSchedule_080F710C:
	.incbin "baserom.gba", 0xF710C, 0xC
.LNpcSchedule_080F7118:
	.4byte .LNpcSchedule_080F71C0
	.incbin "baserom.gba", 0xF711C, 0x8
.LNpcSchedule_080F7124:
	.incbin "baserom.gba", 0xF7124, 0xC
.LNpcSchedule_080F7130:
	.4byte .LNpcSchedule_080F71D8
	.incbin "baserom.gba", 0xF7134, 0x8
.LNpcSchedule_080F713C:
	.4byte .LNpcSchedule_080F71F0
	.incbin "baserom.gba", 0xF7140, 0x8
.LNpcSchedule_080F7148:
	.4byte .LNpcSchedule_080F7220
	.incbin "baserom.gba", 0xF714C, 0x8
.LNpcSchedule_080F7154:
	.4byte .LNpcSchedule_080F7238
	.incbin "baserom.gba", 0xF7158, 0x8
.LNpcSchedule_080F7160:
	.incbin "baserom.gba", 0xF7160, 0xC
.LNpcSchedule_080F716C:
	.4byte .LNpcSchedule_080F7260
	.incbin "baserom.gba", 0xF7170, 0x8
.LNpcSchedule_080F7178:
	.incbin "baserom.gba", 0xF7178, 0x18
.LNpcSchedule_080F7190:
	.incbin "baserom.gba", 0xF7190, 0x30
.LNpcSchedule_080F71C0:
	.incbin "baserom.gba", 0xF71C0, 0x18
.LNpcSchedule_080F71D8:
	.incbin "baserom.gba", 0xF71D8, 0x18
.LNpcSchedule_080F71F0:
	.incbin "baserom.gba", 0xF71F0, 0x30
.LNpcSchedule_080F7220:
	.incbin "baserom.gba", 0xF7220, 0x18
.LNpcSchedule_080F7238:
	.incbin "baserom.gba", 0xF7238, 0x28
.LNpcSchedule_080F7260:
	.incbin "baserom.gba", 0xF7260, 0x34

	.global gUnk_080F7294
gUnk_080F7294:
	.4byte SelectNpcSchedule_080F7294
	.incbin "baserom.gba", 0xF7298, 0x4
	.4byte .LNpcSchedule_080F72A0
.LNpcSchedule_080F72A0:
	.incbin "baserom.gba", 0xF72A0, 0x4
	.4byte .LNpcSchedule_080F72C8
	.4byte .LNpcSchedule_080F72D0
	.4byte .LNpcSchedule_080F72D8
	.4byte .LNpcSchedule_080F72E0
	.4byte .LNpcSchedule_080F72E8
	.4byte .LNpcSchedule_080F72F0
	.4byte .LNpcSchedule_080F72F8
	.4byte .LNpcSchedule_080F7300
	.4byte .LNpcSchedule_080F7308
.LNpcSchedule_080F72C8:
	.incbin "baserom.gba", 0xF72C8, 0x4
	.4byte .LNpcSchedule_080F7310
.LNpcSchedule_080F72D0:
	.incbin "baserom.gba", 0xF72D0, 0x4
	.4byte .LNpcSchedule_080F7360
.LNpcSchedule_080F72D8:
	.incbin "baserom.gba", 0xF72D8, 0x4
	.4byte .LNpcSchedule_080F73A8
.LNpcSchedule_080F72E0:
	.incbin "baserom.gba", 0xF72E0, 0x4
	.4byte .LNpcSchedule_080F73E0
.LNpcSchedule_080F72E8:
	.incbin "baserom.gba", 0xF72E8, 0x4
	.4byte .LNpcSchedule_080F7440
.LNpcSchedule_080F72F0:
	.incbin "baserom.gba", 0xF72F0, 0x4
	.4byte .LNpcSchedule_080F7490
.LNpcSchedule_080F72F8:
	.incbin "baserom.gba", 0xF72F8, 0x4
	.4byte .LNpcSchedule_080F74D8
.LNpcSchedule_080F7300:
	.incbin "baserom.gba", 0xF7300, 0x4
	.4byte .LNpcSchedule_080F7520
.LNpcSchedule_080F7308:
	.incbin "baserom.gba", 0xF7308, 0x4
	.4byte .LNpcSchedule_080F7528
.LNpcSchedule_080F7310:
	.incbin "baserom.gba", 0xF7310, 0x4
	.4byte .LNpcSchedule_080F7530
	.incbin "baserom.gba", 0xF7318, 0x4
	.4byte .LNpcSchedule_080F753C
	.incbin "baserom.gba", 0xF7320, 0x4
	.4byte .LNpcSchedule_080F7548
	.incbin "baserom.gba", 0xF7328, 0x4
	.4byte .LNpcSchedule_080F75C0
	.incbin "baserom.gba", 0xF7330, 0x4
	.4byte .LNpcSchedule_080F7554
	.incbin "baserom.gba", 0xF7338, 0x4
	.4byte .LNpcSchedule_080F7560
	.incbin "baserom.gba", 0xF7340, 0x4
	.4byte .LNpcSchedule_080F756C
	.incbin "baserom.gba", 0xF7348, 0x4
	.4byte .LNpcSchedule_080F7578
	.incbin "baserom.gba", 0xF7350, 0x4
	.4byte .LNpcSchedule_080F7584
	.incbin "baserom.gba", 0xF7358, 0x4
	.4byte .LNpcSchedule_080F7530
.LNpcSchedule_080F7360:
	.incbin "baserom.gba", 0xF7360, 0x4
	.4byte .LNpcSchedule_080F7530
	.incbin "baserom.gba", 0xF7368, 0x4
	.4byte .LNpcSchedule_080F753C
	.incbin "baserom.gba", 0xF7370, 0x4
	.4byte .LNpcSchedule_080F7560
	.incbin "baserom.gba", 0xF7378, 0x4
	.4byte .LNpcSchedule_080F756C
	.incbin "baserom.gba", 0xF7380, 0x4
	.4byte .LNpcSchedule_080F7578
	.incbin "baserom.gba", 0xF7388, 0x4
	.4byte .LNpcSchedule_080F759C
	.incbin "baserom.gba", 0xF7390, 0x4
	.4byte .LNpcSchedule_080F75A8
	.incbin "baserom.gba", 0xF7398, 0x4
	.4byte .LNpcSchedule_080F75B4
	.incbin "baserom.gba", 0xF73A0, 0x4
	.4byte .LNpcSchedule_080F7530
.LNpcSchedule_080F73A8:
	.incbin "baserom.gba", 0xF73A8, 0x4
	.4byte .LNpcSchedule_080F7530
	.incbin "baserom.gba", 0xF73B0, 0x4
	.4byte .LNpcSchedule_080F753C
	.incbin "baserom.gba", 0xF73B8, 0x4
	.4byte .LNpcSchedule_080F7560
	.incbin "baserom.gba", 0xF73C0, 0x4
	.4byte .LNpcSchedule_080F756C
	.incbin "baserom.gba", 0xF73C8, 0x4
	.4byte .LNpcSchedule_080F7578
	.incbin "baserom.gba", 0xF73D0, 0x4
	.4byte .LNpcSchedule_080F7584
	.incbin "baserom.gba", 0xF73D8, 0x4
	.4byte .LNpcSchedule_080F7530
.LNpcSchedule_080F73E0:
	.incbin "baserom.gba", 0xF73E0, 0x4
	.4byte .LNpcSchedule_080F7530
	.incbin "baserom.gba", 0xF73E8, 0x4
	.4byte .LNpcSchedule_080F753C
	.incbin "baserom.gba", 0xF73F0, 0x4
	.4byte .LNpcSchedule_080F75CC
	.incbin "baserom.gba", 0xF73F8, 0x4
	.4byte .LNpcSchedule_080F75D8
	.incbin "baserom.gba", 0xF7400, 0x4
	.4byte .LNpcSchedule_080F75E4
	.incbin "baserom.gba", 0xF7408, 0x4
	.4byte .LNpcSchedule_080F75F0
	.incbin "baserom.gba", 0xF7410, 0x4
	.4byte .LNpcSchedule_080F756C
	.incbin "baserom.gba", 0xF7418, 0x4
	.4byte .LNpcSchedule_080F7578
	.incbin "baserom.gba", 0xF7420, 0x4
	.4byte .LNpcSchedule_080F759C
	.incbin "baserom.gba", 0xF7428, 0x4
	.4byte .LNpcSchedule_080F75A8
	.incbin "baserom.gba", 0xF7430, 0x4
	.4byte .LNpcSchedule_080F75B4
	.incbin "baserom.gba", 0xF7438, 0x4
	.4byte .LNpcSchedule_080F7530
.LNpcSchedule_080F7440:
	.incbin "baserom.gba", 0xF7440, 0x4
	.4byte .LNpcSchedule_080F75FC
	.incbin "baserom.gba", 0xF7448, 0x4
	.4byte .LNpcSchedule_080F7614
	.incbin "baserom.gba", 0xF7450, 0x4
	.4byte .LNpcSchedule_080F7620
	.incbin "baserom.gba", 0xF7458, 0x4
	.4byte .LNpcSchedule_080F756C
	.incbin "baserom.gba", 0xF7460, 0x4
	.4byte .LNpcSchedule_080F7578
	.incbin "baserom.gba", 0xF7468, 0x4
	.4byte .LNpcSchedule_080F759C
	.incbin "baserom.gba", 0xF7470, 0x4
	.4byte .LNpcSchedule_080F75A8
	.incbin "baserom.gba", 0xF7478, 0x4
	.4byte .LNpcSchedule_080F762C
	.incbin "baserom.gba", 0xF7480, 0x4
	.4byte .LNpcSchedule_080F75FC
	.incbin "baserom.gba", 0xF7488, 0x4
	.4byte .LNpcSchedule_080F7608
.LNpcSchedule_080F7490:
	.incbin "baserom.gba", 0xF7490, 0x4
	.4byte .LNpcSchedule_080F7608
	.incbin "baserom.gba", 0xF7498, 0x4
	.4byte .LNpcSchedule_080F75FC
	.incbin "baserom.gba", 0xF74A0, 0x4
	.4byte .LNpcSchedule_080F7614
	.incbin "baserom.gba", 0xF74A8, 0x4
	.4byte .LNpcSchedule_080F75CC
	.incbin "baserom.gba", 0xF74B0, 0x4
	.4byte .LNpcSchedule_080F75D8
	.incbin "baserom.gba", 0xF74B8, 0x4
	.4byte .LNpcSchedule_080F75E4
	.incbin "baserom.gba", 0xF74C0, 0x4
	.4byte .LNpcSchedule_080F7590
	.incbin "baserom.gba", 0xF74C8, 0x4
	.4byte .LNpcSchedule_080F75FC
	.incbin "baserom.gba", 0xF74D0, 0x4
	.4byte .LNpcSchedule_080F7608
.LNpcSchedule_080F74D8:
	.incbin "baserom.gba", 0xF74D8, 0x4
	.4byte .LNpcSchedule_080F7608
	.incbin "baserom.gba", 0xF74E0, 0x4
	.4byte .LNpcSchedule_080F75FC
	.incbin "baserom.gba", 0xF74E8, 0x4
	.4byte .LNpcSchedule_080F7614
	.incbin "baserom.gba", 0xF74F0, 0x4
	.4byte .LNpcSchedule_080F7620
	.incbin "baserom.gba", 0xF74F8, 0x4
	.4byte .LNpcSchedule_080F756C
	.incbin "baserom.gba", 0xF7500, 0x4
	.4byte .LNpcSchedule_080F7578
	.incbin "baserom.gba", 0xF7508, 0x4
	.4byte .LNpcSchedule_080F7590
	.incbin "baserom.gba", 0xF7510, 0x4
	.4byte .LNpcSchedule_080F75FC
	.incbin "baserom.gba", 0xF7518, 0x4
	.4byte .LNpcSchedule_080F7608
.LNpcSchedule_080F7520:
	.incbin "baserom.gba", 0xF7520, 0x4
	.4byte .LNpcSchedule_080F7530
.LNpcSchedule_080F7528:
	.incbin "baserom.gba", 0xF7528, 0x4
	.4byte .LNpcSchedule_080F75FC
.LNpcSchedule_080F7530:
	.incbin "baserom.gba", 0xF7530, 0xC
.LNpcSchedule_080F753C:
	.4byte .LNpcSchedule_080F7638
	.incbin "baserom.gba", 0xF7540, 0x8
.LNpcSchedule_080F7548:
	.4byte .LNpcSchedule_080F7650
	.incbin "baserom.gba", 0xF754C, 0x8
.LNpcSchedule_080F7554:
	.4byte .LNpcSchedule_080F7660
	.incbin "baserom.gba", 0xF7558, 0x8
.LNpcSchedule_080F7560:
	.4byte .LNpcSchedule_080F7670
	.incbin "baserom.gba", 0xF7564, 0x8
.LNpcSchedule_080F756C:
	.4byte .LNpcSchedule_080F7698
	.incbin "baserom.gba", 0xF7570, 0x8
.LNpcSchedule_080F7578:
	.4byte .LNpcSchedule_080F76B8
	.incbin "baserom.gba", 0xF757C, 0x8
.LNpcSchedule_080F7584:
	.4byte .LNpcSchedule_080F76D0
	.incbin "baserom.gba", 0xF7588, 0x8
.LNpcSchedule_080F7590:
	.4byte .LNpcSchedule_080F76E8
	.incbin "baserom.gba", 0xF7594, 0x8
.LNpcSchedule_080F759C:
	.4byte .LNpcSchedule_080F7710
	.incbin "baserom.gba", 0xF75A0, 0x8
.LNpcSchedule_080F75A8:
	.incbin "baserom.gba", 0xF75A8, 0xC
.LNpcSchedule_080F75B4:
	.4byte .LNpcSchedule_080F7738
	.incbin "baserom.gba", 0xF75B8, 0x8
.LNpcSchedule_080F75C0:
	.incbin "baserom.gba", 0xF75C0, 0xC
.LNpcSchedule_080F75CC:
	.4byte .LNpcSchedule_080F7760
	.incbin "baserom.gba", 0xF75D0, 0x8
.LNpcSchedule_080F75D8:
	.incbin "baserom.gba", 0xF75D8, 0xC
.LNpcSchedule_080F75E4:
	.4byte .LNpcSchedule_080F7770
	.incbin "baserom.gba", 0xF75E8, 0x8
.LNpcSchedule_080F75F0:
	.4byte .LNpcSchedule_080F7780
	.incbin "baserom.gba", 0xF75F4, 0x8
.LNpcSchedule_080F75FC:
	.incbin "baserom.gba", 0xF75FC, 0xC
.LNpcSchedule_080F7608:
	.incbin "baserom.gba", 0xF7608, 0xC
.LNpcSchedule_080F7614:
	.4byte .LNpcSchedule_080F7798
	.incbin "baserom.gba", 0xF7618, 0x8
.LNpcSchedule_080F7620:
	.4byte .LNpcSchedule_080F77C0
	.incbin "baserom.gba", 0xF7624, 0x8
.LNpcSchedule_080F762C:
	.4byte .LNpcSchedule_080F77D8
	.incbin "baserom.gba", 0xF7630, 0x8
.LNpcSchedule_080F7638:
	.incbin "baserom.gba", 0xF7638, 0x18
.LNpcSchedule_080F7650:
	.incbin "baserom.gba", 0xF7650, 0x10
.LNpcSchedule_080F7660:
	.incbin "baserom.gba", 0xF7660, 0x10
.LNpcSchedule_080F7670:
	.incbin "baserom.gba", 0xF7670, 0x28
.LNpcSchedule_080F7698:
	.incbin "baserom.gba", 0xF7698, 0x20
.LNpcSchedule_080F76B8:
	.incbin "baserom.gba", 0xF76B8, 0x18
.LNpcSchedule_080F76D0:
	.incbin "baserom.gba", 0xF76D0, 0x18
.LNpcSchedule_080F76E8:
	.incbin "baserom.gba", 0xF76E8, 0x28
.LNpcSchedule_080F7710:
	.incbin "baserom.gba", 0xF7710, 0x28
.LNpcSchedule_080F7738:
	.incbin "baserom.gba", 0xF7738, 0x28
.LNpcSchedule_080F7760:
	.incbin "baserom.gba", 0xF7760, 0x10
.LNpcSchedule_080F7770:
	.incbin "baserom.gba", 0xF7770, 0x10
.LNpcSchedule_080F7780:
	.incbin "baserom.gba", 0xF7780, 0x18
.LNpcSchedule_080F7798:
	.incbin "baserom.gba", 0xF7798, 0x28
.LNpcSchedule_080F77C0:
	.incbin "baserom.gba", 0xF77C0, 0x18
.LNpcSchedule_080F77D8:
	.incbin "baserom.gba", 0xF77D8, 0x24

	.global gUnk_080F77FC
gUnk_080F77FC:
	.4byte SelectNpcSchedule_080F77FC
	.incbin "baserom.gba", 0xF7800, 0x4
	.4byte .LNpcSchedule_080F7808
.LNpcSchedule_080F7808:
	.incbin "baserom.gba", 0xF7808, 0x4
	.4byte .LNpcSchedule_080F7820
	.4byte .LNpcSchedule_080F7828
	.4byte .LNpcSchedule_080F7830
	.4byte .LNpcSchedule_080F7838
	.4byte .LNpcSchedule_080F7840
.LNpcSchedule_080F7820:
	.incbin "baserom.gba", 0xF7820, 0x4
	.4byte .LNpcSchedule_080F7848
.LNpcSchedule_080F7828:
	.incbin "baserom.gba", 0xF7828, 0x4
	.4byte .LNpcSchedule_080F7888
.LNpcSchedule_080F7830:
	.incbin "baserom.gba", 0xF7830, 0x4
	.4byte .LNpcSchedule_080F7920
.LNpcSchedule_080F7838:
	.incbin "baserom.gba", 0xF7838, 0x4
	.4byte .LNpcSchedule_080F7960
.LNpcSchedule_080F7840:
	.incbin "baserom.gba", 0xF7840, 0x4
	.4byte .LNpcSchedule_080F7968
.LNpcSchedule_080F7848:
	.incbin "baserom.gba", 0xF7848, 0x4
	.4byte .LNpcSchedule_080F7970
	.incbin "baserom.gba", 0xF7850, 0x4
	.4byte .LNpcSchedule_080F797C
	.incbin "baserom.gba", 0xF7858, 0x4
	.4byte .LNpcSchedule_080F7988
	.incbin "baserom.gba", 0xF7860, 0x4
	.4byte .LNpcSchedule_080F79B8
	.incbin "baserom.gba", 0xF7868, 0x4
	.4byte .LNpcSchedule_080F79C4
	.incbin "baserom.gba", 0xF7870, 0x4
	.4byte .LNpcSchedule_080F79D0
	.incbin "baserom.gba", 0xF7878, 0x4
	.4byte .LNpcSchedule_080F79DC
	.incbin "baserom.gba", 0xF7880, 0x4
	.4byte .LNpcSchedule_080F7970
.LNpcSchedule_080F7888:
	.incbin "baserom.gba", 0xF7888, 0x4
	.4byte .LNpcSchedule_080F7970
	.incbin "baserom.gba", 0xF7890, 0x4
	.4byte .LNpcSchedule_080F79E8
	.incbin "baserom.gba", 0xF7898, 0x4
	.4byte .LNpcSchedule_080F79F4
	.incbin "baserom.gba", 0xF78A0, 0x4
	.4byte .LNpcSchedule_080F7A00
	.incbin "baserom.gba", 0xF78A8, 0x4
	.4byte .LNpcSchedule_080F7A0C
	.incbin "baserom.gba", 0xF78B0, 0x4
	.4byte .LNpcSchedule_080F7A18
	.incbin "baserom.gba", 0xF78B8, 0x4
	.4byte .LNpcSchedule_080F797C
	.incbin "baserom.gba", 0xF78C0, 0x4
	.4byte .LNpcSchedule_080F7988
	.incbin "baserom.gba", 0xF78C8, 0x4
	.4byte .LNpcSchedule_080F7994
	.incbin "baserom.gba", 0xF78D0, 0x4
	.4byte .LNpcSchedule_080F79A0
	.incbin "baserom.gba", 0xF78D8, 0x4
	.4byte .LNpcSchedule_080F79AC
	.incbin "baserom.gba", 0xF78E0, 0x4
	.4byte .LNpcSchedule_080F79DC
	.incbin "baserom.gba", 0xF78E8, 0x4
	.4byte .LNpcSchedule_080F797C
	.incbin "baserom.gba", 0xF78F0, 0x4
	.4byte .LNpcSchedule_080F7988
	.incbin "baserom.gba", 0xF78F8, 0x4
	.4byte .LNpcSchedule_080F79B8
	.incbin "baserom.gba", 0xF7900, 0x4
	.4byte .LNpcSchedule_080F797C
	.incbin "baserom.gba", 0xF7908, 0x4
	.4byte .LNpcSchedule_080F79D0
	.incbin "baserom.gba", 0xF7910, 0x4
	.4byte .LNpcSchedule_080F79DC
	.incbin "baserom.gba", 0xF7918, 0x4
	.4byte .LNpcSchedule_080F7970
.LNpcSchedule_080F7920:
	.incbin "baserom.gba", 0xF7920, 0x4
	.4byte .LNpcSchedule_080F7970
	.incbin "baserom.gba", 0xF7928, 0x4
	.4byte .LNpcSchedule_080F797C
	.incbin "baserom.gba", 0xF7930, 0x4
	.4byte .LNpcSchedule_080F7988
	.incbin "baserom.gba", 0xF7938, 0x4
	.4byte .LNpcSchedule_080F79B8
	.incbin "baserom.gba", 0xF7940, 0x4
	.4byte .LNpcSchedule_080F79C4
	.incbin "baserom.gba", 0xF7948, 0x4
	.4byte .LNpcSchedule_080F79D0
	.incbin "baserom.gba", 0xF7950, 0x4
	.4byte .LNpcSchedule_080F79DC
	.incbin "baserom.gba", 0xF7958, 0x4
	.4byte .LNpcSchedule_080F7970
.LNpcSchedule_080F7960:
	.incbin "baserom.gba", 0xF7960, 0x4
	.4byte .LNpcSchedule_080F7970
.LNpcSchedule_080F7968:
	.incbin "baserom.gba", 0xF7968, 0x4
	.4byte .LNpcSchedule_080F797C
.LNpcSchedule_080F7970:
	.4byte .LNpcSchedule_080F7A24
	.incbin "baserom.gba", 0xF7974, 0x8
.LNpcSchedule_080F797C:
	.incbin "baserom.gba", 0xF797C, 0xC
.LNpcSchedule_080F7988:
	.4byte .LNpcSchedule_080F7A34
	.incbin "baserom.gba", 0xF798C, 0x8
.LNpcSchedule_080F7994:
	.4byte .LNpcSchedule_080F7A4C
	.incbin "baserom.gba", 0xF7998, 0x8
.LNpcSchedule_080F79A0:
	.incbin "baserom.gba", 0xF79A0, 0xC
.LNpcSchedule_080F79AC:
	.4byte .LNpcSchedule_080F7A74
	.incbin "baserom.gba", 0xF79B0, 0x8
.LNpcSchedule_080F79B8:
	.4byte .LNpcSchedule_080F7A9C
	.incbin "baserom.gba", 0xF79BC, 0x8
.LNpcSchedule_080F79C4:
	.incbin "baserom.gba", 0xF79C4, 0xC
.LNpcSchedule_080F79D0:
	.4byte .LNpcSchedule_080F7AB4
	.incbin "baserom.gba", 0xF79D4, 0x8
.LNpcSchedule_080F79DC:
	.4byte .LNpcSchedule_080F7ACC
	.incbin "baserom.gba", 0xF79E0, 0x8
.LNpcSchedule_080F79E8:
	.4byte .LNpcSchedule_080F7AE4
	.incbin "baserom.gba", 0xF79EC, 0x8
.LNpcSchedule_080F79F4:
	.4byte .LNpcSchedule_080F7AFC
	.incbin "baserom.gba", 0xF79F8, 0x8
.LNpcSchedule_080F7A00:
	.incbin "baserom.gba", 0xF7A00, 0xC
.LNpcSchedule_080F7A0C:
	.4byte .LNpcSchedule_080F7B0C
	.incbin "baserom.gba", 0xF7A10, 0x8
.LNpcSchedule_080F7A18:
	.4byte .LNpcSchedule_080F7B1C
	.incbin "baserom.gba", 0xF7A1C, 0x8
.LNpcSchedule_080F7A24:
	.incbin "baserom.gba", 0xF7A24, 0x10
.LNpcSchedule_080F7A34:
	.incbin "baserom.gba", 0xF7A34, 0x18
.LNpcSchedule_080F7A4C:
	.incbin "baserom.gba", 0xF7A4C, 0x28
.LNpcSchedule_080F7A74:
	.incbin "baserom.gba", 0xF7A74, 0x28
.LNpcSchedule_080F7A9C:
	.incbin "baserom.gba", 0xF7A9C, 0x18
.LNpcSchedule_080F7AB4:
	.incbin "baserom.gba", 0xF7AB4, 0x18
.LNpcSchedule_080F7ACC:
	.incbin "baserom.gba", 0xF7ACC, 0x18
.LNpcSchedule_080F7AE4:
	.incbin "baserom.gba", 0xF7AE4, 0x18
.LNpcSchedule_080F7AFC:
	.incbin "baserom.gba", 0xF7AFC, 0x10
.LNpcSchedule_080F7B0C:
	.incbin "baserom.gba", 0xF7B0C, 0x10
.LNpcSchedule_080F7B1C:
	.incbin "baserom.gba", 0xF7B1C, 0x24

	.global gCarpenterScheduleInfo
gCarpenterScheduleInfo:
	.4byte SelectCarpenterSchedule
	.incbin "baserom.gba", 0xF7B44, 0x4
	.4byte .LNpcSchedule_080F7B4C
.LNpcSchedule_080F7B4C:
	.incbin "baserom.gba", 0xF7B4C, 0x4
	.4byte .LNpcSchedule_080F7B88
	.4byte .LNpcSchedule_080F7B90
	.4byte .LNpcSchedule_080F7B98
	.4byte .LNpcSchedule_080F7BA0
	.4byte .LNpcSchedule_080F7BA8
	.4byte .LNpcSchedule_080F7BB0
	.4byte .LNpcSchedule_080F7BB8
	.4byte .LNpcSchedule_080F7BC0
	.4byte .LNpcSchedule_080F7BC8
	.4byte .LNpcSchedule_080F7BD0
	.4byte .LNpcSchedule_080F7BD8
	.4byte .LNpcSchedule_080F7BE0
	.4byte .LNpcSchedule_080F7BE8
	.4byte .LNpcSchedule_080F7BF0
.LNpcSchedule_080F7B88:
	.incbin "baserom.gba", 0xF7B88, 0x4
	.4byte .LNpcSchedule_080F7BF8
.LNpcSchedule_080F7B90:
	.incbin "baserom.gba", 0xF7B90, 0x4
	.4byte .LNpcSchedule_080F7C30
.LNpcSchedule_080F7B98:
	.incbin "baserom.gba", 0xF7B98, 0x4
	.4byte .LNpcSchedule_080F7C88
.LNpcSchedule_080F7BA0:
	.incbin "baserom.gba", 0xF7BA0, 0x4
	.4byte .LNpcSchedule_080F7CE8
.LNpcSchedule_080F7BA8:
	.incbin "baserom.gba", 0xF7BA8, 0x4
	.4byte .LNpcSchedule_080F7D20
.LNpcSchedule_080F7BB0:
	.incbin "baserom.gba", 0xF7BB0, 0x4
	.4byte .LNpcSchedule_080F7D28
.LNpcSchedule_080F7BB8:
	.incbin "baserom.gba", 0xF7BB8, 0x4
	.4byte .LNpcSchedule_080F7D30
.LNpcSchedule_080F7BC0:
	.incbin "baserom.gba", 0xF7BC0, 0x4
	.4byte .LNpcSchedule_080F7D38
.LNpcSchedule_080F7BC8:
	.incbin "baserom.gba", 0xF7BC8, 0x4
	.4byte .LNpcSchedule_080F7D40
.LNpcSchedule_080F7BD0:
	.incbin "baserom.gba", 0xF7BD0, 0x4
	.4byte .LNpcSchedule_080F7D48
.LNpcSchedule_080F7BD8:
	.incbin "baserom.gba", 0xF7BD8, 0x4
	.4byte .LNpcSchedule_080F7D50
.LNpcSchedule_080F7BE0:
	.incbin "baserom.gba", 0xF7BE0, 0x4
	.4byte .LNpcSchedule_080F7D58
.LNpcSchedule_080F7BE8:
	.incbin "baserom.gba", 0xF7BE8, 0x4
	.4byte .LNpcSchedule_080F7D60
.LNpcSchedule_080F7BF0:
	.incbin "baserom.gba", 0xF7BF0, 0x4
	.4byte .LNpcSchedule_080F7D68
.LNpcSchedule_080F7BF8:
	.incbin "baserom.gba", 0xF7BF8, 0x4
	.4byte .LNpcSchedule_080F7D70
	.incbin "baserom.gba", 0xF7C00, 0x4
	.4byte .LNpcSchedule_080F7D7C
	.incbin "baserom.gba", 0xF7C08, 0x4
	.4byte .LNpcSchedule_080F7D88
	.incbin "baserom.gba", 0xF7C10, 0x4
	.4byte .LNpcSchedule_080F7D94
	.incbin "baserom.gba", 0xF7C18, 0x4
	.4byte .LNpcSchedule_080F7DA0
	.incbin "baserom.gba", 0xF7C20, 0x4
	.4byte .LNpcSchedule_080F7DAC
	.incbin "baserom.gba", 0xF7C28, 0x4
	.4byte .LNpcSchedule_080F7D70
.LNpcSchedule_080F7C30:
	.incbin "baserom.gba", 0xF7C30, 0x4
	.4byte .LNpcSchedule_080F7D70
	.incbin "baserom.gba", 0xF7C38, 0x4
	.4byte .LNpcSchedule_080F7D7C
	.incbin "baserom.gba", 0xF7C40, 0x4
	.4byte .LNpcSchedule_080F7D88
	.incbin "baserom.gba", 0xF7C48, 0x4
	.4byte .LNpcSchedule_080F7D94
	.incbin "baserom.gba", 0xF7C50, 0x4
	.4byte .LNpcSchedule_080F7DA0
	.incbin "baserom.gba", 0xF7C58, 0x4
	.4byte .LNpcSchedule_080F7DAC
	.incbin "baserom.gba", 0xF7C60, 0x4
	.4byte .LNpcSchedule_080F7D70
	.incbin "baserom.gba", 0xF7C68, 0x4
	.4byte .LNpcSchedule_080F7DB8
	.incbin "baserom.gba", 0xF7C70, 0x4
	.4byte .LNpcSchedule_080F7DC4
	.incbin "baserom.gba", 0xF7C78, 0x4
	.4byte .LNpcSchedule_080F7DD0
	.incbin "baserom.gba", 0xF7C80, 0x4
	.4byte .LNpcSchedule_080F7D70
.LNpcSchedule_080F7C88:
	.incbin "baserom.gba", 0xF7C88, 0x4
	.4byte .LNpcSchedule_080F7D70
	.incbin "baserom.gba", 0xF7C90, 0x4
	.4byte .LNpcSchedule_080F7D7C
	.incbin "baserom.gba", 0xF7C98, 0x4
	.4byte .LNpcSchedule_080F7D88
	.incbin "baserom.gba", 0xF7CA0, 0x4
	.4byte .LNpcSchedule_080F7D94
	.incbin "baserom.gba", 0xF7CA8, 0x4
	.4byte .LNpcSchedule_080F7DA0
	.incbin "baserom.gba", 0xF7CB0, 0x4
	.4byte .LNpcSchedule_080F7DDC
	.incbin "baserom.gba", 0xF7CB8, 0x4
	.4byte .LNpcSchedule_080F7DE8
	.incbin "baserom.gba", 0xF7CC0, 0x4
	.4byte .LNpcSchedule_080F7DF4
	.incbin "baserom.gba", 0xF7CC8, 0x4
	.4byte .LNpcSchedule_080F7E00
	.incbin "baserom.gba", 0xF7CD0, 0x4
	.4byte .LNpcSchedule_080F7E0C
	.incbin "baserom.gba", 0xF7CD8, 0x4
	.4byte .LNpcSchedule_080F7E18
	.incbin "baserom.gba", 0xF7CE0, 0x4
	.4byte .LNpcSchedule_080F7D70
.LNpcSchedule_080F7CE8:
	.incbin "baserom.gba", 0xF7CE8, 0x4
	.4byte .LNpcSchedule_080F7D70
	.incbin "baserom.gba", 0xF7CF0, 0x4
	.4byte .LNpcSchedule_080F7D7C
	.incbin "baserom.gba", 0xF7CF8, 0x4
	.4byte .LNpcSchedule_080F7E24
	.incbin "baserom.gba", 0xF7D00, 0x4
	.4byte .LNpcSchedule_080F7E30
	.incbin "baserom.gba", 0xF7D08, 0x4
	.4byte .LNpcSchedule_080F7E3C
	.incbin "baserom.gba", 0xF7D10, 0x4
	.4byte .LNpcSchedule_080F7DAC
	.incbin "baserom.gba", 0xF7D18, 0x4
	.4byte .LNpcSchedule_080F7D70
.LNpcSchedule_080F7D20:
	.incbin "baserom.gba", 0xF7D20, 0x4
	.4byte .LNpcSchedule_080F7D70
.LNpcSchedule_080F7D28:
	.incbin "baserom.gba", 0xF7D28, 0x4
	.4byte .LNpcSchedule_080F7E48
.LNpcSchedule_080F7D30:
	.incbin "baserom.gba", 0xF7D30, 0x4
	.4byte .LNpcSchedule_080F7E54
.LNpcSchedule_080F7D38:
	.incbin "baserom.gba", 0xF7D38, 0x4
	.4byte .LNpcSchedule_080F7E6C
.LNpcSchedule_080F7D40:
	.incbin "baserom.gba", 0xF7D40, 0x4
	.4byte .LNpcSchedule_080F7E78
.LNpcSchedule_080F7D48:
	.incbin "baserom.gba", 0xF7D48, 0x4
	.4byte .LNpcSchedule_080F7E60
.LNpcSchedule_080F7D50:
	.incbin "baserom.gba", 0xF7D50, 0x4
	.4byte .LNpcSchedule_080F7E60
.LNpcSchedule_080F7D58:
	.incbin "baserom.gba", 0xF7D58, 0x4
	.4byte .LNpcSchedule_080F7E60
.LNpcSchedule_080F7D60:
	.incbin "baserom.gba", 0xF7D60, 0x4
	.4byte .LNpcSchedule_080F7E60
.LNpcSchedule_080F7D68:
	.incbin "baserom.gba", 0xF7D68, 0x4
	.4byte .LNpcSchedule_080F7E84
.LNpcSchedule_080F7D70:
	.incbin "baserom.gba", 0xF7D70, 0xC
.LNpcSchedule_080F7D7C:
	.4byte .LNpcSchedule_080F7E90
	.incbin "baserom.gba", 0xF7D80, 0x8
.LNpcSchedule_080F7D88:
	.4byte .LNpcSchedule_080F7ED0
	.incbin "baserom.gba", 0xF7D8C, 0x8
.LNpcSchedule_080F7D94:
	.4byte .LNpcSchedule_080F7F50
	.incbin "baserom.gba", 0xF7D98, 0x8
.LNpcSchedule_080F7DA0:
	.4byte .LNpcSchedule_080F7F60
	.incbin "baserom.gba", 0xF7DA4, 0x8
.LNpcSchedule_080F7DAC:
	.4byte .LNpcSchedule_080F7FE0
	.incbin "baserom.gba", 0xF7DB0, 0x8
.LNpcSchedule_080F7DB8:
	.4byte .LNpcSchedule_080F8020
	.incbin "baserom.gba", 0xF7DBC, 0x8
.LNpcSchedule_080F7DC4:
	.4byte .LNpcSchedule_080F8038
	.incbin "baserom.gba", 0xF7DC8, 0x8
.LNpcSchedule_080F7DD0:
	.4byte .LNpcSchedule_080F8048
	.incbin "baserom.gba", 0xF7DD4, 0x8
.LNpcSchedule_080F7DDC:
	.4byte .LNpcSchedule_080F8060
	.incbin "baserom.gba", 0xF7DE0, 0x8
.LNpcSchedule_080F7DE8:
	.4byte .LNpcSchedule_080F8088
	.incbin "baserom.gba", 0xF7DEC, 0x8
.LNpcSchedule_080F7DF4:
	.4byte .LNpcSchedule_080F8098
	.incbin "baserom.gba", 0xF7DF8, 0x8
.LNpcSchedule_080F7E00:
	.incbin "baserom.gba", 0xF7E00, 0xC
.LNpcSchedule_080F7E0C:
	.4byte .LNpcSchedule_080F80B0
	.incbin "baserom.gba", 0xF7E10, 0x8
.LNpcSchedule_080F7E18:
	.4byte .LNpcSchedule_080F80D8
	.incbin "baserom.gba", 0xF7E1C, 0x8
.LNpcSchedule_080F7E24:
	.4byte .LNpcSchedule_080F80F0
	.incbin "baserom.gba", 0xF7E28, 0x8
.LNpcSchedule_080F7E30:
	.incbin "baserom.gba", 0xF7E30, 0xC
.LNpcSchedule_080F7E3C:
	.4byte .LNpcSchedule_080F8100
	.incbin "baserom.gba", 0xF7E40, 0x8
.LNpcSchedule_080F7E48:
	.4byte .LNpcSchedule_080F8110
	.incbin "baserom.gba", 0xF7E4C, 0x8
.LNpcSchedule_080F7E54:
	.4byte .LNpcSchedule_080F8128
	.incbin "baserom.gba", 0xF7E58, 0x8
.LNpcSchedule_080F7E60:
	.4byte .LNpcSchedule_080F8140
	.incbin "baserom.gba", 0xF7E64, 0x8
.LNpcSchedule_080F7E6C:
	.4byte .LNpcSchedule_080F8158
	.incbin "baserom.gba", 0xF7E70, 0x8
.LNpcSchedule_080F7E78:
	.4byte .LNpcSchedule_080F8170
	.incbin "baserom.gba", 0xF7E7C, 0x8
.LNpcSchedule_080F7E84:
	.4byte .LNpcSchedule_080F8188
	.incbin "baserom.gba", 0xF7E88, 0x8
.LNpcSchedule_080F7E90:
	.incbin "baserom.gba", 0xF7E90, 0x40
.LNpcSchedule_080F7ED0:
	.incbin "baserom.gba", 0xF7ED0, 0x80
.LNpcSchedule_080F7F50:
	.incbin "baserom.gba", 0xF7F50, 0x10
.LNpcSchedule_080F7F60:
	.incbin "baserom.gba", 0xF7F60, 0x80
.LNpcSchedule_080F7FE0:
	.incbin "baserom.gba", 0xF7FE0, 0x40
.LNpcSchedule_080F8020:
	.incbin "baserom.gba", 0xF8020, 0x18
.LNpcSchedule_080F8038:
	.incbin "baserom.gba", 0xF8038, 0x10
.LNpcSchedule_080F8048:
	.incbin "baserom.gba", 0xF8048, 0x18
.LNpcSchedule_080F8060:
	.incbin "baserom.gba", 0xF8060, 0x28
.LNpcSchedule_080F8088:
	.incbin "baserom.gba", 0xF8088, 0x10
.LNpcSchedule_080F8098:
	.incbin "baserom.gba", 0xF8098, 0x18
.LNpcSchedule_080F80B0:
	.incbin "baserom.gba", 0xF80B0, 0x28
.LNpcSchedule_080F80D8:
	.incbin "baserom.gba", 0xF80D8, 0x18
.LNpcSchedule_080F80F0:
	.incbin "baserom.gba", 0xF80F0, 0x10
.LNpcSchedule_080F8100:
	.incbin "baserom.gba", 0xF8100, 0x10
.LNpcSchedule_080F8110:
	.incbin "baserom.gba", 0xF8110, 0x18
.LNpcSchedule_080F8128:
	.incbin "baserom.gba", 0xF8128, 0x18
.LNpcSchedule_080F8140:
	.incbin "baserom.gba", 0xF8140, 0x18
.LNpcSchedule_080F8158:
	.incbin "baserom.gba", 0xF8158, 0x18
.LNpcSchedule_080F8170:
	.incbin "baserom.gba", 0xF8170, 0x18
.LNpcSchedule_080F8188:
	.incbin "baserom.gba", 0xF8188, 0x34

	.global gUnk_080F81BC
gUnk_080F81BC:
	.4byte SelectNpcSchedule_080F81BC
	.incbin "baserom.gba", 0xF81C0, 0x4
	.4byte .LNpcSchedule_080F81C8
.LNpcSchedule_080F81C8:
	.incbin "baserom.gba", 0xF81C8, 0x4
	.4byte .LNpcSchedule_080F81E4
	.4byte .LNpcSchedule_080F81EC
	.4byte .LNpcSchedule_080F81F4
	.4byte .LNpcSchedule_080F81FC
	.4byte .LNpcSchedule_080F8204
	.4byte .LNpcSchedule_080F820C
.LNpcSchedule_080F81E4:
	.incbin "baserom.gba", 0xF81E4, 0x4
	.4byte .LNpcSchedule_080F8214
.LNpcSchedule_080F81EC:
	.incbin "baserom.gba", 0xF81EC, 0x4
	.4byte .LNpcSchedule_080F8274
.LNpcSchedule_080F81F4:
	.incbin "baserom.gba", 0xF81F4, 0x4
	.4byte .LNpcSchedule_080F82C4
.LNpcSchedule_080F81FC:
	.incbin "baserom.gba", 0xF81FC, 0x4
	.4byte .LNpcSchedule_080F8324
.LNpcSchedule_080F8204:
	.incbin "baserom.gba", 0xF8204, 0x4
	.4byte .LNpcSchedule_080F832C
.LNpcSchedule_080F820C:
	.incbin "baserom.gba", 0xF820C, 0x4
	.4byte .LNpcSchedule_080F8334
.LNpcSchedule_080F8214:
	.incbin "baserom.gba", 0xF8214, 0x4
	.4byte .LNpcSchedule_080F8354
	.incbin "baserom.gba", 0xF821C, 0x4
	.4byte .LNpcSchedule_080F836C
	.incbin "baserom.gba", 0xF8224, 0x4
	.4byte .LNpcSchedule_080F8378
	.incbin "baserom.gba", 0xF822C, 0x4
	.4byte .LNpcSchedule_080F8384
	.incbin "baserom.gba", 0xF8234, 0x4
	.4byte .LNpcSchedule_080F8354
	.incbin "baserom.gba", 0xF823C, 0x4
	.4byte .LNpcSchedule_080F8390
	.incbin "baserom.gba", 0xF8244, 0x4
	.4byte .LNpcSchedule_080F839C
	.incbin "baserom.gba", 0xF824C, 0x4
	.4byte .LNpcSchedule_080F83A8
	.incbin "baserom.gba", 0xF8254, 0x4
	.4byte .LNpcSchedule_080F83B4
	.incbin "baserom.gba", 0xF825C, 0x4
	.4byte .LNpcSchedule_080F83C0
	.incbin "baserom.gba", 0xF8264, 0x4
	.4byte .LNpcSchedule_080F8354
	.incbin "baserom.gba", 0xF826C, 0x4
	.4byte .LNpcSchedule_080F8360
.LNpcSchedule_080F8274:
	.incbin "baserom.gba", 0xF8274, 0x4
	.4byte .LNpcSchedule_080F8354
	.incbin "baserom.gba", 0xF827C, 0x4
	.4byte .LNpcSchedule_080F836C
	.incbin "baserom.gba", 0xF8284, 0x4
	.4byte .LNpcSchedule_080F8378
	.incbin "baserom.gba", 0xF828C, 0x4
	.4byte .LNpcSchedule_080F8384
	.incbin "baserom.gba", 0xF8294, 0x4
	.4byte .LNpcSchedule_080F8354
	.incbin "baserom.gba", 0xF829C, 0x4
	.4byte .LNpcSchedule_080F836C
	.incbin "baserom.gba", 0xF82A4, 0x4
	.4byte .LNpcSchedule_080F8378
	.incbin "baserom.gba", 0xF82AC, 0x4
	.4byte .LNpcSchedule_080F8384
	.incbin "baserom.gba", 0xF82B4, 0x4
	.4byte .LNpcSchedule_080F8354
	.incbin "baserom.gba", 0xF82BC, 0x4
	.4byte .LNpcSchedule_080F8360
.LNpcSchedule_080F82C4:
	.incbin "baserom.gba", 0xF82C4, 0x4
	.4byte .LNpcSchedule_080F8354
	.incbin "baserom.gba", 0xF82CC, 0x4
	.4byte .LNpcSchedule_080F836C
	.incbin "baserom.gba", 0xF82D4, 0x4
	.4byte .LNpcSchedule_080F8378
	.incbin "baserom.gba", 0xF82DC, 0x4
	.4byte .LNpcSchedule_080F8384
	.incbin "baserom.gba", 0xF82E4, 0x4
	.4byte .LNpcSchedule_080F8354
	.incbin "baserom.gba", 0xF82EC, 0x4
	.4byte .LNpcSchedule_080F83CC
	.incbin "baserom.gba", 0xF82F4, 0x4
	.4byte .LNpcSchedule_080F83D8
	.incbin "baserom.gba", 0xF82FC, 0x4
	.4byte .LNpcSchedule_080F83E4
	.incbin "baserom.gba", 0xF8304, 0x4
	.4byte .LNpcSchedule_080F83F0
	.incbin "baserom.gba", 0xF830C, 0x4
	.4byte .LNpcSchedule_080F83FC
	.incbin "baserom.gba", 0xF8314, 0x4
	.4byte .LNpcSchedule_080F8354
	.incbin "baserom.gba", 0xF831C, 0x4
	.4byte .LNpcSchedule_080F8360
.LNpcSchedule_080F8324:
	.incbin "baserom.gba", 0xF8324, 0x4
	.4byte .LNpcSchedule_080F8354
.LNpcSchedule_080F832C:
	.incbin "baserom.gba", 0xF832C, 0x4
	.4byte .LNpcSchedule_080F8354
.LNpcSchedule_080F8334:
	.incbin "baserom.gba", 0xF8334, 0x4
	.4byte .LNpcSchedule_080F8420
	.incbin "baserom.gba", 0xF833C, 0x4
	.4byte .LNpcSchedule_080F8408
	.incbin "baserom.gba", 0xF8344, 0x4
	.4byte .LNpcSchedule_080F8414
	.incbin "baserom.gba", 0xF834C, 0x4
	.4byte .LNpcSchedule_080F8354
.LNpcSchedule_080F8354:
	.4byte .LNpcSchedule_080F842C
	.incbin "baserom.gba", 0xF8358, 0x8
.LNpcSchedule_080F8360:
	.4byte .LNpcSchedule_080F843C
	.incbin "baserom.gba", 0xF8364, 0x8
.LNpcSchedule_080F836C:
	.4byte .LNpcSchedule_080F844C
	.incbin "baserom.gba", 0xF8370, 0x8
.LNpcSchedule_080F8378:
	.4byte .LNpcSchedule_080F8464
	.incbin "baserom.gba", 0xF837C, 0x8
.LNpcSchedule_080F8384:
	.4byte .LNpcSchedule_080F8474
	.incbin "baserom.gba", 0xF8388, 0x8
.LNpcSchedule_080F8390:
	.4byte .LNpcSchedule_080F848C
	.incbin "baserom.gba", 0xF8394, 0x8
.LNpcSchedule_080F839C:
	.4byte .LNpcSchedule_080F84B4
	.incbin "baserom.gba", 0xF83A0, 0x8
.LNpcSchedule_080F83A8:
	.incbin "baserom.gba", 0xF83A8, 0xC
.LNpcSchedule_080F83B4:
	.4byte .LNpcSchedule_080F850C
	.incbin "baserom.gba", 0xF83B8, 0x8
.LNpcSchedule_080F83C0:
	.4byte .LNpcSchedule_080F8564
	.incbin "baserom.gba", 0xF83C4, 0x8
.LNpcSchedule_080F83CC:
	.4byte .LNpcSchedule_080F858C
	.incbin "baserom.gba", 0xF83D0, 0x8
.LNpcSchedule_080F83D8:
	.4byte .LNpcSchedule_080F85C4
	.incbin "baserom.gba", 0xF83DC, 0x8
.LNpcSchedule_080F83E4:
	.incbin "baserom.gba", 0xF83E4, 0xC
.LNpcSchedule_080F83F0:
	.4byte .LNpcSchedule_080F85EC
	.incbin "baserom.gba", 0xF83F4, 0x8
.LNpcSchedule_080F83FC:
	.4byte .LNpcSchedule_080F8614
	.incbin "baserom.gba", 0xF8400, 0x8
.LNpcSchedule_080F8408:
	.incbin "baserom.gba", 0xF8408, 0xC
.LNpcSchedule_080F8414:
	.4byte .LNpcSchedule_080F864C
	.incbin "baserom.gba", 0xF8418, 0x8
.LNpcSchedule_080F8420:
	.4byte .LNpcSchedule_080F865C
	.incbin "baserom.gba", 0xF8424, 0x8
.LNpcSchedule_080F842C:
	.incbin "baserom.gba", 0xF842C, 0x10
.LNpcSchedule_080F843C:
	.incbin "baserom.gba", 0xF843C, 0x10
.LNpcSchedule_080F844C:
	.incbin "baserom.gba", 0xF844C, 0x18
.LNpcSchedule_080F8464:
	.incbin "baserom.gba", 0xF8464, 0x10
.LNpcSchedule_080F8474:
	.incbin "baserom.gba", 0xF8474, 0x18
.LNpcSchedule_080F848C:
	.incbin "baserom.gba", 0xF848C, 0x28
.LNpcSchedule_080F84B4:
	.incbin "baserom.gba", 0xF84B4, 0x58
.LNpcSchedule_080F850C:
	.incbin "baserom.gba", 0xF850C, 0x58
.LNpcSchedule_080F8564:
	.incbin "baserom.gba", 0xF8564, 0x28
.LNpcSchedule_080F858C:
	.incbin "baserom.gba", 0xF858C, 0x38
.LNpcSchedule_080F85C4:
	.incbin "baserom.gba", 0xF85C4, 0x28
.LNpcSchedule_080F85EC:
	.incbin "baserom.gba", 0xF85EC, 0x28
.LNpcSchedule_080F8614:
	.incbin "baserom.gba", 0xF8614, 0x38
.LNpcSchedule_080F864C:
	.incbin "baserom.gba", 0xF864C, 0x10
.LNpcSchedule_080F865C:
	.incbin "baserom.gba", 0xF865C, 0x1C

	.global gUnk_080F8678
gUnk_080F8678:
	.4byte SelectNpcSchedule_080F8678
	.incbin "baserom.gba", 0xF867C, 0x4
	.4byte .LNpcSchedule_080F8684
.LNpcSchedule_080F8684:
	.incbin "baserom.gba", 0xF8684, 0x4
	.4byte .LNpcSchedule_080F8698
	.4byte .LNpcSchedule_080F86A0
	.4byte .LNpcSchedule_080F86A8
	.4byte .LNpcSchedule_080F86B0
.LNpcSchedule_080F8698:
	.incbin "baserom.gba", 0xF8698, 0x4
	.4byte .LNpcSchedule_080F86B8
.LNpcSchedule_080F86A0:
	.incbin "baserom.gba", 0xF86A0, 0x4
	.4byte .LNpcSchedule_080F86D8
.LNpcSchedule_080F86A8:
	.incbin "baserom.gba", 0xF86A8, 0x4
	.4byte .LNpcSchedule_080F8730
.LNpcSchedule_080F86B0:
	.incbin "baserom.gba", 0xF86B0, 0x4
	.4byte .LNpcSchedule_080F8770
.LNpcSchedule_080F86B8:
	.incbin "baserom.gba", 0xF86B8, 0x4
	.4byte .LNpcSchedule_080F8790
	.incbin "baserom.gba", 0xF86C0, 0x4
	.4byte .LNpcSchedule_080F8808
	.incbin "baserom.gba", 0xF86C8, 0x4
	.4byte .LNpcSchedule_080F8778
	.incbin "baserom.gba", 0xF86D0, 0x4
	.4byte .LNpcSchedule_080F8784
.LNpcSchedule_080F86D8:
	.incbin "baserom.gba", 0xF86D8, 0x4
	.4byte .LNpcSchedule_080F8790
	.incbin "baserom.gba", 0xF86E0, 0x4
	.4byte .LNpcSchedule_080F87A8
	.incbin "baserom.gba", 0xF86E8, 0x4
	.4byte .LNpcSchedule_080F879C
	.incbin "baserom.gba", 0xF86F0, 0x4
	.4byte .LNpcSchedule_080F87B4
	.incbin "baserom.gba", 0xF86F8, 0x4
	.4byte .LNpcSchedule_080F87C0
	.incbin "baserom.gba", 0xF8700, 0x4
	.4byte .LNpcSchedule_080F87CC
	.incbin "baserom.gba", 0xF8708, 0x4
	.4byte .LNpcSchedule_080F87D8
	.incbin "baserom.gba", 0xF8710, 0x4
	.4byte .LNpcSchedule_080F87E4
	.incbin "baserom.gba", 0xF8718, 0x4
	.4byte .LNpcSchedule_080F87F0
	.incbin "baserom.gba", 0xF8720, 0x4
	.4byte .LNpcSchedule_080F8778
	.incbin "baserom.gba", 0xF8728, 0x4
	.4byte .LNpcSchedule_080F8784
.LNpcSchedule_080F8730:
	.incbin "baserom.gba", 0xF8730, 0x4
	.4byte .LNpcSchedule_080F8790
	.incbin "baserom.gba", 0xF8738, 0x4
	.4byte .LNpcSchedule_080F87A8
	.incbin "baserom.gba", 0xF8740, 0x4
	.4byte .LNpcSchedule_080F879C
	.incbin "baserom.gba", 0xF8748, 0x4
	.4byte .LNpcSchedule_080F87B4
	.incbin "baserom.gba", 0xF8750, 0x4
	.4byte .LNpcSchedule_080F87C0
	.incbin "baserom.gba", 0xF8758, 0x4
	.4byte .LNpcSchedule_080F87FC
	.incbin "baserom.gba", 0xF8760, 0x4
	.4byte .LNpcSchedule_080F8778
	.incbin "baserom.gba", 0xF8768, 0x4
	.4byte .LNpcSchedule_080F8784
.LNpcSchedule_080F8770:
	.incbin "baserom.gba", 0xF8770, 0x4
	.4byte .LNpcSchedule_080F8778
.LNpcSchedule_080F8778:
	.incbin "baserom.gba", 0xF8778, 0xC
.LNpcSchedule_080F8784:
	.4byte .LNpcSchedule_080F8814
	.incbin "baserom.gba", 0xF8788, 0x8
.LNpcSchedule_080F8790:
	.4byte .LNpcSchedule_080F8824
	.incbin "baserom.gba", 0xF8794, 0x8
.LNpcSchedule_080F879C:
	.4byte .LNpcSchedule_080F8834
	.incbin "baserom.gba", 0xF87A0, 0x8
.LNpcSchedule_080F87A8:
	.4byte .LNpcSchedule_080F885C
	.incbin "baserom.gba", 0xF87AC, 0x8
.LNpcSchedule_080F87B4:
	.incbin "baserom.gba", 0xF87B4, 0xC
.LNpcSchedule_080F87C0:
	.4byte .LNpcSchedule_080F888C
	.incbin "baserom.gba", 0xF87C4, 0x8
.LNpcSchedule_080F87CC:
	.4byte .LNpcSchedule_080F88B4
	.incbin "baserom.gba", 0xF87D0, 0x8
.LNpcSchedule_080F87D8:
	.4byte .LNpcSchedule_080F88FC
	.incbin "baserom.gba", 0xF87DC, 0x8
.LNpcSchedule_080F87E4:
	.4byte .LNpcSchedule_080F890C
	.incbin "baserom.gba", 0xF87E8, 0x8
.LNpcSchedule_080F87F0:
	.4byte .LNpcSchedule_080F8954
	.incbin "baserom.gba", 0xF87F4, 0x8
.LNpcSchedule_080F87FC:
	.4byte .LNpcSchedule_080F897C
	.incbin "baserom.gba", 0xF8800, 0x8
.LNpcSchedule_080F8808:
	.4byte .LNpcSchedule_080F89B4
	.incbin "baserom.gba", 0xF880C, 0x8
.LNpcSchedule_080F8814:
	.incbin "baserom.gba", 0xF8814, 0x10
.LNpcSchedule_080F8824:
	.incbin "baserom.gba", 0xF8824, 0x10
.LNpcSchedule_080F8834:
	.incbin "baserom.gba", 0xF8834, 0x28
.LNpcSchedule_080F885C:
	.incbin "baserom.gba", 0xF885C, 0x30
.LNpcSchedule_080F888C:
	.incbin "baserom.gba", 0xF888C, 0x28
.LNpcSchedule_080F88B4:
	.incbin "baserom.gba", 0xF88B4, 0x48
.LNpcSchedule_080F88FC:
	.incbin "baserom.gba", 0xF88FC, 0x10
.LNpcSchedule_080F890C:
	.incbin "baserom.gba", 0xF890C, 0x48
.LNpcSchedule_080F8954:
	.incbin "baserom.gba", 0xF8954, 0x28
.LNpcSchedule_080F897C:
	.incbin "baserom.gba", 0xF897C, 0x38
.LNpcSchedule_080F89B4:
	.incbin "baserom.gba", 0xF89B4, 0x20

	.global gUnk_080F89D4 @ script table
gUnk_080F89D4:
	.include "build/assets/table.inc"
