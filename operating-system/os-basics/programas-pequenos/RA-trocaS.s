.section .data
	A:  .quad 0
	B: 	.quad 0
.section .text

troca:
	pushq 	%rbp
	movq 	%rsp, %sbp
	subq 	$8, %rsp

	movq	16(%rbp), %rax
	movq	(%rax), %rbx
	movq	%rbx, -8(%rbp)

	movq	24(%rbp), %rax
	movq	(%rax), %rbx
	movq 	16(rbp), %rax
	movq	%rbx, (%rax)

	movq	-8(rbp), %rbx
	movq	24(%rbp), %rax
	movq	%rbx, (%rax)

	addq	$8, %rsp
	popq	%rbp
	ret

_start:
	movq	$1, A
	movq	$2, B
	pushq	%B
	pushq	%A
	call 	troca
	addq	$16, %rsp
	movq	$0, %rdi
	movq	$60, %rax
	syscall

