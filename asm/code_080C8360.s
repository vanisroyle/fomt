    .INCLUDE "asm/macro.inc"
    .SYNTAX UNIFIED


.section .text.g5_after_080C9020, "ax"

	thumb_func_start func_080C96C4
func_080C96C4: @ 0x080C96C4
	push {r4, r5, r6, r7, lr}
	mov r7, sl
	mov r6, sb
	mov r5, r8
	push {r5, r6, r7}
	sub sp, #0xf8
	mov sl, r0
	movs r0, #1
	str r0, [sp, #0xb8]
	mov r0, sl
	bl HardwareContext_GetOamBuffer
	adds r5, r0, #0
	movs r0, #0xd5
	lsls r0, r0, #2
	add r0, sl
	ldr r1, [r0, #4]
	bl TileHandle_GetTileIndex
	adds r4, r0, #0
	movs r0, #0xd7
	lsls r0, r0, #2
	add r0, sl
	ldr r1, [r0, #4]
	bl ResourceHandle_GetIndex
	str r0, [sp]
	movs r0, #0
	str r0, [sp, #4]
	ldr r1, [sp, #0xb8]
	str r1, [sp, #8]
	str r0, [sp, #0xc]
	add r6, sp, #0x68
	adds r0, r6, #0
	movs r1, #0x10
	movs r2, #4
	adds r3, r4, #0
	bl InitializeMessageSpriteAttributes
	ldrb r2, [r5]
	cmp r2, #0x7f
	bhi .L080C972A
	lsls r0, r2, #3
	adds r0, #4
	adds r0, r5, r0
	ldr r1, [sp, #0x68]
	str r1, [r0]
	ldrh r1, [r6, #4]
	strh r1, [r0, #4]
	adds r0, r2, #1
	strb r0, [r5]
.L080C972A:
	movs r2, #0xd2
	lsls r2, r2, #2
	add r2, sl
	mov r8, r2
	mov r0, r8
	bl GetMessageWindowPhase
	movs r1, #0xd3
	lsls r1, r1, #2
	add r1, sl
	str r0, [r1]
	mov r0, sl
	bl HardwareContext_GetState
	mov sb, r0
	mov r0, sl
	bl HardwareContext_GetOamBuffer
	adds r6, r0, #0
	mov r0, sl
	bl HardwareContext_GetDisplayRegisters
	adds r5, r0, #0
	mov r0, sl
	bl HardwareContext_GetFrameTasks
	adds r4, r0, #0
	mov r0, sl
	bl HardwareContext_GetVBlankTasks
	mov r1, sl
	adds r1, #0x18
	str r4, [sp]
	str r0, [sp, #4]
	str r1, [sp, #8]
	mov r0, r8
	mov r1, sb
	adds r2, r6, #0
	adds r3, r5, #0
	bl UpdateMessageWindow
	movs r1, #0xd4
	lsls r1, r1, #2
	add r1, sl
	str r0, [r1]
	movs r3, #0
	str r3, [sp, #0xb8]
	cmp r0, #3
	bne .L080C979A
	ldr r0, .L080C98A4 @ =0x00000684
	add r0, sl
	ldrb r0, [r0, #8]
	cmp r0, #0
	bne .L080C979A
	movs r4, #1
	str r4, [sp, #0xb8]
.L080C979A:
	mov r5, sl
	ldr r0, [r5, #0x20]
	cmp r0, #0
	bne .L080C97A4
	b .L080C9CD8
.L080C97A4:
	movs r4, #0
	str r0, [sp, #0xbc]
	movs r7, #0xc
	ldrsh r0, [r5, r7]
	adds r2, r0, #0
	subs r2, #8
	mov r0, sp
	adds r0, #0x28
	str r0, [sp, #0xdc]
	ldr r1, [sp, #0xbc]
	cmp r4, r1
	bhs .L080C97DA
	movs r3, #0x24
	ldrsh r0, [r5, r3]
	cmp r0, r2
	bge .L080C97DA
	mov r1, sl
	adds r1, #0x24
.L080C97C8:
	adds r1, #0x10
	adds r4, #1
	ldr r5, [sp, #0xbc]
	cmp r4, r5
	bhs .L080C97DA
	movs r7, #0
	ldrsh r0, [r1, r7]
	cmp r0, r2
	blt .L080C97C8
.L080C97DA:
	movs r0, #0
	str r0, [sp, #0xd0]
	str r0, [sp, #0x14]
	movs r0, #0x18
	bl malloc
	cmp r0, #0
	bne .L080C97F0
	movs r0, #0x18
	bl func_080D3BC0
.L080C97F0:
	str r0, [sp, #0x14]
	ldr r1, [sp, #0xd0]
	str r1, [sp, #0x18]
	str r1, [sp, #0x1c]
	strb r1, [r0]
	ldr r3, [sp, #0xd0]
	str r3, [r0, #4]
	ldr r0, [sp, #0x14]
	str r0, [r0, #8]
	ldr r0, [sp, #0x14]
	str r0, [r0, #0xc]
	movs r5, #0
	str r5, [sp, #0xd4]
	str r5, [sp, #0x2c]
	movs r0, #0x18
	bl malloc
	cmp r0, #0
	bne .L080C981C
	movs r0, #0x18
	bl func_080D3BC0
.L080C981C:
	str r0, [sp, #0x2c]
	ldr r7, [sp, #0xd4]
	ldr r1, [sp, #0xdc]
	str r7, [r1, #8]
	str r7, [sp, #0x34]
	strb r7, [r0]
	ldr r3, [sp, #0xd4]
	str r3, [r0, #4]
	ldr r0, [sp, #0x2c]
	str r0, [r0, #8]
	ldr r0, [sp, #0x2c]
	str r0, [r0, #0xc]
	mov r5, sl
	movs r7, #0xc
	ldrsh r0, [r5, r7]
	adds r0, #0x68
	str r0, [sp, #0xc0]
	ldr r0, [sp, #0xbc]
	cmp r4, r0
	blo .L080C9846
	b .L080C9C82
.L080C9846:
	mov r1, sl
	adds r1, #0x20
	lsls r2, r4, #4
	adds r0, r2, #4
	adds r0, r1, r0
	movs r3, #0
	ldrsh r0, [r0, r3]
	str r1, [sp, #0xe0]
	str r2, [sp, #0xec]
	ldr r5, [sp, #0xc0]
	cmp r0, r5
	ble .L080C9860
	b .L080C9C82
.L080C9860:
	mov r7, sp
	adds r7, #0x20
	str r7, [sp, #0xcc]
	mov r0, sp
	adds r0, #0x24
	str r0, [sp, #0xd8]
	mov r1, sp
	adds r1, #0x7c
	str r1, [sp, #0xe8]
.L080C9872:
	ldr r0, [sp, #0xec]
	adds r0, #4
	ldr r2, [sp, #0xe0]
	adds r0, r2, r0
	str r0, [sp, #0xc4]
	ldr r0, [r0, #8]
	str r0, [sp, #0x70]
	ldr r3, [sp, #0x14]
	ldr r1, [r3, #4]
	adds r4, #1
	str r4, [sp, #0xe4]
	adds r5, r3, #0
	cmp r1, #0
	beq .L080C98AE
	adds r4, r0, #0
.L080C9890:
	movs r2, #0
	ldr r0, [r1, #0x10]
	cmp r0, r4
	bhs .L080C989A
	movs r2, #1
.L080C989A:
	cmp r2, #0
	bne .L080C98A8
	adds r3, r1, #0
	ldr r1, [r3, #8]
	b .L080C98AA
	.align 2, 0
.L080C98A4: .4byte 0x00000684
.L080C98A8:
	ldr r1, [r1, #0xc]
.L080C98AA:
	cmp r1, #0
	bne .L080C9890
.L080C98AE:
	ldr r4, [sp, #0xcc]
	str r3, [r4]
	movs r2, #0
	str r5, [sp, #0x24]
	movs r1, #0
	ldr r0, [sp, #0x20]
	cmp r0, r5
	bne .L080C98C0
	movs r1, #1
.L080C98C0:
	cmp r1, #0
	bne .L080C98CC
	ldr r1, [sp, #0x70]
	ldr r0, [r0, #0x10]
	cmp r1, r0
	bhs .L080C98D4
.L080C98CC:
	ldr r5, [sp, #0xd0]
	cmp r5, #8
	bgt .L080C98D4
	movs r2, #1
.L080C98D4:
	cmp r2, #0
	bne .L080C98DA
	b .L080C9A2E
.L080C98DA:
	ldr r0, [sp, #0x20]
	str r0, [sp, #0x3c]
	add r1, sp, #0x48
	ldr r0, [sp, #0x70]
	str r0, [sp, #0x48]
	ldr r7, [sp, #0xd0]
	str r7, [sp, #0x4c]
	adds r0, r1, #0
	movs r2, #8
	bl memcpy
	ldr r0, [sp, #0x48]
	str r0, [sp, #0x40]
	ldr r0, [sp, #0x4c]
	str r0, [sp, #0x44]
	ldr r0, [sp, #0x3c]
	str r0, [sp, #0x50]
	add r0, sp, #0x38
	add r1, sp, #0x10
	add r2, sp, #0x50
	add r3, sp, #0x40
	bl func_080E5664
	add r4, sp, #0x38
	lsls r0, r7, #3
	add r0, sl
	movs r1, #0xe9
	lsls r1, r1, #2
	adds r0, r0, r1
	ldr r1, [r0, #4]
	bl TileHandle_GetTileIndex
	str r0, [sp, #0xc8]
	mov r0, sl
	bl HardwareContext_GetDmaQueue
	adds r6, r0, #0
	ldr r1, [sp, #0x70]
	ldr r3, [sp, #0xc8]
	lsls r2, r3, #5
	ldr r5, .L080C9958 @ =0x06010000
	adds r2, r2, r5
	adds r0, r4, #0
	movs r3, #0x80
	bl DmaCommand_InitializeCopy
	mov sb, r4
	ldr r1, [r6, #4]
	ldr r0, [r6, #0xc]
	cmp r1, r0
	beq .L080C995C
	cmp r1, #0
	beq .L080C9950
	adds r0, r1, #0
	mov r1, sb
	ldm r1!, {r2, r3, r7}
	stm r0!, {r2, r3, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080C9950:
	ldr r0, [r6, #4]
	adds r0, #0x10
	str r0, [r6, #4]
	b .L080C9A26
	.align 2, 0
.L080C9958: .4byte 0x06010000
.L080C995C:
	str r1, [sp, #0xf0]
	movs r0, #1
	str r0, [sp, #0x78]
	ldr r1, [r6]
	ldr r4, [sp, #0xf0]
	subs r0, r4, r1
	asrs r4, r0, #4
	str r4, [sp, #0x74]
	add r2, sp, #0x78
	add r0, sp, #0x74
	cmp r4, #1
	bhs .L080C9976
	adds r0, r2, #0
.L080C9976:
	ldr r0, [r0]
	adds r0, r4, r0
	cmp r0, #0
	beq .L080C9996
	lsls r4, r0, #4
	adds r0, r4, #0
	bl malloc
	mov r8, r4
	cmp r0, #0
	bne .L080C9992
	mov r0, r8
	bl func_080D3BC0
.L080C9992:
	ldr r1, [r6]
	b .L080C999A
.L080C9996:
	movs r0, #0
	mov r8, r0
.L080C999A:
	adds r5, r0, #0
	str r5, [sp, #0xf4]
	adds r2, r1, #0
	adds r3, r5, #0
	ldr r5, [sp, #0xf0]
	cmp r2, r5
	beq .L080C99C2
.L080C99A8:
	cmp r3, #0
	beq .L080C99B8
	adds r0, r3, #0
	adds r1, r2, #0
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080C99B8:
	adds r2, #0x10
	adds r3, #0x10
	ldr r7, [sp, #0xf0]
	cmp r2, r7
	bne .L080C99A8
.L080C99C2:
	adds r5, r3, #0
	ldr r0, [sp, #0x78]
	cmp r0, #1
	bne .L080C99DE
	cmp r5, #0
	beq .L080C99DA
	adds r0, r5, #0
	mov r1, sb
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080C99DA:
	adds r5, #0x10
	b .L080C9A00
.L080C99DE:
	adds r3, r0, #0
	adds r2, r5, #0
	cmp r3, #0
	beq .L080C99FE
.L080C99E6:
	cmp r2, #0
	beq .L080C99F6
	adds r0, r2, #0
	mov r1, sb
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080C99F6:
	subs r3, #1
	adds r2, #0x10
	cmp r3, #0
	bne .L080C99E6
.L080C99FE:
	adds r5, r2, #0
.L080C9A00:
	ldr r2, [r6, #4]
	ldr r1, [r6]
	adds r0, r1, #0
	cmp r1, r2
	beq .L080C9A10
.L080C9A0A:
	adds r0, #0x10
	cmp r0, r2
	bne .L080C9A0A
.L080C9A10:
	cmp r1, #0
	beq .L080C9A1A
	adds r0, r1, #0
	bl free
.L080C9A1A:
	ldr r0, [sp, #0xf4]
	add r0, r8
	ldr r7, [sp, #0xf4]
	str r7, [r6]
	str r5, [r6, #4]
	str r0, [r6, #0xc]
.L080C9A26:
	ldr r0, [sp, #0xd0]
	adds r0, #1
	str r0, [sp, #0xd0]
	b .L080C9A44
.L080C9A2E:
	ldr r0, [sp, #0x20]
	ldr r0, [r0, #0x14]
	lsls r0, r0, #3
	add r0, sl
	movs r1, #0xe9
	lsls r1, r1, #2
	adds r0, r0, r1
	ldr r1, [r0, #4]
	bl TileHandle_GetTileIndex
	str r0, [sp, #0xc8]
.L080C9A44:
	ldr r2, [sp, #0xc4]
	ldr r0, [r2, #0xc]
	str r0, [sp, #0x7c]
	ldr r6, [sp, #0xd8]
	ldr r3, [sp, #0x2c]
	ldr r1, [r3, #4]
	adds r5, r3, #0
	cmp r1, #0
	beq .L080C9A74
	ldr r7, [sp, #0xe8]
	ldr r4, [r7]
.L080C9A5A:
	movs r2, #0
	ldr r0, [r1, #0x10]
	cmp r0, r4
	bhs .L080C9A64
	movs r2, #1
.L080C9A64:
	cmp r2, #0
	bne .L080C9A6E
	adds r3, r1, #0
	ldr r1, [r3, #8]
	b .L080C9A70
.L080C9A6E:
	ldr r1, [r1, #0xc]
.L080C9A70:
	cmp r1, #0
	bne .L080C9A5A
.L080C9A74:
	str r3, [r6]
	movs r2, #0
	str r5, [sp, #0x38]
	movs r1, #0
	ldr r0, [sp, #0x24]
	cmp r0, r5
	bne .L080C9A84
	movs r1, #1
.L080C9A84:
	cmp r1, #0
	bne .L080C9A90
	ldr r1, [sp, #0x7c]
	ldr r0, [r0, #0x10]
	cmp r1, r0
	bhs .L080C9A98
.L080C9A90:
	ldr r0, [sp, #0xd4]
	cmp r0, #8
	bgt .L080C9A98
	movs r2, #1
.L080C9A98:
	cmp r2, #0
	bne .L080C9A9E
	b .L080C9BF2
.L080C9A9E:
	ldr r0, [sp, #0x24]
	str r0, [sp, #0x40]
	add r1, sp, #0x4c
	ldr r0, [sp, #0x7c]
	str r0, [sp, #0x4c]
	ldr r2, [sp, #0xd4]
	str r2, [sp, #0x50]
	adds r0, r1, #0
	movs r2, #8
	bl memcpy
	ldr r0, [sp, #0x4c]
	str r0, [sp, #0x44]
	ldr r0, [sp, #0x50]
	str r0, [sp, #0x48]
	ldr r0, [sp, #0x40]
	str r0, [sp, #0x54]
	add r0, sp, #0x3c
	add r1, sp, #0x28
	add r2, sp, #0x54
	add r3, sp, #0x44
	bl func_080E5664
	add r4, sp, #0x3c
	ldr r3, [sp, #0xd4]
	lsls r0, r3, #3
	add r0, sl
	movs r5, #0xfb
	lsls r5, r5, #2
	adds r0, r0, r5
	ldr r1, [r0, #4]
	bl ResourceHandle_GetIndex
	mov sb, r0
	mov r0, sl
	bl HardwareContext_GetDmaQueue
	adds r6, r0, #0
	ldr r1, [sp, #0x7c]
	mov r7, sb
	lsls r2, r7, #5
	ldr r0, .L080C9B1C @ =0x05000200
	adds r2, r2, r0
	adds r0, r4, #0
	movs r3, #0x20
	bl DmaCommand_InitializeCopy
	ldr r1, [r6, #4]
	ldr r0, [r6, #0xc]
	cmp r1, r0
	beq .L080C9B20
	cmp r1, #0
	beq .L080C9B14
	adds r0, r1, #0
	add r1, sp, #0x3c
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080C9B14:
	ldr r0, [r6, #4]
	adds r0, #0x10
	str r0, [r6, #4]
	b .L080C9BEA
	.align 2, 0
.L080C9B1C: .4byte 0x05000200
.L080C9B20:
	str r1, [sp, #0xf0]
	movs r0, #1
	str r0, [sp, #0x84]
	ldr r1, [r6]
	ldr r5, [sp, #0xf0]
	subs r0, r5, r1
	asrs r4, r0, #4
	str r4, [sp, #0x80]
	add r2, sp, #0x84
	add r0, sp, #0x80
	cmp r4, #1
	bhs .L080C9B3A
	adds r0, r2, #0
.L080C9B3A:
	ldr r0, [r0]
	adds r0, r4, r0
	cmp r0, #0
	beq .L080C9B5A
	lsls r4, r0, #4
	adds r0, r4, #0
	bl malloc
	mov r8, r4
	cmp r0, #0
	bne .L080C9B56
	mov r0, r8
	bl func_080D3BC0
.L080C9B56:
	ldr r1, [r6]
	b .L080C9B5E
.L080C9B5A:
	movs r0, #0
	mov r8, r0
.L080C9B5E:
	adds r5, r0, #0
	str r5, [sp, #0xf4]
	adds r2, r1, #0
	adds r3, r5, #0
	ldr r7, [sp, #0xf0]
	cmp r2, r7
	beq .L080C9B86
.L080C9B6C:
	cmp r3, #0
	beq .L080C9B7C
	adds r0, r3, #0
	adds r1, r2, #0
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080C9B7C:
	adds r2, #0x10
	adds r3, #0x10
	ldr r0, [sp, #0xf0]
	cmp r2, r0
	bne .L080C9B6C
.L080C9B86:
	adds r5, r3, #0
	ldr r0, [sp, #0x84]
	cmp r0, #1
	bne .L080C9BA2
	cmp r5, #0
	beq .L080C9B9E
	adds r0, r5, #0
	add r1, sp, #0x3c
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080C9B9E:
	adds r5, #0x10
	b .L080C9BC4
.L080C9BA2:
	adds r3, r0, #0
	adds r2, r5, #0
	cmp r3, #0
	beq .L080C9BC2
.L080C9BAA:
	cmp r2, #0
	beq .L080C9BBA
	adds r0, r2, #0
	add r1, sp, #0x3c
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080C9BBA:
	subs r3, #1
	adds r2, #0x10
	cmp r3, #0
	bne .L080C9BAA
.L080C9BC2:
	adds r5, r2, #0
.L080C9BC4:
	ldr r2, [r6, #4]
	ldr r1, [r6]
	adds r0, r1, #0
	cmp r1, r2
	beq .L080C9BD4
.L080C9BCE:
	adds r0, #0x10
	cmp r0, r2
	bne .L080C9BCE
.L080C9BD4:
	cmp r1, #0
	beq .L080C9BDE
	adds r0, r1, #0
	bl free
.L080C9BDE:
	ldr r0, [sp, #0xf4]
	add r0, r8
	ldr r7, [sp, #0xf4]
	str r7, [r6]
	str r5, [r6, #4]
	str r0, [r6, #0xc]
.L080C9BEA:
	ldr r0, [sp, #0xd4]
	adds r0, #1
	str r0, [sp, #0xd4]
	b .L080C9C08
.L080C9BF2:
	ldr r0, [sp, #0x24]
	ldr r0, [r0, #0x14]
	lsls r0, r0, #3
	add r0, sl
	movs r1, #0xfb
	lsls r1, r1, #2
	adds r0, r0, r1
	ldr r1, [r0, #4]
	bl ResourceHandle_GetIndex
	mov sb, r0
.L080C9C08:
	ldr r2, [sp, #0xc8]
	cmp r2, #0
	blt .L080C9C64
	mov r3, sb
	cmp r3, #0
	blt .L080C9C64
	mov r0, sl
	bl HardwareContext_GetOamBuffer
	adds r5, r0, #0
	ldr r1, [sp, #0xec]
	adds r1, #4
	ldr r4, [sp, #0xe0]
	adds r1, r4, r1
	movs r7, #0
	ldrsh r2, [r1, r7]
	mov r3, sl
	movs r4, #0xc
	ldrsh r0, [r3, r4]
	subs r2, r2, r0
	ldr r1, [r1, #4]
	mov r7, sb
	str r7, [sp]
	movs r0, #2
	str r0, [sp, #4]
	movs r0, #1
	str r0, [sp, #8]
	movs r0, #0
	str r0, [sp, #0xc]
	add r4, sp, #0x88
	adds r0, r4, #0
	ldr r3, [sp, #0xc8]
	bl InitializeMessageSpriteAttributes
	ldrb r2, [r5]
	cmp r2, #0x7f
	bhi .L080C9C64
	lsls r1, r2, #3
	adds r1, #4
	adds r1, r5, r1
	ldr r0, [sp, #0x88]
	str r0, [r1]
	ldrh r0, [r4, #4]
	strh r0, [r1, #4]
	adds r0, r2, #1
	strb r0, [r5]
.L080C9C64:
	ldr r4, [sp, #0xe4]
	ldr r0, [sp, #0xbc]
	cmp r4, r0
	bhs .L080C9C82
	lsls r0, r4, #4
	adds r1, r0, #4
	ldr r2, [sp, #0xe0]
	adds r1, r2, r1
	movs r3, #0
	ldrsh r1, [r1, r3]
	str r0, [sp, #0xec]
	ldr r5, [sp, #0xc0]
	cmp r1, r5
	bgt .L080C9C82
	b .L080C9872
.L080C9C82:
	ldr r0, [sp, #0x30]
	cmp r0, #0
	beq .L080C9CA4
	ldr r0, [sp, #0x2c]
	ldr r1, [r0, #4]
	ldr r0, [sp, #0xdc]
	bl func_080E54C4
	ldr r0, [sp, #0x2c]
	str r0, [r0, #8]
	ldr r0, [sp, #0x2c]
	movs r1, #0
	str r1, [r0, #4]
	ldr r0, [sp, #0x2c]
	str r0, [r0, #0xc]
	ldr r7, [sp, #0xdc]
	str r1, [r7, #8]
.L080C9CA4:
	ldr r0, [sp, #0x2c]
	cmp r0, #0
	beq .L080C9CAE
	bl free
.L080C9CAE:
	ldr r0, [sp, #0x18]
	cmp r0, #0
	beq .L080C9CCE
	ldr r0, [sp, #0x14]
	ldr r1, [r0, #4]
	add r0, sp, #0x10
	bl func_080E54C4
	ldr r0, [sp, #0x14]
	str r0, [r0, #8]
	ldr r0, [sp, #0x14]
	movs r1, #0
	str r1, [r0, #4]
	ldr r0, [sp, #0x14]
	str r0, [r0, #0xc]
	str r1, [sp, #0x18]
.L080C9CCE:
	ldr r0, [sp, #0x14]
	cmp r0, #0
	beq .L080C9CD8
	bl free
.L080C9CD8:
	add r1, sp, #0x10
	movs r2, #0
	movs r0, #0
	strh r0, [r1]
	strh r0, [r1, #2]
	strh r0, [r1, #4]
	strh r0, [r1, #6]
	strh r0, [r1, #8]
	str r0, [sp, #0x1c]
	strb r2, [r1, #0x10]
	strb r2, [r1, #0x11]
	str r0, [sp, #0x24]
	strb r2, [r1, #0x18]
	mov r0, sl
	movs r3, #0xc
	ldrsh r1, [r0, r3]
	ldr r0, [r0, #0x1c]
	movs r4, #0xe
	ldrsh r0, [r0, r4]
	subs r0, #0xa0
	cmp r1, r0
	blt .L080C9D0E
	movs r0, #0xba
	lsls r0, r0, #3
	add r0, sl
	strb r2, [r0]
	b .L080C9D18
.L080C9D0E:
	movs r1, #0xba
	lsls r1, r1, #3
	add r1, sl
	movs r0, #1
	strb r0, [r1]
.L080C9D18:
	mov r5, sl
	movs r7, #0xc
	ldrsh r1, [r5, r7]
	cmp r1, #0
	bne .L080C9D2C
	movs r0, #0xb3
	lsls r0, r0, #3
	add r0, sl
	strb r1, [r0]
	b .L080C9D36
.L080C9D2C:
	movs r1, #0xb3
	lsls r1, r1, #3
	add r1, sl
	movs r0, #1
	strb r0, [r1]
.L080C9D36:
	ldr r3, .L080C9D88 @ =0x00000684
	add r3, sl
	ldrb r1, [r3, #8]
	cmp r1, #0
	beq .L080C9D9C
	movs r0, #0xc1
	lsls r0, r0, #3
	add r0, sl
	movs r1, #1
	strb r1, [r0]
	movs r0, #0xc8
	lsls r0, r0, #3
	add r0, sl
	strb r1, [r0]
	ldr r0, [r3, #0x10]
	adds r0, #2
	lsls r0, r0, #3
	ldr r1, .L080C9D8C @ =0x000005D4
	add r1, sl
	strh r0, [r1]
	movs r2, #0xc9
	lsls r2, r2, #3
	add r2, sl
	ldr r0, [r2]
	subs r0, #8
	ldr r1, .L080C9D90 @ =0x000005D6
	add r1, sl
	strh r0, [r1]
	ldr r0, [r3, #0x10]
	adds r0, #2
	lsls r0, r0, #3
	ldr r1, .L080C9D94 @ =0x0000060C
	add r1, sl
	strh r0, [r1]
	ldr r0, [r2]
	adds r0, #8
	ldr r1, .L080C9D98 @ =0x0000060E
	add r1, sl
	strh r0, [r1]
	b .L080C9DAC
	.align 2, 0
.L080C9D88: .4byte 0x00000684
.L080C9D8C: .4byte 0x000005D4
.L080C9D90: .4byte 0x000005D6
.L080C9D94: .4byte 0x0000060C
.L080C9D98: .4byte 0x0000060E
.L080C9D9C:
	movs r0, #0xc1
	lsls r0, r0, #3
	add r0, sl
	strb r1, [r0]
	movs r0, #0xc8
	lsls r0, r0, #3
	add r0, sl
	strb r1, [r0]
.L080C9DAC:
	ldr r0, .L080C9EAC @ =0x0000067C
	add r0, sl
	ldrb r0, [r0]
	cmp r0, #0
	bne .L080C9DB8
	b .L080C9F80
.L080C9DB8:
	ldr r0, [sp, #0xb8]
	cmp r0, #0
	beq .L080C9DC6
	ldr r0, .L080C9EB0 @ =0x0000064C
	add r0, sl
	bl func_0805E8F0
.L080C9DC6:
	add r6, sp, #0x2c
	ldr r0, .L080C9EB0 @ =0x0000064C
	add r0, sl
	ldr r1, [r0]
	ldr r3, [r1]
	ldrh r2, [r0, #0xc]
	movs r0, #0xca
	lsls r0, r0, #3
	add r0, sl
	lsls r2, r2, #2
	ldr r0, [r0]
	adds r0, r0, r2
	ldrh r2, [r0]
	adds r0, r6, #0
	ldr r3, [r3, #0x10]
	bl _call_via_r3
	add r1, sp, #0x10
	movs r0, #0xcc
	lsls r0, r0, #3
	add r0, sl
	ldm r0!, {r2, r3, r4}
	stm r1!, {r2, r3, r4}
	ldm r0!, {r2, r5, r7}
	stm r1!, {r2, r5, r7}
	ldr r0, [r0]
	str r0, [r1]
	add r1, sp, #0x10
	ldr r0, .L080C9EB4 @ =0x00000644
	add r0, sl
	ldrh r0, [r0]
	strh r0, [r1]
	movs r0, #0xc9
	lsls r0, r0, #3
	add r0, sl
	ldr r1, [r0]
	add r0, sp, #0x10
	strh r1, [r0, #2]
	movs r4, #1
	movs r3, #1
	mov sb, r3
	mov r5, sb
	strh r5, [r0, #8]
	movs r0, #0xdb
	lsls r0, r0, #2
	add r0, sl
	ldr r1, [r0, #4]
	bl ResourceHandle_GetIndex
	add r1, sp, #0x10
	strh r0, [r1, #4]
	movs r5, #0xd9
	lsls r5, r5, #2
	add r5, sl
	ldr r1, [r5, #4]
	adds r0, r5, #0
	bl TileHandle_GetTileIndex
	add r1, sp, #0x10
	strh r0, [r1, #6]
	adds r0, r1, #0
	strb r4, [r0, #0x18]
	mov r0, sl
	bl HardwareContext_GetOamBuffer
	ldr r1, [sp, #0x2c]
	movs r2, #0
	cmp r1, #0
	beq .L080C9E52
	ldrh r2, [r6, #4]
.L080C9E52:
	add r3, sp, #0x10
	bl func_0805E99C
	mov r0, sl
	bl HardwareContext_GetDmaQueue
	adds r4, r0, #0
	ldr r7, [sp, #0x34]
	ldr r1, [r5, #4]
	adds r0, r5, #0
	bl TileHandle_GetTileIndex
	adds r2, r0, #0
	add r1, sp, #0x34
	ldr r0, [sp, #0x34]
	movs r3, #0
	cmp r0, #0
	beq .L080C9E78
	ldrh r3, [r1, #4]
.L080C9E78:
	adds r6, r4, #0
	lsls r2, r2, #5
	ldr r0, .L080C9EB8 @ =0x06010000
	adds r2, r2, r0
	add r0, sp, #0x58
	adds r1, r7, #0
	bl DmaCommand_InitializeCopy
	add r1, sp, #0x58
	mov r8, r1
	ldr r1, [r6, #4]
	ldr r0, [r6, #0xc]
	cmp r1, r0
	beq .L080C9EBC
	cmp r1, #0
	beq .L080C9EA4
	adds r0, r1, #0
	mov r1, r8
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080C9EA4:
	ldr r0, [r6, #4]
	adds r0, #0x10
	str r0, [r6, #4]
	b .L080C9F80
	.align 2, 0
.L080C9EAC: .4byte 0x0000067C
.L080C9EB0: .4byte 0x0000064C
.L080C9EB4: .4byte 0x00000644
.L080C9EB8: .4byte 0x06010000
.L080C9EBC:
	str r1, [sp, #0xf0]
	add r1, sp, #0x94
	mov r5, sb
	str r5, [r1]
	ldr r0, [r6]
	ldr r7, [sp, #0xf0]
	subs r0, r7, r0
	asrs r4, r0, #4
	add r0, sp, #0x90
	str r4, [r0]
	ldr r2, [r1]
	cmp r4, r2
	bhs .L080C9ED8
	adds r0, r1, #0
.L080C9ED8:
	ldr r0, [r0]
	adds r0, r4, r0
	cmp r0, #0
	beq .L080C9EF6
	lsls r4, r0, #4
	adds r0, r4, #0
	bl malloc
	mov sb, r4
	cmp r0, #0
	bne .L080C9EFA
	mov r0, sb
	bl func_080D3BC0
	b .L080C9EFA
.L080C9EF6:
	movs r0, #0
	mov sb, r0
.L080C9EFA:
	adds r5, r0, #0
	str r5, [sp, #0xf4]
	ldr r2, [r6]
	adds r3, r5, #0
	b .L080C9F18
.L080C9F04:
	cmp r3, #0
	beq .L080C9F14
	adds r0, r3, #0
	adds r1, r2, #0
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080C9F14:
	adds r2, #0x10
	adds r3, #0x10
.L080C9F18:
	ldr r0, [sp, #0xf0]
	cmp r2, r0
	bne .L080C9F04
	adds r5, r3, #0
	ldr r1, [sp, #0x94]
	cmp r1, #1
	bne .L080C9F3A
	cmp r5, #0
	beq .L080C9F36
	adds r0, r5, #0
	mov r1, r8
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080C9F36:
	adds r5, #0x10
	b .L080C9F5C
.L080C9F3A:
	adds r3, r1, #0
	adds r2, r5, #0
	cmp r3, #0
	beq .L080C9F5A
.L080C9F42:
	cmp r2, #0
	beq .L080C9F52
	adds r0, r2, #0
	mov r1, r8
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080C9F52:
	subs r3, #1
	adds r2, #0x10
	cmp r3, #0
	bne .L080C9F42
.L080C9F5A:
	adds r5, r2, #0
.L080C9F5C:
	ldr r2, [r6, #4]
	ldr r0, [r6]
	adds r1, r0, #0
	cmp r0, r2
	beq .L080C9F6C
.L080C9F66:
	adds r1, #0x10
	cmp r1, r2
	bne .L080C9F66
.L080C9F6C:
	cmp r0, #0
	beq .L080C9F74
	bl free
.L080C9F74:
	ldr r0, [sp, #0xf4]
	add r0, sb
	ldr r7, [sp, #0xf4]
	str r7, [r6]
	str r5, [r6, #4]
	str r0, [r6, #0xc]
.L080C9F80:
	movs r0, #0xb3
	lsls r0, r0, #3
	add r0, sl
	ldrb r0, [r0]
	cmp r0, #0
	bne .L080C9F8E
	b .L080CA158
.L080C9F8E:
	ldr r0, [sp, #0xb8]
	cmp r0, #0
	beq .L080C9F9E
	movs r0, #0xad
	lsls r0, r0, #3
	add r0, sl
	bl func_0805E8F0
.L080C9F9E:
	add r6, sp, #0x2c
	movs r0, #0xad
	lsls r0, r0, #3
	add r0, sl
	ldr r1, [r0]
	ldr r3, [r1]
	ldrh r2, [r0, #0xc]
	ldr r0, .L080CA080 @ =0x0000056C
	add r0, sl
	lsls r2, r2, #2
	ldr r0, [r0]
	adds r0, r0, r2
	ldrh r2, [r0]
	adds r0, r6, #0
	ldr r3, [r3, #0x10]
	bl _call_via_r3
	add r1, sp, #0x10
	ldr r0, .L080CA084 @ =0x0000057C
	add r0, sl
	ldm r0!, {r2, r3, r4}
	stm r1!, {r2, r3, r4}
	ldm r0!, {r2, r5, r7}
	stm r1!, {r2, r5, r7}
	ldr r0, [r0]
	str r0, [r1]
	add r1, sp, #0x10
	ldr r0, .L080CA088 @ =0x00000564
	add r0, sl
	ldrh r0, [r0]
	strh r0, [r1]
	ldr r0, .L080CA08C @ =0x00000566
	add r0, sl
	ldrh r0, [r0]
	strh r0, [r1, #2]
	adds r0, r1, #0
	movs r4, #1
	movs r3, #1
	mov sb, r3
	mov r5, sb
	strh r5, [r0, #8]
	movs r0, #0xe1
	lsls r0, r0, #2
	add r0, sl
	ldr r1, [r0, #4]
	bl ResourceHandle_GetIndex
	add r1, sp, #0x10
	strh r0, [r1, #4]
	movs r5, #0xdd
	lsls r5, r5, #2
	add r5, sl
	ldr r1, [r5, #4]
	adds r0, r5, #0
	bl TileHandle_GetTileIndex
	add r1, sp, #0x10
	strh r0, [r1, #6]
	adds r0, r1, #0
	strb r4, [r0, #0x18]
	mov r0, sl
	bl HardwareContext_GetOamBuffer
	ldr r1, [sp, #0x2c]
	movs r2, #0
	cmp r1, #0
	beq .L080CA026
	ldrh r2, [r6, #4]
.L080CA026:
	add r3, sp, #0x10
	bl func_0805E99C
	mov r0, sl
	bl HardwareContext_GetDmaQueue
	adds r4, r0, #0
	ldr r7, [sp, #0x34]
	ldr r1, [r5, #4]
	adds r0, r5, #0
	bl TileHandle_GetTileIndex
	adds r2, r0, #0
	add r1, sp, #0x34
	ldr r0, [sp, #0x34]
	movs r3, #0
	cmp r0, #0
	beq .L080CA04C
	ldrh r3, [r1, #4]
.L080CA04C:
	adds r6, r4, #0
	lsls r2, r2, #5
	ldr r0, .L080CA090 @ =0x06010000
	adds r2, r2, r0
	add r0, sp, #0x4c
	adds r1, r7, #0
	bl DmaCommand_InitializeCopy
	add r1, sp, #0x4c
	mov r8, r1
	ldr r1, [r6, #4]
	ldr r0, [r6, #0xc]
	cmp r1, r0
	beq .L080CA094
	cmp r1, #0
	beq .L080CA078
	adds r0, r1, #0
	mov r1, r8
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080CA078:
	ldr r0, [r6, #4]
	adds r0, #0x10
	str r0, [r6, #4]
	b .L080CA158
	.align 2, 0
.L080CA080: .4byte 0x0000056C
.L080CA084: .4byte 0x0000057C
.L080CA088: .4byte 0x00000564
.L080CA08C: .4byte 0x00000566
.L080CA090: .4byte 0x06010000
.L080CA094:
	str r1, [sp, #0xf0]
	add r1, sp, #0x9c
	mov r5, sb
	str r5, [r1]
	ldr r0, [r6]
	ldr r7, [sp, #0xf0]
	subs r0, r7, r0
	asrs r4, r0, #4
	add r0, sp, #0x98
	str r4, [r0]
	ldr r2, [r1]
	cmp r4, r2
	bhs .L080CA0B0
	adds r0, r1, #0
.L080CA0B0:
	ldr r0, [r0]
	adds r0, r4, r0
	cmp r0, #0
	beq .L080CA0CE
	lsls r4, r0, #4
	adds r0, r4, #0
	bl malloc
	mov sb, r4
	cmp r0, #0
	bne .L080CA0D2
	mov r0, sb
	bl func_080D3BC0
	b .L080CA0D2
.L080CA0CE:
	movs r0, #0
	mov sb, r0
.L080CA0D2:
	adds r5, r0, #0
	str r5, [sp, #0xf4]
	ldr r2, [r6]
	adds r3, r5, #0
	b .L080CA0F0
.L080CA0DC:
	cmp r3, #0
	beq .L080CA0EC
	adds r0, r3, #0
	adds r1, r2, #0
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA0EC:
	adds r2, #0x10
	adds r3, #0x10
.L080CA0F0:
	ldr r0, [sp, #0xf0]
	cmp r2, r0
	bne .L080CA0DC
	adds r5, r3, #0
	ldr r1, [sp, #0x9c]
	cmp r1, #1
	bne .L080CA112
	cmp r5, #0
	beq .L080CA10E
	adds r0, r5, #0
	mov r1, r8
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080CA10E:
	adds r5, #0x10
	b .L080CA134
.L080CA112:
	adds r3, r1, #0
	adds r2, r5, #0
	cmp r3, #0
	beq .L080CA132
.L080CA11A:
	cmp r2, #0
	beq .L080CA12A
	adds r0, r2, #0
	mov r1, r8
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA12A:
	subs r3, #1
	adds r2, #0x10
	cmp r3, #0
	bne .L080CA11A
.L080CA132:
	adds r5, r2, #0
.L080CA134:
	ldr r2, [r6, #4]
	ldr r0, [r6]
	adds r1, r0, #0
	cmp r0, r2
	beq .L080CA144
.L080CA13E:
	adds r1, #0x10
	cmp r1, r2
	bne .L080CA13E
.L080CA144:
	cmp r0, #0
	beq .L080CA14C
	bl free
.L080CA14C:
	ldr r0, [sp, #0xf4]
	add r0, sb
	ldr r7, [sp, #0xf4]
	str r7, [r6]
	str r5, [r6, #4]
	str r0, [r6, #0xc]
.L080CA158:
	movs r0, #0xba
	lsls r0, r0, #3
	add r0, sl
	ldrb r0, [r0]
	cmp r0, #0
	bne .L080CA166
	b .L080CA330
.L080CA166:
	ldr r0, [sp, #0xb8]
	cmp r0, #0
	beq .L080CA176
	movs r0, #0xb4
	lsls r0, r0, #3
	add r0, sl
	bl func_0805E8F0
.L080CA176:
	add r6, sp, #0x2c
	movs r0, #0xb4
	lsls r0, r0, #3
	add r0, sl
	ldr r1, [r0]
	ldr r3, [r1]
	ldrh r2, [r0, #0xc]
	ldr r0, .L080CA258 @ =0x000005A4
	add r0, sl
	lsls r2, r2, #2
	ldr r0, [r0]
	adds r0, r0, r2
	ldrh r2, [r0]
	adds r0, r6, #0
	ldr r3, [r3, #0x10]
	bl _call_via_r3
	add r1, sp, #0x10
	ldr r0, .L080CA25C @ =0x000005B4
	add r0, sl
	ldm r0!, {r2, r3, r4}
	stm r1!, {r2, r3, r4}
	ldm r0!, {r2, r5, r7}
	stm r1!, {r2, r5, r7}
	ldr r0, [r0]
	str r0, [r1]
	add r1, sp, #0x10
	ldr r0, .L080CA260 @ =0x0000059C
	add r0, sl
	ldrh r0, [r0]
	strh r0, [r1]
	ldr r0, .L080CA264 @ =0x0000059E
	add r0, sl
	ldrh r0, [r0]
	strh r0, [r1, #2]
	adds r0, r1, #0
	movs r4, #1
	movs r3, #1
	mov sb, r3
	mov r5, sb
	strh r5, [r0, #8]
	movs r0, #0xe1
	lsls r0, r0, #2
	add r0, sl
	ldr r1, [r0, #4]
	bl ResourceHandle_GetIndex
	add r1, sp, #0x10
	strh r0, [r1, #4]
	movs r5, #0xdf
	lsls r5, r5, #2
	add r5, sl
	ldr r1, [r5, #4]
	adds r0, r5, #0
	bl TileHandle_GetTileIndex
	add r1, sp, #0x10
	strh r0, [r1, #6]
	adds r0, r1, #0
	strb r4, [r0, #0x18]
	mov r0, sl
	bl HardwareContext_GetOamBuffer
	ldr r1, [sp, #0x2c]
	movs r2, #0
	cmp r1, #0
	beq .L080CA1FE
	ldrh r2, [r6, #4]
.L080CA1FE:
	add r3, sp, #0x10
	bl func_0805E99C
	mov r0, sl
	bl HardwareContext_GetDmaQueue
	adds r4, r0, #0
	ldr r7, [sp, #0x34]
	ldr r1, [r5, #4]
	adds r0, r5, #0
	bl TileHandle_GetTileIndex
	adds r2, r0, #0
	add r1, sp, #0x34
	ldr r0, [sp, #0x34]
	movs r3, #0
	cmp r0, #0
	beq .L080CA224
	ldrh r3, [r1, #4]
.L080CA224:
	adds r6, r4, #0
	lsls r2, r2, #5
	ldr r0, .L080CA268 @ =0x06010000
	adds r2, r2, r0
	add r0, sp, #0x4c
	adds r1, r7, #0
	bl DmaCommand_InitializeCopy
	add r1, sp, #0x4c
	mov r8, r1
	ldr r1, [r6, #4]
	ldr r0, [r6, #0xc]
	cmp r1, r0
	beq .L080CA26C
	cmp r1, #0
	beq .L080CA250
	adds r0, r1, #0
	mov r1, r8
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080CA250:
	ldr r0, [r6, #4]
	adds r0, #0x10
	str r0, [r6, #4]
	b .L080CA330
	.align 2, 0
.L080CA258: .4byte 0x000005A4
.L080CA25C: .4byte 0x000005B4
.L080CA260: .4byte 0x0000059C
.L080CA264: .4byte 0x0000059E
.L080CA268: .4byte 0x06010000
.L080CA26C:
	str r1, [sp, #0xf0]
	add r1, sp, #0xa4
	mov r5, sb
	str r5, [r1]
	ldr r0, [r6]
	ldr r7, [sp, #0xf0]
	subs r0, r7, r0
	asrs r4, r0, #4
	add r0, sp, #0xa0
	str r4, [r0]
	ldr r2, [r1]
	cmp r4, r2
	bhs .L080CA288
	adds r0, r1, #0
.L080CA288:
	ldr r0, [r0]
	adds r0, r4, r0
	cmp r0, #0
	beq .L080CA2A6
	lsls r4, r0, #4
	adds r0, r4, #0
	bl malloc
	mov sb, r4
	cmp r0, #0
	bne .L080CA2AA
	mov r0, sb
	bl func_080D3BC0
	b .L080CA2AA
.L080CA2A6:
	movs r0, #0
	mov sb, r0
.L080CA2AA:
	adds r5, r0, #0
	str r5, [sp, #0xf4]
	ldr r2, [r6]
	adds r3, r5, #0
	b .L080CA2C8
.L080CA2B4:
	cmp r3, #0
	beq .L080CA2C4
	adds r0, r3, #0
	adds r1, r2, #0
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA2C4:
	adds r2, #0x10
	adds r3, #0x10
.L080CA2C8:
	ldr r0, [sp, #0xf0]
	cmp r2, r0
	bne .L080CA2B4
	adds r5, r3, #0
	ldr r1, [sp, #0xa4]
	cmp r1, #1
	bne .L080CA2EA
	cmp r5, #0
	beq .L080CA2E6
	adds r0, r5, #0
	mov r1, r8
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080CA2E6:
	adds r5, #0x10
	b .L080CA30C
.L080CA2EA:
	adds r3, r1, #0
	adds r2, r5, #0
	cmp r3, #0
	beq .L080CA30A
.L080CA2F2:
	cmp r2, #0
	beq .L080CA302
	adds r0, r2, #0
	mov r1, r8
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA302:
	subs r3, #1
	adds r2, #0x10
	cmp r3, #0
	bne .L080CA2F2
.L080CA30A:
	adds r5, r2, #0
.L080CA30C:
	ldr r2, [r6, #4]
	ldr r0, [r6]
	adds r1, r0, #0
	cmp r0, r2
	beq .L080CA31C
.L080CA316:
	adds r1, #0x10
	cmp r1, r2
	bne .L080CA316
.L080CA31C:
	cmp r0, #0
	beq .L080CA324
	bl free
.L080CA324:
	ldr r0, [sp, #0xf4]
	add r0, sb
	ldr r7, [sp, #0xf4]
	str r7, [r6]
	str r5, [r6, #4]
	str r0, [r6, #0xc]
.L080CA330:
	movs r0, #0xc8
	lsls r0, r0, #3
	add r0, sl
	ldrb r0, [r0]
	cmp r0, #0
	bne .L080CA33E
	b .L080CA508
.L080CA33E:
	movs r4, #0xc2
	lsls r4, r4, #3
	add r4, sl
	adds r0, r4, #0
	bl func_0805E8F0
	add r5, sp, #0x2c
	ldr r1, [r4]
	ldr r3, [r1]
	ldrh r2, [r4, #0xc]
	ldr r0, .L080CA42C @ =0x00000614
	add r0, sl
	lsls r2, r2, #2
	ldr r0, [r0]
	adds r0, r0, r2
	ldrh r2, [r0]
	adds r0, r5, #0
	ldr r3, [r3, #0x10]
	bl _call_via_r3
	add r1, sp, #0x10
	ldr r0, .L080CA430 @ =0x00000624
	add r0, sl
	ldm r0!, {r2, r3, r4}
	stm r1!, {r2, r3, r4}
	ldm r0!, {r2, r3, r7}
	stm r1!, {r2, r3, r7}
	ldr r0, [r0]
	str r0, [r1]
	add r1, sp, #0x10
	ldr r0, .L080CA434 @ =0x0000060C
	add r0, sl
	ldrh r0, [r0]
	movs r2, #0
	strh r0, [r1]
	ldr r0, .L080CA438 @ =0x0000060E
	add r0, sl
	ldrh r0, [r0]
	strh r0, [r1, #2]
	adds r0, r1, #0
	strh r2, [r0, #8]
	movs r0, #0xe7
	lsls r0, r0, #2
	add r0, sl
	ldr r1, [r0, #4]
	bl ResourceHandle_GetIndex
	add r1, sp, #0x10
	strh r0, [r1, #4]
	movs r4, #0xe5
	lsls r4, r4, #2
	add r4, sl
	ldr r1, [r4, #4]
	adds r0, r4, #0
	bl TileHandle_GetTileIndex
	add r1, sp, #0x10
	strh r0, [r1, #6]
	adds r0, r1, #0
	movs r7, #1
	mov sb, r7
	mov r1, sb
	strb r1, [r0, #0x18]
	mov r0, sl
	bl HardwareContext_GetOamBuffer
	adds r3, r0, #0
	ldr r0, [sp, #0x2c]
	adds r1, r0, #0
	movs r2, #0
	cmp r1, #0
	beq .L080CA3D0
	ldrh r2, [r5, #4]
.L080CA3D0:
	adds r0, r3, #0
	add r3, sp, #0x10
	bl func_0805E99C
	mov r0, sl
	bl HardwareContext_GetDmaQueue
	adds r5, r0, #0
	ldr r7, [sp, #0x34]
	ldr r1, [r4, #4]
	adds r0, r4, #0
	bl TileHandle_GetTileIndex
	adds r2, r0, #0
	add r1, sp, #0x34
	ldr r0, [sp, #0x34]
	movs r3, #0
	cmp r0, #0
	beq .L080CA3F8
	ldrh r3, [r1, #4]
.L080CA3F8:
	adds r6, r5, #0
	lsls r2, r2, #5
	ldr r4, .L080CA43C @ =0x06010000
	adds r2, r2, r4
	add r0, sp, #0x4c
	adds r1, r7, #0
	bl DmaCommand_InitializeCopy
	add r5, sp, #0x4c
	mov r8, r5
	ldr r1, [r6, #4]
	ldr r0, [r6, #0xc]
	cmp r1, r0
	beq .L080CA440
	cmp r1, #0
	beq .L080CA424
	adds r0, r1, #0
	mov r1, r8
	ldm r1!, {r2, r3, r7}
	stm r0!, {r2, r3, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA424:
	ldr r0, [r6, #4]
	adds r0, #0x10
	str r0, [r6, #4]
	b .L080CA508
	.align 2, 0
.L080CA42C: .4byte 0x00000614
.L080CA430: .4byte 0x00000624
.L080CA434: .4byte 0x0000060C
.L080CA438: .4byte 0x0000060E
.L080CA43C: .4byte 0x06010000
.L080CA440:
	str r1, [sp, #0xf0]
	add r1, sp, #0xac
	mov r4, sb
	str r4, [r1]
	ldr r0, [r6]
	ldr r5, [sp, #0xf0]
	subs r0, r5, r0
	asrs r4, r0, #4
	add r0, sp, #0xa8
	str r4, [r0]
	ldr r2, [r1]
	cmp r4, r2
	bhs .L080CA45C
	adds r0, r1, #0
.L080CA45C:
	ldr r0, [r0]
	adds r0, r4, r0
	cmp r0, #0
	beq .L080CA47A
	lsls r4, r0, #4
	adds r0, r4, #0
	bl malloc
	mov sb, r4
	cmp r0, #0
	bne .L080CA47E
	mov r0, sb
	bl func_080D3BC0
	b .L080CA47E
.L080CA47A:
	movs r0, #0
	mov sb, r0
.L080CA47E:
	adds r5, r0, #0
	str r5, [sp, #0xf4]
	ldr r2, [r6]
	adds r3, r5, #0
	ldr r7, [sp, #0xf0]
	cmp r2, r7
	beq .L080CA4A6
.L080CA48C:
	cmp r3, #0
	beq .L080CA49C
	adds r0, r3, #0
	adds r1, r2, #0
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA49C:
	adds r2, #0x10
	adds r3, #0x10
	ldr r0, [sp, #0xf0]
	cmp r2, r0
	bne .L080CA48C
.L080CA4A6:
	adds r5, r3, #0
	ldr r1, [sp, #0xac]
	cmp r1, #1
	bne .L080CA4C2
	cmp r5, #0
	beq .L080CA4BE
	adds r0, r5, #0
	mov r1, r8
	ldm r1!, {r2, r3, r4}
	stm r0!, {r2, r3, r4}
	ldr r1, [r1]
	str r1, [r0]
.L080CA4BE:
	adds r5, #0x10
	b .L080CA4E4
.L080CA4C2:
	adds r3, r1, #0
	adds r2, r5, #0
	cmp r3, #0
	beq .L080CA4E2
.L080CA4CA:
	cmp r2, #0
	beq .L080CA4DA
	adds r0, r2, #0
	mov r1, r8
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA4DA:
	subs r3, #1
	adds r2, #0x10
	cmp r3, #0
	bne .L080CA4CA
.L080CA4E2:
	adds r5, r2, #0
.L080CA4E4:
	ldr r2, [r6, #4]
	ldr r0, [r6]
	adds r1, r0, #0
	cmp r0, r2
	beq .L080CA4F4
.L080CA4EE:
	adds r1, #0x10
	cmp r1, r2
	bne .L080CA4EE
.L080CA4F4:
	cmp r0, #0
	beq .L080CA4FC
	bl free
.L080CA4FC:
	ldr r0, [sp, #0xf4]
	add r0, sb
	ldr r7, [sp, #0xf4]
	str r7, [r6]
	str r5, [r6, #4]
	str r0, [r6, #0xc]
.L080CA508:
	movs r0, #0xc1
	lsls r0, r0, #3
	add r0, sl
	ldrb r0, [r0]
	cmp r0, #0
	bne .L080CA516
	b .L080CA6E4
.L080CA516:
	movs r4, #0xbb
	lsls r4, r4, #3
	add r4, sl
	adds r0, r4, #0
	bl func_0805E8F0
	add r5, sp, #0x2c
	ldr r1, [r4]
	ldr r3, [r1]
	ldrh r2, [r4, #0xc]
	ldr r0, .L080CA604 @ =0x000005DC
	add r0, sl
	lsls r2, r2, #2
	ldr r0, [r0]
	adds r0, r0, r2
	ldrh r2, [r0]
	adds r0, r5, #0
	ldr r3, [r3, #0x10]
	bl _call_via_r3
	add r1, sp, #0x10
	ldr r0, .L080CA608 @ =0x000005EC
	add r0, sl
	ldm r0!, {r2, r3, r4}
	stm r1!, {r2, r3, r4}
	ldm r0!, {r2, r3, r7}
	stm r1!, {r2, r3, r7}
	ldr r0, [r0]
	str r0, [r1]
	add r1, sp, #0x10
	ldr r0, .L080CA60C @ =0x000005D4
	add r0, sl
	ldrh r0, [r0]
	movs r2, #0
	strh r0, [r1]
	ldr r0, .L080CA610 @ =0x000005D6
	add r0, sl
	ldrh r0, [r0]
	strh r0, [r1, #2]
	adds r0, r1, #0
	strh r2, [r0, #8]
	movs r0, #0xe7
	lsls r0, r0, #2
	add r0, sl
	ldr r1, [r0, #4]
	bl ResourceHandle_GetIndex
	add r1, sp, #0x10
	strh r0, [r1, #4]
	movs r4, #0xe3
	lsls r4, r4, #2
	add r4, sl
	ldr r1, [r4, #4]
	adds r0, r4, #0
	bl TileHandle_GetTileIndex
	add r1, sp, #0x10
	strh r0, [r1, #6]
	adds r0, r1, #0
	movs r7, #1
	mov sb, r7
	mov r1, sb
	strb r1, [r0, #0x18]
	mov r0, sl
	bl HardwareContext_GetOamBuffer
	adds r3, r0, #0
	ldr r0, [sp, #0x2c]
	adds r1, r0, #0
	movs r2, #0
	cmp r1, #0
	beq .L080CA5A8
	ldrh r2, [r5, #4]
.L080CA5A8:
	adds r0, r3, #0
	add r3, sp, #0x10
	bl func_0805E99C
	mov r0, sl
	bl HardwareContext_GetDmaQueue
	adds r5, r0, #0
	ldr r7, [sp, #0x34]
	ldr r1, [r4, #4]
	adds r0, r4, #0
	bl TileHandle_GetTileIndex
	adds r2, r0, #0
	add r1, sp, #0x34
	ldr r0, [sp, #0x34]
	movs r3, #0
	cmp r0, #0
	beq .L080CA5D0
	ldrh r3, [r1, #4]
.L080CA5D0:
	adds r6, r5, #0
	lsls r2, r2, #5
	ldr r4, .L080CA614 @ =0x06010000
	adds r2, r2, r4
	add r0, sp, #0x4c
	adds r1, r7, #0
	bl DmaCommand_InitializeCopy
	add r5, sp, #0x4c
	mov r8, r5
	ldr r1, [r6, #4]
	ldr r0, [r6, #0xc]
	cmp r1, r0
	beq .L080CA618
	cmp r1, #0
	beq .L080CA5FC
	adds r0, r1, #0
	mov r1, r8
	ldm r1!, {r2, r3, r7}
	stm r0!, {r2, r3, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA5FC:
	ldr r0, [r6, #4]
	adds r0, #0x10
	str r0, [r6, #4]
	b .L080CA6E4
	.align 2, 0
.L080CA604: .4byte 0x000005DC
.L080CA608: .4byte 0x000005EC
.L080CA60C: .4byte 0x000005D4
.L080CA610: .4byte 0x000005D6
.L080CA614: .4byte 0x06010000
.L080CA618:
	str r1, [sp, #0xf0]
	add r1, sp, #0xb4
	mov r4, sb
	str r4, [r1]
	ldr r0, [r6]
	ldr r5, [sp, #0xf0]
	subs r0, r5, r0
	asrs r4, r0, #4
	add r0, sp, #0xb0
	str r4, [r0]
	ldr r2, [r1]
	mov sl, r1
	cmp r4, r2
	bhs .L080CA636
	mov r0, sl
.L080CA636:
	ldr r0, [r0]
	adds r0, r4, r0
	cmp r0, #0
	beq .L080CA654
	lsls r4, r0, #4
	adds r0, r4, #0
	bl malloc
	mov sb, r4
	cmp r0, #0
	bne .L080CA658
	mov r0, sb
	bl func_080D3BC0
	b .L080CA658
.L080CA654:
	movs r0, #0
	mov sb, r0
.L080CA658:
	adds r5, r0, #0
	str r5, [sp, #0xf4]
	ldr r2, [r6]
	adds r3, r5, #0
	ldr r7, [sp, #0xf0]
	cmp r2, r7
	beq .L080CA680
.L080CA666:
	cmp r3, #0
	beq .L080CA676
	adds r0, r3, #0
	adds r1, r2, #0
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA676:
	adds r2, #0x10
	adds r3, #0x10
	ldr r0, [sp, #0xf0]
	cmp r2, r0
	bne .L080CA666
.L080CA680:
	adds r5, r3, #0
	mov r2, sl
	ldr r1, [r2]
	cmp r1, #1
	bne .L080CA69E
	cmp r5, #0
	beq .L080CA69A
	adds r0, r5, #0
	mov r1, r8
	ldm r1!, {r3, r4, r7}
	stm r0!, {r3, r4, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA69A:
	adds r5, #0x10
	b .L080CA6C0
.L080CA69E:
	adds r3, r1, #0
	adds r2, r5, #0
	cmp r3, #0
	beq .L080CA6BE
.L080CA6A6:
	cmp r2, #0
	beq .L080CA6B6
	adds r0, r2, #0
	mov r1, r8
	ldm r1!, {r4, r5, r7}
	stm r0!, {r4, r5, r7}
	ldr r1, [r1]
	str r1, [r0]
.L080CA6B6:
	subs r3, #1
	adds r2, #0x10
	cmp r3, #0
	bne .L080CA6A6
.L080CA6BE:
	adds r5, r2, #0
.L080CA6C0:
	ldr r2, [r6, #4]
	ldr r0, [r6]
	adds r1, r0, #0
	cmp r0, r2
	beq .L080CA6D0
.L080CA6CA:
	adds r1, #0x10
	cmp r1, r2
	bne .L080CA6CA
.L080CA6D0:
	cmp r0, #0
	beq .L080CA6D8
	bl free
.L080CA6D8:
	ldr r0, [sp, #0xf4]
	add r0, sb
	ldr r1, [sp, #0xf4]
	str r1, [r6]
	str r5, [r6, #4]
	str r0, [r6, #0xc]
.L080CA6E4:
	add sp, #0xf8
	pop {r3, r4, r5}
	mov r8, r3
	mov sb, r4
	mov sl, r5
	pop {r4, r5, r6, r7}
	pop {r0}
	bx r0

.section .text.g5_after_080CA6F4, "ax"

.section .text.g5_CAC3C, "ax"

.section .text.g5_CAC7C, "ax"


.section .text.g5_CAD18, "ax"



.section .text.g5_after_080CADF0, "ax"

.section .text.g5_after_080CAE60, "ax"

.section .text.g5_after_080CAF6C, "ax"



.section .text.g5_080CC15C, "ax"

.section .text.g5_080CC728, "ax"

.section .text.g5_after_080CCD48, "ax"

.L080CD43C:
	.byte 0xF0, 0xB5, 0x47, 0x46
	.byte 0x80, 0xB4, 0x84, 0xB0, 0x04, 0x1C, 0x0D, 0x1C, 0xA0, 0x21, 0x89, 0x00, 0x60, 0x18, 0x29, 0x1C
	.byte 0xFD, 0xF7, 0x5E, 0xFC, 0x1B, 0x48, 0x01, 0x68, 0x08, 0x1C, 0x0F, 0x30, 0x00, 0x06, 0x00, 0x0E
	.byte 0x19, 0x4A, 0x11, 0x40, 0x01, 0x43, 0x03, 0x91, 0x03, 0xAE, 0x71, 0x78, 0x89, 0x01, 0x30, 0x1C
	.byte 0x00, 0x78, 0x40, 0x00, 0x15, 0x4A, 0x80, 0x18, 0x09, 0x18, 0x01, 0x20, 0x00, 0x90, 0x00, 0x20
	.byte 0x80, 0x46, 0x01, 0x90, 0x20, 0x27, 0x02, 0x97, 0x20, 0x1C, 0x54, 0x22, 0x02, 0x23, 0xFD, 0xF7
	.byte 0xE7, 0xFC, 0x01, 0x2D, 0x0F, 0xD9, 0x72, 0x78, 0x92, 0x01, 0x03, 0xA8, 0x00, 0x78, 0x40, 0x00
	.byte 0x0B, 0x49, 0x40, 0x18, 0x12, 0x18, 0x40, 0x46, 0x00, 0x90, 0x01, 0x97, 0x20, 0x1C, 0x29, 0x1C
	.byte 0x20, 0x23, 0xFD, 0xF7, 0x1B, 0xFD, 0x04, 0xB0, 0x08, 0xBC, 0x98, 0x46, 0xF0, 0xBC, 0x01, 0xBC
	.byte 0x00, 0x47, 0x00, 0x00, 0x5C, 0x78, 0x11, 0x08, 0x00, 0xFF, 0xFF, 0xFF, 0x80, 0xF0, 0x00, 0x06
	.byte 0x82, 0xF0, 0x00, 0x06

.section .text.g5_080CD578, "ax"


.section .text.g5_after_080CD578, "ax"

.section .text.g5_after_080CD950, "ax"



.section .text.g5_after_080CDA44, "ax"

.section .text.g5_after_080CDB08, "ax"






.section .text.g5_after_080CDDAC, "ax"

.section .text.g5_080CE19C, "ax"

.section .text.g5_after_080CE19C, "ax"

.section .text.g5_after_080CE294, "ax"


.section .text.g5_after_080CE3DC, "ax"

.section .text.g5_after_080CE480, "ax"


.section .text.g5_after_080CEB80, "ax"


.section .text.g5_after_080CECD0, "ax"



.section .text.g5_after_080CFB28, "ax"


.section .text.g5_after_080CFB5C, "ax"



.section .text.g5_after_080CFEA8, "ax"
