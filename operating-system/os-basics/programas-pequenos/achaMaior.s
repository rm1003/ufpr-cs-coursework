.section .data
	I: 			.quad 0
	MAIOR: 		.quad 0
	DATA_ITEMS: .quad 3, 67, 34, 222342, 4599999, 75, 54, 34, 44, 33, 22, 11, 66, 0

.section .text
.globl _start
_start:
	movq $0, %rdi
	movq DATA_ITEMS(, %rdi, 8), %rbx
	movq $1, %rdi

loop:
	movq DATA_ITEMS(, %rdi, 8), %rax
	cmpq $0, %rax
	je fim_loop
	cmpq %rax, %rbx
	jg fim_if
	movq %rax, %rbx
fim_if:
	addq $1, %rdi
	jmp loop

fim_loop:
	movq %rbx, %rdi
	movq $60, %rax
	syscall
