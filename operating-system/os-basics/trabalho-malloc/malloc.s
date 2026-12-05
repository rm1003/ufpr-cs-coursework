.section .data
str1:	.string	"Inicia Alocador:\n"
hash:	.string "#"
soma:	.string "+"
sub:	.string "-"
espaco:	.string "\n\n"

.section .bss
.lcomm	topoInicialHeap, 8
.lcomm	brkAtual, 8

.section .text
.globl iniciaAlocador, finalizaAlocador, liberaMem, alocaMem, imprimeMapa

iniciaAlocador:
	pushq	%rbp
	movq	%rsp, %rbp

	# imprime a mensagem de inicia alocador
	movq	$str1, %rdi
	call	printf

	# chama brk para obter valor atual do topo da heap
	movq	$12, %rax
	movq	$0, %rdi
	syscall
	movq	%rax, topoInicialHeap
	movq	%rax, brkAtual

	popq	%rbp
	ret

finalizaAlocador:
	pushq	%rbp
	movq	%rsp, %rbp

	# brk volta para topo inicial da heap
	movq	topoInicialHeap, %rdi
	movq	$12, %rax
	syscall
	movq	%rax, brkAtual

	popq	%rbp
	ret

liberaMem:
	# rax	-> valor de retorno
	# rbx	-> parametro
	# rcx	-> topo inicial da heap / atual bloco
	# rdx	-> brk atual
	# rsi	-> bloco para andar na heap
	# r8 	-> tamanho atual do bloco
	# r9	-> tamanho total dos blocos
	# r14	-> dados dos blocos
	# r15	-> contador
	pushq	%rbp
	movq	%rsp, %rbp
	
	# Aloca espaco na pilha para guardar os registradores volateis
	subq	$32, %rsp
	movq	%rbx, -8(%rbp)
	movq	%r14, -16(%rbp)
	movq	%r15, -24(%rbp)

	movq	topoInicialHeap, %rcx	# rcx recebe topo inicial da heap
	movq	brkAtual, %rdx	# rdx recebe o brk atual da heap
	movq	$0, %rax
	cmpq	%rcx, %rdx	# se brk == topo entao devolve 0 (sem alocacao)
	jle	retorno_libera

	# Libera memoria do bloco
	movq	%rdi, %rbx
	cmpq	%rbx, %rdx
	jle	retorno_libera	# se o endereco passado eh maior que brk atual
	cmpq	%rbx, %rcx
	jge	retorno_libera	# se o endereco passado eh menor que topo inicial heap

	subq	$16, %rbx
	movq	$0, (%rbx)
	movq	$1, %rax
	
	# Aqui percorre a heap achando blocos livres para juntar
	while_libera_1:
	cmpq	%rcx, %rdx
	je	retorno_libera	# enquanto topo != brk, continue o loop
	movq	$0, %r15
	movq	(%rcx), %r14
	cmpq	$0, %r14
	jne	if_atual_1
	movq	%rcx, %rsi
	addq	$8, %rsi
	movq	(%rsi), %r9
	addq	$8, %rsi
	addq	%r9, %rsi

	while_libera_2:
	cmpq	%rsi, %rdx
	je	fora_while_libera_2
	movq	(%rsi), %r14
	cmpq	$0, %r14
	je	se_valida_0
	addq	$8, %rcx
	jmp	atualiza_atual

	se_valida_0:
	addq	$1, %r15
	addq	$8, %rsi
	movq	(%rsi), %r8
	addq	%r8, %r9
	addq	$8, %rsi
	addq	%r8, %rsi
	jmp	while_libera_2

	if_atual_1:
	addq	$8, %rcx
	movq	(%rcx), %r9
	jmp	atualiza_atual

	fora_while_libera_2:
	addq	$8, %rcx

	atualiza_atual:
	shlq	$4, %r15
	addq	%r15, %r9
	movq	%r9, (%rcx)
	addq	$8, %rcx
	addq	%r9, %rcx
	jmp	while_libera_1

	retorno_libera:
	# Devolve os valores iniciais dos registradores volateis
	movq	-8(%rbp), %rbx
	movq	-16(%rbp), %r14
	movq	-24(%rbp), %r15
	addq	$32, %rsp

	popq	%rbp
	ret

alocaMem:
	# rbx	-> parametro
	# r8	-> tamanho do bloco anterior
	# r9	-> tamanho do bloco
	# r10	-> topo da heap
	# r11	-> inicio da heap
	# r12	-> brkAtual / endereco do bloco 
	# r13	-> resto dos bytes a ser alocado
	# r14	-> qtd_bytes
	# r15	-> indicador
	pushq	%rbp
	movq	%rsp, %rbp

	# Aloca espaco na pilha para guardar registradores volateis
	subq	$48, %rsp
	movq	%rbx, -8(%rbp)	
	movq	%r12, -16(%rbp)
	movq	%r13, -24(%rbp)
	movq	%r14, -32(%rbp)
	movq	%r15, -40(%rbp)

	# Teste se o valor passado eh negativo ou zero
	mov		%edi, %ebx
	cmpl	$0, %ebx
	jle	retorno_aloca
	movq	%rdi, %rbx
	
	# Iniciazao dos valores
	movq	$0, %r15
	movq	topoInicialHeap, %r11
	movq	brkAtual, %r10

	
	while_aloca:
	cmpq	%r11, %r10
	je	indicador_0	# enquanto topo != brk percorra achando o menor bloco (bestfit)
	cmpq	$0, (%r11)
	jne	validacao_1	# se o bit de validacao igual zero continua, se nao jump
	addq	$8, %r11
	movq	(%r11), %r9
	cmpq	%r9, %rbx
	jg	fora_if	# se o num_byte eh maior que o bloco achado jump
	cmpq	$0, %r15
	je	primeiro_bloco	# se eh o primeiro bloco achado jump, se nao continue
	cmpq	%r9, %r8
