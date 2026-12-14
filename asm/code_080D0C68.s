    .INCLUDE "asm/macro.inc"
    .SYNTAX UNIFIED
    .include "build/assets/vietnamese-mode.inc"

.section .text.g5_after_080D0CD4, "ax"

    @ Vietnamese-mode Font_DecodeGlyph is now C++ in src/g5_font.cc (#else branch);
    @ the original assembly hook was removed.

.section .text.g5_after_080D0D28, "ax"
	.section .text.g5_after_080D0EBC, "ax"
	.thumb

    .global func_080D0EC0
func_080D0EC0:
	push {lr}
	movs r0, #0
	pop {r1}
	bx r1

    .global __divsi3
__divsi3:
	cmp r1, #0
	beq func_080D0EC0
	svc #6
	bx lr

    .global __modsi3
__modsi3:
	cmp r1, #0
	beq func_080D0EC0
	svc #6
	adds r0, r1, #0
	bx lr

	non_word_aligned_thumb_func_start __udivsi3
__udivsi3: @ 0x080D0EDA
	adds r3, r0, #0
	orrs r3, r1
	bpl __divsi3
	cmp r1, #0
	beq func_080D0EC0
	movs r3, #1
	movs r2, #0
	push {r4}
	cmp r0, r1
	blo .L080D0F48
	movs r4, #1
	lsls r4, r4, #0x1c
.L080D0EF2:
	cmp r1, r4
	bhs .L080D0F00
	cmp r1, r0
	bhs .L080D0F00
	lsls r1, r1, #4
	lsls r3, r3, #4
	b .L080D0EF2
.L080D0F00:
	lsls r4, r4, #3
.L080D0F02:
	cmp r1, r4
	bhs .L080D0F10
	cmp r1, r0
	bhs .L080D0F10
	lsls r1, r1, #1
	lsls r3, r3, #1
	b .L080D0F02
.L080D0F10:
	cmp r0, r1
	blo .L080D0F18
	subs r0, r0, r1
	orrs r2, r3
.L080D0F18:
	lsrs r4, r1, #1
	cmp r0, r4
	blo .L080D0F24
	subs r0, r0, r4
	lsrs r4, r3, #1
	orrs r2, r4
.L080D0F24:
	lsrs r4, r1, #2
	cmp r0, r4
	blo .L080D0F30
	subs r0, r0, r4
	lsrs r4, r3, #2
	orrs r2, r4
.L080D0F30:
	lsrs r4, r1, #3
	cmp r0, r4
	blo .L080D0F3C
	subs r0, r0, r4
	lsrs r4, r3, #3
	orrs r2, r4
.L080D0F3C:
	cmp r0, #0
	beq .L080D0F48
	lsrs r3, r3, #4
	beq .L080D0F48
	lsrs r1, r1, #4
	b .L080D0F10
.L080D0F48:
	adds r0, r2, #0
	pop {r4}
	bx lr

	non_word_aligned_thumb_func_start __umodsi3
__umodsi3: @ 0x080D0F4E
	adds r3, r0, #0
	orrs r3, r1
	bpl __modsi3
	cmp r1, #0
	beq func_080D0EC0
	movs r3, #1
	cmp r0, r1
	bhs sub_080D0F60
	bx lr

	thumb_func_start sub_080D0F60
sub_080D0F60: @ 0x080D0F60
	push {r4}
	movs r4, #1
	lsls r4, r4, #0x1c
.L080D0F66:
	cmp r1, r4
	bhs .L080D0F74
	cmp r1, r0
	bhs .L080D0F74
	lsls r1, r1, #4
	lsls r3, r3, #4
	b .L080D0F66
.L080D0F74:
	lsls r4, r4, #3
.L080D0F76:
	cmp r1, r4
	bhs .L080D0F84
	cmp r1, r0
	bhs .L080D0F84
	lsls r1, r1, #1
	lsls r3, r3, #1
	b .L080D0F76
.L080D0F84:
	movs r2, #0
	cmp r0, r1
	blo .L080D0F8C
	subs r0, r0, r1
.L080D0F8C:
	lsrs r4, r1, #1
	cmp r0, r4
	blo .L080D0F9E
	subs r0, r0, r4
	mov ip, r3
	movs r4, #1
	rors r3, r4
	orrs r2, r3
	mov r3, ip
.L080D0F9E:
	lsrs r4, r1, #2
	cmp r0, r4
	blo .L080D0FB0
	subs r0, r0, r4
	mov ip, r3
	movs r4, #2
	rors r3, r4
	orrs r2, r3
	mov r3, ip
.L080D0FB0:
	lsrs r4, r1, #3
	cmp r0, r4
	blo .L080D0FC2
	subs r0, r0, r4
	mov ip, r3
	movs r4, #3
	rors r3, r4
	orrs r2, r3
	mov r3, ip
.L080D0FC2:
	mov ip, r3
	cmp r0, #0
	beq .L080D0FD0
	lsrs r3, r3, #4
	beq .L080D0FD0
	lsrs r1, r1, #4
	b .L080D0F84
.L080D0FD0:
	movs r4, #0xe
	lsls r4, r4, #0x1c
	ands r2, r4
	bne sub_080D0FDC
	pop {r4}
	bx lr

	thumb_func_start sub_080D0FDC
sub_080D0FDC: @ 0x080D0FDC
	mov r3, ip
	movs r4, #3
	rors r3, r4
	tst r2, r3
	beq .L080D0FEA
	lsrs r4, r1, #3
	adds r0, r0, r4
.L080D0FEA:
	mov r3, ip
	movs r4, #2
	rors r3, r4
	tst r2, r3
	beq .L080D0FF8
	lsrs r4, r1, #2
	adds r0, r0, r4
.L080D0FF8:
	mov r3, ip
	movs r4, #1
	rors r3, r4
	tst r2, r3
	beq .L080D1006
	lsrs r4, r1, #1
	adds r0, r0, r4
.L080D1006:
	pop {r4}
	bx lr
	.align 2, 0
