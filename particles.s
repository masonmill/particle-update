	.build_version macos, 27, 3	sdk_version 27, 3
	.section	__TEXT,__text,regular,pure_instructions
	.globl	__Z23update_array_of_structsRNSt3__16vectorI8ParticleNS_9allocatorIS1_EEEEf ; -- Begin function _Z23update_array_of_structsRNSt3__16vectorI8ParticleNS_9allocatorIS1_EEEEf
	.p2align	2
__Z23update_array_of_structsRNSt3__16vectorI8ParticleNS_9allocatorIS1_EEEEf: ; @_Z23update_array_of_structsRNSt3__16vectorI8ParticleNS_9allocatorIS1_EEEEf
	.cfi_startproc
; %bb.0:
                                        ; kill: def $s0 killed $s0 def $q0
	ldp	x11, x8, [x0]
	cmp	x11, x8
	b.eq	LBB0_5
; %bb.1:
	sub	x9, x8, x11
	sub	x10, x9, #32
	mov	x9, x11
	cmp	x10, #127
	b.ls	LBB0_4
; %bb.2:
	lsr	x9, x10, #5
	add	x9, x9, #1
	ands	x10, x9, #0x3
	mov	w12, #4                         ; =0x4
	csel	x10, x12, x10, eq
	sub	x10, x9, x10
	add	x9, x11, x10, lsl #5
	add	x11, x11, #64
LBB0_3:                                 ; =>This Inner Loop Header: Depth=1
	sub	x12, x11, #32
	sub	x13, x11, #20
	add	x14, x11, #12
	add	x15, x11, #44
	ldur	s1, [x11, #-52]
	ld1.s	{ v1 }[1], [x13]
	ld1.s	{ v1 }[2], [x14]
	ld1.s	{ v1 }[3], [x15]
	add	x13, x11, #32
	ldur	s2, [x11, #-64]
	ld1.s	{ v2 }[1], [x12]
	ld1.s	{ v2 }[2], [x11]
	ld1.s	{ v2 }[3], [x13]
	fmla.4s	v2, v1, v0[0]
	stur	s2, [x11, #-64]
	st1.s	{ v2 }[1], [x12]
	st1.s	{ v2 }[2], [x11]
	st1.s	{ v2 }[3], [x13]
	add	x11, x11, #128
	subs	x10, x10, #4
	b.ne	LBB0_3
LBB0_4:                                 ; =>This Inner Loop Header: Depth=1
	ldr	s1, [x9, #12]
	ldr	s2, [x9]
	fmadd	s1, s1, s0, s2
	str	s1, [x9], #32
	cmp	x9, x8
	b.ne	LBB0_4
LBB0_5:
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z23update_struct_of_arraysR14ParticleArraysf ; -- Begin function _Z23update_struct_of_arraysR14ParticleArraysf
	.p2align	2
__Z23update_struct_of_arraysR14ParticleArraysf: ; @_Z23update_struct_of_arraysR14ParticleArraysf
	.cfi_startproc
; %bb.0:
                                        ; kill: def $s0 killed $s0 def $q0
	ldp	x8, x11, [x0]
	subs	x12, x11, x8
	b.eq	LBB1_8
; %bb.1:
	asr	x10, x12, #2
	ldr	x9, [x0, #72]
	cmp	x10, #3
	b.ls	LBB1_5
; %bb.2:
	add	x13, x9, x12
	cmp	x8, x13
	ccmp	x9, x11, #2, lo
	b.lo	LBB1_5
; %bb.3:
	cmp	x10, #16
	b.hs	LBB1_9
; %bb.4:
	mov	x11, #0                         ; =0x0
	b	LBB1_13
LBB1_5:
	mov	x11, #0                         ; =0x0
LBB1_6:
	sub	x10, x10, x11
	lsl	x11, x11, #2
	add	x9, x9, x11
	add	x8, x8, x11
LBB1_7:                                 ; =>This Inner Loop Header: Depth=1
	ldr	s1, [x9], #4
	ldr	s2, [x8]
	fmadd	s1, s1, s0, s2
	str	s1, [x8], #4
	subs	x10, x10, #1
	b.ne	LBB1_7
LBB1_8:
	ret
LBB1_9:
	and	x11, x10, #0xfffffffffffffff0
	add	x13, x9, #32
	add	x14, x8, #32
	mov	x15, x11
LBB1_10:                                ; =>This Inner Loop Header: Depth=1
	ldp	q1, q2, [x13, #-32]
	ldp	q3, q4, [x13], #64
	ldp	q5, q6, [x14, #-32]
	ldp	q7, q16, [x14]
	fmla.4s	v5, v1, v0[0]
	fmla.4s	v6, v2, v0[0]
	fmla.4s	v7, v3, v0[0]
	fmla.4s	v16, v4, v0[0]
	stp	q5, q6, [x14, #-32]
	stp	q7, q16, [x14], #64
	subs	x15, x15, #16
	b.ne	LBB1_10
; %bb.11:
	cmp	x10, x11
	b.eq	LBB1_8
; %bb.12:
	tst	x12, #0x30
	b.eq	LBB1_6
LBB1_13:
	mov	x13, x11
	and	x11, x10, #0xfffffffffffffffc
	sub	x12, x13, x11
	lsl	x14, x13, #2
	add	x13, x8, x14
	add	x14, x9, x14
LBB1_14:                                ; =>This Inner Loop Header: Depth=1
	ldr	q1, [x14], #16
	ldr	q2, [x13]
	fmla.4s	v2, v1, v0[0]
	str	q2, [x13], #16
	adds	x12, x12, #4
	b.ne	LBB1_14
; %bb.15:
	cmp	x10, x11
	b.ne	LBB1_6
	b	LBB1_8
	.cfi_endproc
                                        ; -- End function
.subsections_via_symbols
