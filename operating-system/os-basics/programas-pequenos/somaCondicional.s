.section .text
.globl _start
_start:
	movq $5, %rdi
	movq $4, %rax
if:
	cmpq %rdi, %rax
	jge	 else
	addq %rax, %rdi
	jmp  fim
else:
	subq %rax, %rdi
fim:
	movq $60, %rax
	syscall
