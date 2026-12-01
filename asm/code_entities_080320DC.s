    .INCLUDE "asm/macro.inc"
    .SYNTAX UNIFIED

    .section .text.npc_side.0803242C, "ax", %progbits

    .section .text.npc_side.080324BC, "ax", %progbits

    .section .text.npc_side.0803260C, "ax", %progbits

    .section .text.npc_side.08032690, "ax", %progbits


    .section .text.npc_side.08032934, "ax", %progbits

    .section .text.npc_side.0803295C, "ax", %progbits

    .section .text.npc_side.080329DC, "ax", %progbits

    .section .text.npc_side.08032A58, "ax", %progbits

    .section .text.npc_side.08032A64, "ax", %progbits

    .section .text.npc_side.08032AB4, "ax", %progbits
    .section .text.npc_side.08032B44, "ax", %progbits

    .section .text.npc_side.08032B5C, "ax", %progbits

    .section .text.npc_side.08032B68, "ax", %progbits

    .section .text.npc_side.08032B88, "ax", %progbits

    .section .text.npc_side.080330F4, "ax", %progbits

    thumb_func_start func_080330F4
func_080330F4: @ 0x080330F4
    push {r4, r5, r6, r7, lr}
    mov r7, sl
    mov r6, sb
    mov r5, r8
    push {r5, r6, r7}
    sub sp, #0x6c
    str r0, [sp, #0x44]
    adds r5, r1, #0
    adds r7, r2, #0
    adds r4, r3, #0
    ldr r3, [sp, #0x8c]
    add r2, sp, #0xc
    ldrb r1, [r2]
    movs r6, #0x10
    rsbs r6, r6, #0
    adds r0, r6, #0
    ands r0, r1
    strb r0, [r2]
    ldrb r1, [r4, #1]
    lsrs r1, r1, #2
    ldrh r0, [r4, #2]
    ldr r2, .L08033150 @ =0x000003FF
    ands r0, r2
    lsls r0, r0, #6
    orrs r0, r1
    lsls r0, r0, #0x10
    asrs r0, r0, #0x10
    str r0, [sp, #0x48]
    ldrb r1, [r4, #3]
    lsrs r1, r1, #2
    ldrh r0, [r4, #4]
    ands r0, r2
    lsls r0, r0, #6
    orrs r0, r1
    lsls r0, r0, #0x10
    asrs r0, r0, #0x10
    mov sl, r0
    cmp r3, #1
    bne .L08033144
    b .L08033286
.L08033144:
    cmp r3, #1
    bgt .L08033154
    cmp r3, #0
    beq .L0803315C
    b .L0803356A
    .align 2, 0
.L08033150: .4byte 0x000003FF
.L08033154:
    cmp r3, #2
    bne .L0803315A
    b .L0803333C
.L0803315A:
    b .L0803356A
.L0803315C:
    movs r0, #0
    str r0, [sp, #0x4c]
    mov sb, r0
    ldr r1, .L080331F4 @ =0x000009C8
    adds r1, r5, r1
    str r1, [sp, #0x50]
    mov r2, sp
    adds r2, #0x20
    str r2, [sp, #0x54]
.L0803316E:
    movs r7, #0
    mov r3, sb
    lsls r3, r3, #1
    str r3, [sp, #0x64]
    mov r4, sb
    adds r4, #1
    str r4, [sp, #0x60]
    ldr r6, [sp, #0x48]
    rsbs r0, r6, #0
    movs r1, #0x8c
    lsls r1, r1, #1
    adds r6, r0, r1
.L08033186:
    ldr r0, [sp, #0x64]
    adds r0, #0x17
    lsls r0, r0, #3
    mov r2, sl
    subs r0, r0, r2
    adds r1, r6, #0
    muls r1, r6, r1
    adds r3, r0, #0
    muls r3, r0, r3
    adds r0, r3, #0
    adds r1, r1, r0
    mov r8, r1
    add r0, sp, #0xc
    ldrb r0, [r0]
    lsls r0, r0, #0x1c
    cmp r0, #0
    beq .L080331AE
    ldr r4, [sp, #0x4c]
    cmp r8, r4
    bhs .L08033272
.L080331AE:
    movs r0, #0x2b
    mov r1, sb
    muls r1, r0, r1
    adds r0, r1, #0
    adds r0, r7, r0
    lsls r0, r0, #2
    ldr r2, [sp, #0x50]
    adds r0, r2, r0
    ldr r1, [r0]
    lsls r0, r1, #0x14
    lsrs r0, r0, #0x1c
    cmp r0, #5
    bne .L080331EE
    str r1, [sp, #0x1c]
    add r0, sp, #0x14
    add r1, sp, #0x1c
    bl method_0800A4A4__9FieldPlot
    add r5, sp, #0x14
    adds r0, r5, #0
    bl IsEmpty__C12RucksackItem
    lsls r0, r0, #0x18
    cmp r0, #0
    bne .L080331EE
    adds r0, r5, #0
    bl GetKind__C12RucksackItem
    cmp r0, #0
    beq .L080331F8
    cmp r0, #1
    beq .L08033220
.L080331EE:
    movs r1, #0
    b .L0803323E
    .align 2, 0
.L080331F4: .4byte 0x000009C8
.L080331F8:
    add r0, sp, #0x18
    adds r1, r5, #0
    bl GetFood__C12RucksackItem
    add r0, sp, #0x18
    ldrb r1, [r0]
    adds r0, #1
    ldrb r0, [r0]
    lsls r0, r0, #8
    orrs r0, r1
    mov r1, sp
    adds r1, #0x1a
    ldrb r1, [r1]
    lsls r1, r1, #0x10
    orrs r1, r0
    ldr r0, [sp, #0x54]
    bl __7ProductG4Food
    ldr r0, [sp, #0x54]
    b .L08033234
.L08033220:
    mov r4, sp
    adds r4, #0x21
    adds r0, r5, #0
    bl GetArticle__C12RucksackItem
    adds r1, r0, #0
    adds r0, r4, #0
    bl __7ProductG7Article
    adds r0, r4, #0
.L08033234:
    bl GetPrice__C7Product
    rsbs r1, r0, #0
    orrs r1, r0
    lsrs r1, r1, #0x1f
.L0803323E:
    cmp r1, #0
    beq .L08033272
    add r4, sp, #0x14
    ldrb r1, [r4]
    movs r0, #0x10
    rsbs r0, r0, #0
    ands r0, r1
    movs r1, #2
    orrs r0, r1
    strb r0, [r4]
    strb r7, [r4, #1]
    mov r3, sb
    strb r3, [r4, #2]
    ldr r0, [sp, #0x90]
    adds r1, r4, #0
    bl HasNpcEventSlot
    lsls r0, r0, #0x18
    cmp r0, #0
    bne .L08033272
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r2, r4}
    stm r1!, {r2, r4}
    mov r3, r8
    str r3, [sp, #0x4c]
.L08033272:
    adds r6, #0x10
    adds r7, #1
    cmp r7, #0x2a
    bls .L08033186
    ldr r4, [sp, #0x60]
    mov sb, r4
    cmp r4, #0x18
    bhi .L08033284
    b .L0803316E
.L08033284:
    b .L0803356A
.L08033286:
    movs r0, #0
    str r0, [sp, #0x58]
    movs r7, #0
    ldr r1, .L08033338 @ =0x000009C8
    adds r1, r1, r5
    mov sb, r1
.L08033292:
    movs r6, #0
    adds r2, r7, #1
    mov r8, r2
    ldr r3, [sp, #0x48]
    rsbs r0, r3, #0
    movs r4, #0x8c
    lsls r4, r4, #1
    adds r5, r0, r4
.L080332A2:
    movs r0, #0x2b
    muls r0, r7, r0
    adds r0, r6, r0
    lsls r0, r0, #2
    add r0, sb
    ldr r1, [r0]
    lsls r0, r1, #0x14
    lsrs r2, r0, #0x1c
    movs r3, #0
    lsls r0, r1, #0x1e
    lsrs r0, r0, #0x1e
    cmp r0, #1
    bne .L080332CE
    subs r0, r2, #1
    cmp r0, #3
    bhi .L080332CE
    lsls r0, r1, #0x18
    lsrs r0, r0, #0x1a
    movs r1, #0x14
    eors r0, r1
    rsbs r0, r0, #0
    lsrs r3, r0, #0x1f
.L080332CE:
    cmp r3, #0
    beq .L08033328
    lsls r0, r7, #4
    adds r0, #0xb8
    mov r1, sl
    subs r0, r0, r1
    adds r1, r5, #0
    muls r1, r5, r1
    adds r2, r0, #0
    muls r2, r0, r2
    adds r0, r2, #0
    adds r1, r1, r0
    adds r2, r1, #0
    add r0, sp, #0xc
    ldrb r0, [r0]
    lsls r0, r0, #0x1c
    cmp r0, #0
    beq .L080332F8
    ldr r3, [sp, #0x58]
    cmp r1, r3
    bhs .L08033328
.L080332F8:
    add r4, sp, #0x14
    ldrb r1, [r4]
    movs r0, #0x10
    rsbs r0, r0, #0
    ands r0, r1
    movs r1, #1
    orrs r0, r1
    strb r0, [r4]
    strb r6, [r4, #1]
    strb r7, [r4, #2]
    ldr r0, [sp, #0x90]
    adds r1, r4, #0
    str r2, [sp, #0x68]
    bl HasNpcEventSlot
    lsls r0, r0, #0x18
    ldr r2, [sp, #0x68]
    cmp r0, #0
    bne .L08033328
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r3, r4}
    stm r1!, {r3, r4}
    str r2, [sp, #0x58]
.L08033328:
    adds r5, #0x10
    adds r6, #1
    cmp r6, #0x2a
    bls .L080332A2
    mov r7, r8
    cmp r7, #0x18
    bls .L08033292
    b .L0803356A
    .align 2, 0
.L08033338: .4byte 0x000009C8
.L0803333C:
    add r0, sp, #0x24
    bl smethod_08009ADC__4Farm
    ldr r0, [sp, #0x24]
    str r0, [sp, #0x28]
    add r6, sp, #0x28
    mov r8, r6
    add r0, sp, #0x2c
    bl smethod_08009AE8__4Farm
    ldr r0, [sp, #0x2c]
    str r0, [sp, #0x30]
    add r6, sp, #0x30
    add r0, sp, #0x34
    bl method_0800CE58__4Barn
    ldr r0, [sp, #0x34]
    str r0, [sp, #0x38]
    mov r0, sp
    adds r0, #0x38
    str r0, [sp, #0x5c]
    add r0, sp, #0x3c
    bl method_0800C554__4Coop
    ldr r0, [sp, #0x3c]
    str r0, [sp, #0x40]
    add r1, sp, #0x40
    mov sb, r1
    ldrh r0, [r4]
    lsls r0, r0, #0x16
    lsrs r0, r0, #0x16
    cmp r0, #0x11
    bne .L08033380
    b .L080334EA
.L08033380:
    cmp r0, #0x11
    bgt .L0803338A
    cmp r0, #2
    beq .L08033390
    b .L0803356A
.L0803338A:
    cmp r0, #0x25
    beq .L08033466
    b .L0803356A
.L08033390:
    ldr r2, [sp, #0x48]
    str r2, [sp]
    mov r3, sl
    str r3, [sp, #4]
    ldr r4, [sp, #0x90]
    str r4, [sp, #8]
    add r4, sp, #0x14
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #2
    bl SelectNearestSpriteWorkerAnimalTask
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r2, r3}
    stm r1!, {r2, r3}
    add r0, sp, #0xc
    ldrb r0, [r0]
    lsls r0, r0, #0x1c
    cmp r0, #0
    beq .L080333BE
    b .L0803356A
.L080333BE:
    mov r1, r8
    movs r2, #0
    ldrsh r0, [r1, r2]
    ldr r1, [sp, #0x48]
    subs r3, r0, r1
    mov r2, r8
    movs r1, #2
    ldrsh r0, [r2, r1]
    mov r2, sl
    subs r1, r0, r2
    adds r2, r3, #0
    muls r2, r3, r2
    adds r0, r1, #0
    muls r0, r1, r0
    adds r2, r2, r0
    movs r3, #0
    ldrsh r0, [r6, r3]
    ldr r1, [sp, #0x48]
    subs r3, r0, r1
    movs r1, #2
    ldrsh r0, [r6, r1]
    mov r6, sl
    subs r1, r0, r6
    adds r0, r3, #0
    muls r0, r3, r0
    adds r3, r1, #0
    muls r3, r1, r3
    adds r1, r3, #0
    adds r0, r0, r1
    cmp r2, r0
    bhi .L08033418
    ldr r6, [sp, #0x5c]
    movs r1, #0
    ldrsh r0, [r6, r1]
    str r0, [sp]
    movs r2, #2
    ldrsh r0, [r6, r2]
    str r0, [sp, #4]
    ldr r3, [sp, #0x90]
    str r3, [sp, #8]
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #0x25
    b .L080334AC
.L08033418:
    mov r6, sb
    movs r1, #0
    ldrsh r0, [r6, r1]
    str r0, [sp]
    movs r2, #2
    ldrsh r0, [r6, r2]
    str r0, [sp, #4]
    ldr r3, [sp, #0x90]
    str r3, [sp, #8]
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #0x11
    bl SelectNearestSpriteWorkerAnimalTask
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r2, r6}
    stm r1!, {r2, r6}
    add r0, sp, #0xc
    ldrb r0, [r0]
    lsls r0, r0, #0x1c
    cmp r0, #0
    beq .L0803344A
    b .L0803356A
.L0803344A:
    ldr r3, [sp, #0x5c]
    movs r6, #0
    ldrsh r0, [r3, r6]
    str r0, [sp]
    movs r1, #2
    ldrsh r0, [r3, r1]
    str r0, [sp, #4]
    ldr r2, [sp, #0x90]
    str r2, [sp, #8]
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #0x25
    b .L080334DC
.L08033466:
    ldr r6, [sp, #0x48]
    str r6, [sp]
    mov r0, sl
    str r0, [sp, #4]
    ldr r1, [sp, #0x90]
    str r1, [sp, #8]
    add r4, sp, #0x14
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #0x25
    bl SelectNearestSpriteWorkerAnimalTask
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r2, r3}
    stm r1!, {r2, r3}
    add r0, sp, #0xc
    ldrb r0, [r0]
    lsls r0, r0, #0x1c
    cmp r0, #0
    bne .L0803356A
    mov r6, r8
    movs r1, #0
    ldrsh r0, [r6, r1]
    str r0, [sp]
    movs r2, #2
    ldrsh r0, [r6, r2]
    str r0, [sp, #4]
    ldr r3, [sp, #0x90]
    str r3, [sp, #8]
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #2
.L080334AC:
    bl SelectNearestSpriteWorkerAnimalTask
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r2, r6}
    stm r1!, {r2, r6}
    add r0, sp, #0xc
    ldrb r0, [r0]
    lsls r0, r0, #0x1c
    cmp r0, #0
    bne .L0803356A
    mov r3, sb
    movs r6, #0
    ldrsh r0, [r3, r6]
    str r0, [sp]
    movs r1, #2
    ldrsh r0, [r3, r1]
    str r0, [sp, #4]
    ldr r2, [sp, #0x90]
    str r2, [sp, #8]
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #0x11
.L080334DC:
    bl SelectNearestSpriteWorkerAnimalTask
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r3, r4}
    stm r1!, {r3, r4}
    b .L0803356A
.L080334EA:
    ldr r0, [sp, #0x48]
    str r0, [sp]
    mov r1, sl
    str r1, [sp, #4]
    ldr r2, [sp, #0x90]
    str r2, [sp, #8]
    add r4, sp, #0x14
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #0x11
    bl SelectNearestSpriteWorkerAnimalTask
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r2, r3}
    stm r1!, {r2, r3}
    add r0, sp, #0xc
    ldrb r0, [r0]
    lsls r0, r0, #0x1c
    cmp r0, #0
    bne .L0803356A
    movs r3, #0
    ldrsh r0, [r6, r3]
    str r0, [sp]
    movs r1, #2
    ldrsh r0, [r6, r1]
    str r0, [sp, #4]
    ldr r2, [sp, #0x90]
    str r2, [sp, #8]
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #2
    bl SelectNearestSpriteWorkerAnimalTask
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r3, r6}
    stm r1!, {r3, r6}
    add r0, sp, #0xc
    ldrb r0, [r0]
    lsls r0, r0, #0x1c
    cmp r0, #0
    bne .L0803356A
    ldr r1, [sp, #0x5c]
    movs r2, #0
    ldrsh r0, [r1, r2]
    str r0, [sp]
    movs r3, #2
    ldrsh r0, [r1, r3]
    str r0, [sp, #4]
    ldr r6, [sp, #0x90]
    str r6, [sp, #8]
    adds r0, r4, #0
    adds r1, r5, #0
    adds r2, r7, #0
    movs r3, #0x25
    bl SelectNearestSpriteWorkerAnimalTask
    add r1, sp, #0xc
    adds r0, r4, #0
    ldm r0!, {r2, r3}
    stm r1!, {r2, r3}
.L0803356A:
    ldr r1, [sp, #0x44]
    add r0, sp, #0xc
    ldm r0!, {r4, r6}
    stm r1!, {r4, r6}
    ldr r0, [sp, #0x44]
    add sp, #0x6c
    pop {r3, r4, r5}
    mov r8, r3
    mov sb, r4
    mov sl, r5
    pop {r4, r5, r6, r7}
    pop {r1}
    bx r1

    .section .text.npc_side.08033784, "ax", %progbits

    .section .text.npc_side.08033914, "ax", %progbits

    .section .text.npc_side.08033928, "ax", %progbits

    .section .text.npc_side.08033B10, "ax", %progbits

    .section .text.npc_side.08033B24, "ax", %progbits

    .section .text.npc_side.08033B84, "ax", %progbits

    .section .text.npc_side.08033B94, "ax", %progbits

    thumb_func_start UpdateSpriteWorkerState
UpdateSpriteWorkerState: @ 0x08033B94
    push	{r4, r5, r6, r7, lr}
    mov	r7, sl
    mov	r6, r9
    mov	r5, r8
    push	{r5, r6, r7}
    sub	sp, #172
    adds	r7, r0, #0
    adds	r2, r1, #0
    ldr	r0, [r7, #52]
    mov	r8, r0
    ldr	r1, [r7, #0]
    mov	sl, r1
    ldr	r0, [r0, #28]
    cmp	r0, #5
    bhi .L08033BD8
    lsls	r0, r0, #2
    ldr	r1, .L08033BBC
    adds	r0, r0, r1
    ldr	r0, [r0, #0]
    mov	pc, r0
.L08033BBC:
    .4byte .L08033BC0
.L08033BC0:
    .4byte .L08033BD8
    .4byte .L08033C64
    .4byte .L08033C94
    .4byte .L08033DFC
    .4byte .L08034054
    .4byte .L08034078
.L08033BD8:
    ldrb	r0, [r2, #4]
    cmp	r0, #0
    bne .L08033BE0
    b .L08034110
.L08033BE0:
    mov	r0, r8
    bl GetCurrentTask__C13HarvestSprite
    cmp	r0, #3
    bne .L08033BEC
    b .L08034110
.L08033BEC:
    mov	r0, r8
    bl GetWorkDaysLeft__C13HarvestSprite
    cmp	r0, #0
    bne .L08033BF8
    b .L08034110
.L08033BF8:
    mov	r2, sl
    ldr	r0, [r2, #0]
    movs	r3, #162
    lsls	r3, r3, #1
    adds	r0, r0, r3
    ldr	r1, [r0, #0]
    mov	r0, sl
    bl _call_via_r1
    adds	r2, r0, #0
    ldrb	r1, [r2, #10]
    movs	r0, #31
    ands	r0, r1
    cmp	r0, #6
    beq .L08033C18
    b .L08034110
.L08033C18:
    ldrh	r0, [r2, #10]
    lsls	r0, r0, #21
    lsrs	r0, r0, #26
    adds	r1, r7, #0
    adds	r1, #48
    ldrb	r1, [r1, #0]
    adds	r1, #1
    cmp	r0, r1
    beq .L08033C2C
    b .L08034110
.L08033C2C:
    ldr	r0, [r2, #0]
    subs	r0, #3
    cmp	r0, #1
    bls .L08033C5C
    movs	r2, #180
    lsls	r2, r2, #1
    movs	r3, #8
    negs	r3, r3
    adds	r0, r7, #0
    movs	r1, #2
    bl SetLocation__7AEntityUiii
    add	r1, sp, #72
    mov	r0, r8
    bl method_0809E7D0__13HarvestSprite
    movs	r3, #128
    lsls	r3, r3, #8
    adds	r0, r7, #0
    movs	r1, #1
    movs	r2, #0
    bl SetSpriteWorkerMovementState
    b .L08034110
.L08033C5C:
    mov	r0, r8
    bl TaskDayUpdate__13HarvestSprite
    b .L08034110
.L08033C64:
    ldrh	r0, [r7, #4]
    cmp	r0, #2
    beq .L08033C88
    movs	r2, #180
    lsls	r2, r2, #1
    movs	r3, #8
    negs	r3, r3
    adds	r0, r7, #0
    movs	r1, #2
    bl SetLocation__7AEntityUiii
    movs	r3, #128
    lsls	r3, r3, #8
    adds	r0, r7, #0
    movs	r1, #1
    movs	r2, #0
    bl SetSpriteWorkerMovementState
.L08033C88:
    movs	r4, #14
    ldrsh	r0, [r7, r4]
    cmp	r0, #119
    bgt .L08033C92
    b .L08034110
.L08033C92:
    b .L08034068
.L08033C94:
    mov	r5, r8
    adds	r5, #32
    str	r5, [sp, #148]
    mov	r6, r8
    ldrh	r0, [r6, #32]
    cmp	r0, #0
    beq .L08033CA4
    b .L08033DF4
.L08033CA4:
    adds	r0, r7, #0
    bl TryReturnSpriteWorkerHome
    lsls	r0, r0, #24
    cmp	r0, #0
    beq .L08033CB2
    b .L08034110
.L08033CB2:
    ldrb	r0, [r5, #3]
    cmp	r0, #0
    beq .L08033CC2
    subs	r0, #1
    strb	r0, [r5, #3]
    lsls	r0, r0, #24
    cmp	r0, #0
    bne .L08033CD0
.L08033CC2:
    adds	r0, r7, #0
    bl TryAssignSpriteWorkerTask
    lsls	r0, r0, #24
    cmp	r0, #0
    beq .L08033CD0
    b .L08034110
.L08033CD0:
    ldr	r5, .L08033D10
    adds	r0, r5, #0
    movs	r1, #5
    bl ChooseWeightedEntityMovement
    lsls	r4, r0, #2
    adds	r4, r4, r5
    movs	r6, #0
    ldr	r1, [sp, #148]
    strb	r0, [r1, #2]
    movs	r5, #60
    ldrb	r0, [r4, #2]
    muls	r0, r5
    bl RollEntityMovementRandom
    ldrb	r1, [r4, #1]
    muls	r1, r5
    adds	r1, r1, r0
    ldr	r2, [sp, #148]
    strh	r1, [r2, #0]
    ldrh	r4, [r7, #4]
    add	r0, sp, #76
    strh	r6, [r0, #0]
    strh	r6, [r0, #2]
    mov	r9, r0
    cmp	r4, #17
    beq .L08033D52
    cmp	r4, #17
    bgt .L08033D14
    cmp	r4, #2
    beq .L08033D1A
    b .L08033D6A
.L08033D10:
    .4byte 0x080F143C
.L08033D14:
    cmp	r4, #37
    beq .L08033D38
    b .L08033D6A
.L08033D1A:
    movs	r0, #72
    bl RollEntityMovementRandom
    adds	r0, #128
    mov	r3, r9
    strh	r0, [r3, #0]
    movs	r0, #72
    bl RollEntityMovementRandom
    movs	r5, #148
    lsls	r5, r5, #1
    adds	r0, r0, r5
    mov	r6, r9
    strh	r0, [r6, #2]
    b .L08033D6A
.L08033D38:
    movs	r0, #104
    bl RollEntityMovementRandom
    adds	r0, #72
    mov	r1, r9
    strh	r0, [r1, #0]
    movs	r0, #48
    bl RollEntityMovementRandom
    adds	r0, #96
    mov	r2, r9
    strh	r0, [r2, #2]
    b .L08033D6A
.L08033D52:
    movs	r0, #64
    bl RollEntityMovementRandom
    adds	r0, #144
    mov	r3, r9
    strh	r0, [r3, #0]
    movs	r0, #48
    bl RollEntityMovementRandom
    adds	r0, #112
    mov	r5, r9
    strh	r0, [r5, #2]
.L08033D6A:
    adds	r0, r7, #0
    adds	r0, #32
    ldrb	r0, [r0, #0]
    mov	r8, r0
    mov	r6, sl
    ldr	r1, [r6, #0]
    add	r0, sp, #8
    ldr	r3, [r1, #52]
    mov	r1, sl
    adds	r2, r4, #0
    bl _call_via_r3
    ldr	r1, [r7, #20]
    add	r0, sp, #80
    ldr	r2, [r1, #12]
    adds	r1, r7, #0
    bl _call_via_r2
    ldr	r0, [sp, #80]
    ldr	r1, [sp, #84]
    str	r0, [sp, #164]
    str	r1, [sp, #168]
    add	r4, sp, #20
    movs	r1, #32
    mov	sl, r1
    movs	r5, #0
    movs	r1, #33
    str	r1, [sp, #20]
    movs	r0, #33
    negs	r0, r0
    str	r0, [r4, #4]
    str	r0, [r4, #8]
    str	r1, [r4, #12]
    add	r1, sp, #40
    add	r0, sp, #8
    ldmia	r0!, {r2, r3, r6}
    stmia	r1!, {r2, r3, r6}
    ldr	r0, [sp, #164]
    ldr	r1, [sp, #168]
    str	r0, [sp, #52]
    str	r1, [sp, #56]
    mov	r1, sl
    str	r1, [r4, #40]
    str	r5, [r4, #44]
    str	r5, [r4, #48]
    movs	r2, #10
    ldrsh	r0, [r7, r2]
    movs	r3, #14
    ldrsh	r1, [r7, r3]
    mov	r5, r9
    movs	r6, #0
    ldrsh	r2, [r5, r6]
    add	r3, sp, #76
    movs	r5, #2
    ldrsh	r3, [r3, r5]
    str	r4, [sp, #0]
    mov	r6, r8
    str	r6, [sp, #4]
    bl ChooseEntityFacingTowardPoint
    adds	r2, r0, #0
    ldr	r0, [sp, #148]
    ldrb	r1, [r0, #2]
    movs	r3, #128
    lsls	r3, r3, #8
    adds	r0, r7, #0
    bl SetSpriteWorkerMovementState
    b .L08034110
.L08033DF4:
    subs	r0, #1
    mov	r1, r8
    strh	r0, [r1, #32]
    b .L08034110
.L08033DFC:
    mov	r2, r8
    adds	r2, #32
    str	r2, [sp, #152]
    adds	r4, r7, #0
    adds	r4, #48
    ldrb	r0, [r4, #0]
    ldr	r1, [r7, #56]
    lsls	r0, r0, #3
    adds	r1, r1, r0
    mov	r9, r1
    ldr	r1, [r7, #60]
    mov	r0, r9
    mov	r2, sl
    bl GetSpriteWorkTargetMap
    adds	r6, r0, #0
    ldrh	r5, [r7, #4]
    movs	r0, #10
    ldrsh	r3, [r7, r0]
    str	r3, [sp, #156]
    movs	r2, #14
    ldrsh	r1, [r7, r2]
    str	r1, [sp, #160]
    add	r0, sp, #88
    strh	r3, [r0, #0]
    strh	r1, [r0, #2]
    cmp	r6, r5
    bne .L08033E46
    ldr	r2, [r7, #60]
    add	r0, sp, #92
    mov	r1, r9
    mov	r3, sl
    bl GetSpriteWorkTargetCoordinates
    ldr	r0, [sp, #92]
    str	r0, [sp, #88]
    b .L08033E96
.L08033E46:
    cmp	r5, #17
    beq .L08033E86
    cmp	r5, #17
    bgt .L08033E54
    cmp	r5, #2
    beq .L08033E5A
    b .L08033E92
.L08033E54:
    cmp	r5, #37
    beq .L08033E7A
    b .L08033E92
.L08033E5A:
    cmp	r6, #17
    beq .L08033E6E
    cmp	r6, #37
    bne .L08033E92
    add	r0, sp, #96
    bl smethod_08009ADC__4Farm
    ldr	r0, [sp, #96]
    str	r0, [sp, #88]
    b .L08033E96
.L08033E6E:
    add	r0, sp, #100
    bl smethod_08009AE8__4Farm
    ldr	r0, [sp, #100]
    str	r0, [sp, #88]
    b .L08033E96
.L08033E7A:
    add	r0, sp, #104
    bl method_0800CE58__4Barn
    ldr	r0, [sp, #104]
    str	r0, [sp, #88]
    b .L08033E96
.L08033E86:
    add	r0, sp, #108
    bl method_0800C554__4Coop
    ldr	r0, [sp, #108]
    str	r0, [sp, #88]
    b .L08033E96
.L08033E92:
    movs	r6, #141
    lsls	r6, r6, #2
.L08033E96:
    movs	r0, #141
    lsls	r0, r0, #2
    cmp	r6, r0
    beq .L08033F8E
    add	r3, sp, #88
    movs	r2, #0
    ldrsh	r0, [r3, r2]
    ldr	r1, [sp, #156]
    subs	r0, r0, r1
    cmp	r0, #0
    bge .L08033EAE
    negs	r0, r0
.L08033EAE:
    cmp	r0, #7
    bgt .L08033F8E
    movs	r3, #90
    add	r3, sp
    movs	r2, #0
    ldrsh	r0, [r3, r2]
    ldr	r1, [sp, #160]
    subs	r0, r0, r1
    cmp	r0, #0
    bge .L08033EC4
    negs	r0, r0
.L08033EC4:
    cmp	r0, #7
    bgt .L08033F8E
    adds	r0, r7, #0
    bl TryReturnSpriteWorkerHome
    lsls	r0, r0, #24
    lsrs	r1, r0, #24
    cmp	r1, #0
    beq .L08033ED8
    b .L08034110
.L08033ED8:
    cmp	r6, r5
    bne .L08033F10
    adds	r0, r7, #0
    bl CompleteSpriteWorkerTarget
    lsls	r0, r0, #24
    cmp	r0, #0
    bne .L08033EEA
    b .L08034068
.L08033EEA:
    ldr	r1, .L08033F0C
    ldr	r0, [sp, #112]
    ands	r0, r1
    movs	r1, #60
    orrs	r0, r1
    str	r0, [sp, #112]
    add	r1, sp, #112
    mov	r0, r8
    bl method_0809E7F0__13HarvestSpritePC15UnkBarnAnimal2C
    adds	r0, r7, #0
    adds	r0, #32
    ldrb	r2, [r0, #0]
    adds	r0, r7, #0
    movs	r1, #4
    b .L080340D2
    movs	r0, r0
.L08033F0C:
    .4byte 0xFFFF0000
.L08033F10:
    movs r4, #2
    add	r0, sp, #116
    strh	r1, [r0, #0]
    strh	r1, [r0, #2]
    mov	r8, r0
    cmp	r5, #17
    beq .L08033F58
    cmp	r5, #17
    bgt .L08033F28
    cmp	r5, #2
    beq .L08033F2E
    b .L08033F62
.L08033F28:
    cmp	r5, #37
    beq .L08033F4E
    b .L08033F62
.L08033F2E:
    cmp	r6, #17
    beq .L08033F42
    cmp	r6, #37
    bne .L08033F62
    movs	r4, #37
    add	r0, sp, #120
    bl method_0800CE58__4Barn
    ldr	r0, [sp, #120]
    b .L08033F60
.L08033F42:
    movs	r4, #17
    add	r0, sp, #124
    bl method_0800C554__4Coop
    ldr	r0, [sp, #124]
    b .L08033F60
.L08033F4E:
    add	r0, sp, #128
    bl smethod_08009ADC__4Farm
    ldr	r0, [sp, #128]
    b .L08033F60
.L08033F58:
    add	r0, sp, #132
    bl smethod_08009AE8__4Farm
    ldr	r0, [sp, #132]
.L08033F60:
    str	r0, [sp, #116]
.L08033F62:
    mov	r3, r8
    movs	r5, #0
    ldrsh	r2, [r3, r5]
    add	r0, sp, #116
    movs	r6, #2
    ldrsh	r3, [r0, r6]
    adds	r0, r7, #0
    adds	r1, r4, #0
    bl SetLocation__7AEntityUiii
    adds	r0, r7, #0
    adds	r0, #32
    ldrb	r2, [r0, #0]
    adds	r0, r7, #0
    movs	r1, #0
    movs	r3, #0
    bl SetSpriteWorkerMovementState
    movs	r0, #0
    ldr	r1, [sp, #152]
    strh	r0, [r1, #0]
    b .L08034110
.L08033F8E:
    ldr	r2, [sp, #152]
    ldrh	r0, [r2, #0]
    cmp	r0, #0
    bne .L0803404C
    adds	r0, r7, #0
    bl TryReturnSpriteWorkerHome
    lsls	r0, r0, #24
    cmp	r0, #0
    beq .L08033FA4
    b .L08034110
.L08033FA4:
    ldrb	r1, [r4, #0]
    ldr	r0, [r7, #56]
    lsls	r1, r1, #3
    adds	r0, r0, r1
    ldr	r1, [r7, #60]
    mov	r2, sl
    bl CanSpriteWorkerCompleteTarget
    lsls	r0, r0, #24
    cmp	r0, #0
    beq .L08034068
    mov	r0, r8
    bl GetCurrentTask__C13HarvestSprite
    adds	r1, r0, #0
    mov	r0, r8
    bl GetTaskExp__C13HarvestSpriteQ213HarvestSprite4Task
    bl ComputeSpriteWorkSpeed
    adds	r6, r0, #0
    add	r4, sp, #88
    movs	r3, #0
    ldrsh	r1, [r4, r3]
    adds	r5, r4, #0
    movs	r2, #2
    ldrsh	r0, [r5, r2]
    ldr	r3, [sp, #160]
    subs	r0, r0, r3
    ldr	r4, [sp, #156]
    subs	r1, r1, r4
    cmp	r1, #0
    bge .L08033FE8
    negs	r1, r1
.L08033FE8:
    cmp	r0, #0
    bge .L08033FEE
    negs	r0, r0
.L08033FEE:
    adds	r0, r1, r0
    lsrs	r1, r0, #31
    adds	r0, r0, r1
    asrs	r0, r0, #1
    lsls	r0, r0, #16
    adds	r1, r6, #0
    bl __divsi3
    add	r3, sp, #140
    str	r0, [r3, #0]
    movs	r2, #180
    add	r0, sp, #136
    str	r2, [r0, #0]
    ldr	r1, [r3, #0]
    cmp	r2, r1
    bls .L08034010
    adds	r0, r3, #0
.L08034010:
    ldr	r0, [r0, #0]
    bl RollEntityMovementRandom
    ldr	r1, [sp, #152]
    strh	r0, [r1, #0]
    adds	r0, r7, #0
    adds	r0, #32
    ldrb	r4, [r0, #0]
    add	r0, sp, #8
    bl InitializeEntityCollisionProbe
    add	r0, sp, #88
    movs	r3, #0
    ldrsh	r2, [r0, r3]
    movs	r1, #2
    ldrsh	r3, [r5, r1]
    add	r5, sp, #8
    str	r5, [sp, #0]
    str	r4, [sp, #4]
    ldr	r0, [sp, #156]
    ldr	r1, [sp, #160]
    bl ChooseEntityFacingTowardPoint
    adds	r2, r0, #0
    adds	r0, r7, #0
    movs	r1, #1
    adds	r3, r6, #0
    bl SetSpriteWorkerMovementState
    b .L08034110
.L0803404C:
    subs	r0, #1
    ldr	r6, [sp, #152]
    strh	r0, [r6, #0]
    b .L08034110
.L08034054:
    mov	r1, r8
    ldrh	r0, [r1, #32]
    cmp	r0, #0
    bne .L08034070
    adds	r0, r7, #0
    bl TryReturnSpriteWorkerHome
    lsls	r0, r0, #24
    cmp	r0, #0
    bne .L08034110
.L08034068:
    adds	r0, r7, #0
    bl ChooseSpriteWorkerNextTask
    b .L08034110
.L08034070:
    subs	r0, #1
    mov	r2, r8
    strh	r0, [r2, #32]
    b .L08034110
.L08034078:
    movs	r3, #10
    ldrsh	r1, [r7, r3]
    movs	r0, #180
    lsls	r0, r0, #1
    cmp	r1, r0
    bne .L080340DA
    ldr	r0, [r7, #28]
    cmp	r0, #0
    blt .L0803409A
    movs	r3, #128
    lsls	r3, r3, #8
    adds	r0, r7, #0
    movs	r1, #1
    movs	r2, #1
    bl SetSpriteWorkerMovementState
    b .L08034110
.L0803409A:
    movs	r4, #14
    ldrsh	r1, [r7, r4]
    movs	r0, #8
    negs	r0, r0
    cmp	r1, r0
    bgt .L08034110
    mov	r0, r8
    bl TaskDayUpdate__13HarvestSprite
    add	r1, sp, #144
    mov	r0, r8
    bl method_0809E7C8__13HarvestSprite
    adds	r0, r7, #0
    adds	r0, #48
    ldrb	r1, [r0, #0]
    add	r0, sp, #8
    bl GetHarvestSpriteHomeLocation
    adds	r0, r7, #0
    add	r1, sp, #8
    bl SetLocation__12AActorEntityRC13ActorLocation
    adds	r0, r7, #0
    adds	r0, #32
    ldrb	r2, [r0, #0]
    adds	r0, r7, #0
    movs	r1, #0
.L080340D2:
    movs	r3, #0
    bl SetSpriteWorkerMovementState
    b .L08034110
.L080340DA:
    ldr	r2, [r7, #24]
    movs	r3, #0
    ldr	r0, .L080340F4
    cmp	r1, r0
    bgt .L080340E6
    movs	r3, #1
.L080340E6:
    adds	r0, r3, #0
    cmp	r0, #0
    beq .L080340F8
    cmp	r2, #0
    ble .L080340FC
    b .L08034110
    movs	r0, r0
.L080340F4:
    .4byte 0x00000167
.L080340F8:
    cmp	r2, #0
    blt .L08034110
.L080340FC:
    movs	r2, #2
    cmp	r0, #0
    beq .L08034104
    movs	r2, #3
.L08034104:
    movs	r3, #128
    lsls	r3, r3, #8
    adds	r0, r7, #0
    movs	r1, #1
    bl SetSpriteWorkerMovementState
.L08034110:
    adds	r4, r7, #0
    adds	r4, #66
    ldrb	r0, [r4, #0]
    cmp	r0, #0
    beq .L08034138
    adds	r0, r7, #0
    adds	r0, #64
    ldrb	r1, [r0, #0]
    adds	r0, r7, #0
    bl GetSpriteTaskAnimation
    adds	r1, r0, #0
    ldrh	r0, [r7, #34]
    cmp	r0, r1
    beq .L08034134
    adds	r0, r7, #0
    bl SetAnim__12AActorEntityUi
.L08034134:
    movs	r0, #0
    strb	r0, [r4, #0]
.L08034138:
    ldr	r1, [r7, #28]
    cmp	r1, #0
    beq .L08034144
    ldr	r0, [r7, #12]
    adds	r0, r0, r1
    str	r0, [r7, #12]
.L08034144:
    ldr	r1, [r7, #24]
    cmp	r1, #0
    beq .L08034150
    ldr	r0, [r7, #8]
    adds	r0, r0, r1
    str	r0, [r7, #8]
.L08034150:
    ldrh	r0, [r7, #36]
    cmp	r0, #0
    beq .L0803415A
    subs	r0, #1
    b .L0803415C
.L0803415A:
    ldrh	r0, [r7, #38]
.L0803415C:
    strh	r0, [r7, #36]
    ldr	r4, [r7, #16]
    cmp	r4, #0
    beq .L0803416E
    ldr	r0, [r4, #4]
    ldr	r1, [r0, #12]
    adds	r0, r4, #0
    bl _call_via_r1
.L0803416E:
    add	sp, #172
    pop	{r3, r4, r5}
    mov	r8, r3
    mov	r9, r4
    mov	sl, r5
    pop	{r4, r5, r6, r7}
    pop	{r0}
    bx	r0
    .short 0x0000

    .section .text.npc_side.08034180, "ax", %progbits

    .section .text.npc_side.08034260, "ax", %progbits


    .section .text.npc_side.08034A14, "ax", %progbits

    .section .text.npc_side.08034AE8, "ax", %progbits


    .section .text.npc_side.08034C40, "ax", %progbits

    .section .text.npc_side.08034C4C, "ax", %progbits

    .section .text.npc_side.08034C64, "ax", %progbits