#	jg	fora_if	# se o tamanho do bloco atual eh maior que anterior continue, se nao jump
	jl	fora_if	# se o tamanho do bloco atual eh menor que anterior continue, se nao jump
	jmp	atualiza_info	# bloco atual eh menor que anterior, atualize as informacoes
	
	primeiro_bloco:
	movq	$1, %r15

	atualiza_info:
	movq	%r9, %r8
	movq	%r11, %r12
	subq	$8, %r12
#	jmp indicador_0	#first fit
	jmp	fora_if	#best fit
	
	validacao_1:
	# Se o bit de validacao eh 1
	addq	$8, %r11
	movq	(%r11), %r9
	
	fora_if:
	addq	$8, %r11
	addq	%r9, %r11
	jmp	while_aloca

	indicador_0:
	cmpq	$0, %r15
	jne	indicador_1	# se indicador eh 0 continue, se nao jump
	# Aqui faz o teto de (num_byte/4096)
	movq	%rbx, %r14
	# aloca 32
	addq	$48, %r14
	shrq	$5, %r14
	shlq	$5, %r14
	# aloca 4096
#	addq	$4096, %r14
#	shrq	$12, %r14
#	shlq	$12, %r14
	movq	brkAtual, %r12
	# Chamada syscall para atualizar o valor da heap
	movq	%r12, %rdi
	movq	$12, %rax
	addq	%r14, %rdi
	syscall
	movq	%rax, brkAtual
	# Pega o resto de num_bytes - tamanho do bloco
	movq	%r14, %r13
	subq	%rbx, %r13	# r13 tem o valor resto
	movq	$1, (%r12)
	addq	$8, %r12
	jmp	resto_32
	
	indicador_1:
	movq	$1, (%r12)
	addq	$8, %r12
	movq	(%r12), %r14
	movq	%r14, %r13
	subq	%rbx, %r13
	addq	$16, %r14
	addq	$16, %r13

	resto_32:
	cmpq	$32, %r13
	jg	resto_maior_32	# se resto maior que 32 bytes jump
	subq	$16, %r14
	movq	%r14, (%r12) 
	addq	$8, %r12
	movq	%r12, %rax
	jmp	retorno_aloca

	resto_maior_32:
	movq	%rbx, (%r12)
	addq	$8, %r12
	movq	%r12, %rax
	addq	%rbx, %r12
	movq	$0, (%r12)
	addq	$8, %r12
	subq	$32, %r13
	movq	%r13, (%r12)

	retorno_aloca:
	# Devolve os valores dos registradores volateis
	movq	-8(%rbp), %rbx
	movq	-16(%rbp), %r12
	movq	-24(%rbp), %r13
	movq	-32(%rbp), %r14
	movq	-40(%rbp), %r15
	addq	$48, %rsp

	popq	%rbp
	ret

imprimeMapa:
	# rbx	-> brkAtual
	# rdi	-> parametro para printf
	# r12	-> topoInicialHeap
	# r13	-> bit de validacao
	# r14	-> tamanho do bloco
	# r15	-> 16 / soma ou sub para printf

	pushq	%rbp
	movq	%rsp, %rbp

	# Aloca a pilha para guardar os registradores volateis
	subq	$48, %rsp
	movq	%rbx, -8(%rbp)	
	movq	%r12, -16(%rbp)
	movq	%r13, -24(%rbp)
	movq	%r14, -32(%rbp)
	movq	%r15, -40(%rbp)

	movq	topoInicialHeap, %r12
	movq	brkAtual, %rbx

	while_imprime:
	cmpq	%r12, %rbx
	je	retorno_imprime	# imprime enquanto topo != brk
	movq	(%r12), %r13	# sinalizador para saber qual bit de validacao
	addq	$8, %r12
	movq	(%r12), %r14
	addq	$8, %r12
	addq	%r14, %r12
	movq	$16, %r15

	while_imprime_16_carac:
	cmpq	$0, %r15
	je	fora_while_imprime_16_carac	# # para os primeiros 16 bytes e depois fora do loop
	subq	$1, %r15
	movq	$hash, %rdi
	call	printf
	jmp	while_imprime_16_carac	# loop

	fora_while_imprime_16_carac:
	cmpq	$0, %r13
	je	imprime_sub	# se bit == 0 imprime '-'
	movq	$soma, %r15
	jmp	while_imprime_soma_sub # se bit == 1 imprime '+'

	imprime_sub:
	movq	$sub, %r15

	while_imprime_soma_sub:
	cmpq	$0, %r14
	je	while_imprime	# para quando atinge o tamanho do bloco
	movq	%r15, %rdi
	call	printf
	subq	$1, %r14
	
	jmp	while_imprime_soma_sub

	retorno_imprime:
	movq	$espaco, %rdi
	call	printf
	# Devolvendo os dados iniciais dos registradores volateis
	movq	-8(%rbp), %rbx
	movq	-16(%rbp), %r12
	movq	-24(%rbp), %r13
	movq	-32(%rbp), %r14
	movq	-40(%rbp), %r15
	addq	$48, %rsp

	popq	%rbp
	ret

