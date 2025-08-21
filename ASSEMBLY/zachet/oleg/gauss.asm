section .note.GNU-stack noexec

section .rodata
	nullptr equ 0
	frmt db "%.1f ", 0
section .text

;print
extern printf
extern putchar
;generation
extern srand
extern time
;dinamic memory
extern malloc
extern free

global print
global min_colum
global change_lines
global gauss


;rdi - float **matrix
;rsi - size_t line_size
;rdx - size_t colum_pos
min_colum:
	enter 0, 0

	test rdi, rdi
	jz .error

	mov rax, rdx
	mov rcx, rdx
.loop:
	cmp rcx, rsi
	je .end_loop
	
	mov r8, [rdi + 8 * rcx]
	movss xmm0, [r8 + 4 * rdx]

	mov r9, [rdi + 8 * rax]
	movss xmm1, [r9 + 4 * rdx]
	
	cmpltss xmm0, xmm1
	movq r10, xmm0
 
	test r10, r10	
	jz .max

	mov rax, rcx

.max:	
	inc rcx
	jmp .loop
.end_loop:
	leave
	ret
.error:
	xor rax, rax
	leave
	ret



;rdi - float **matrix
;rsi - size_t line_from
;rdx - size_t line_to
;rcx - size_t colum_start
;r8 - size_t colum_end
change_lines:
	enter 0, 0

	test rdi, rdi
	jz .error
.loop:
	cmp rcx, r8
	je .end_loop
	
	
	mov r9, [rdi + 8 * rsi]
	movss xmm0, [r9 + 4 * rcx]
	mov r10, [rdi + 8 * rdx]
	movss xmm1, [r10 + 4 * rcx]

	movss [r9 + 4 * rcx], xmm1
	movss [r10 + 4 * rcx], xmm0

	inc rcx	
	jmp .loop
.end_loop:
	leave
	ret
.error:
	xor rax, rax
	leave
	ret


;rdi - float **matrix
;rsi - size_t n
;rdx - size_t m 
print:
	enter 32, 0
	
	test rdi, rdi
	jz .error
	
	push rbx
	push r12
	xor rbx, rbx
	mov [rbp - 8], rsi
	mov [rbp - 16], rdx
	mov [rbp - 24], rdi

.loop1:
	cmp rbx, [rbp - 8]
	je .end_loop1
	xor r12, r12
.loop2:
	cmp r12, [rbp - 16]
	je .end_loop2


	lea rdi, [frmt]
	mov rsi, [rbp - 24]
	mov rsi, [rsi + 8 * rbx]
	movss xmm0, [rsi + 4 * r12]
	cvtss2sd xmm0, xmm0
	
	call printf

	inc r12
	jmp .loop2
.end_loop2:
	
	mov rdi, `\n`
	call putchar
	
	inc rbx
	jmp .loop1
.end_loop1:
	pop r12
	pop rbx
	leave
	ret
.error:
	xor rax, rax
	leave
	ret


;rdi - float **matrix
;rsi - size_t n
clean:
	enter 24, 0

	test rdi, rdi
	jz .error

	mov [rbp - 8], rdi
	mov [rbp - 16], rsi
	push rbx
	xor rbx, rbx
.loop:
	cmp rbx, [rbp - 16]
	je .end_loop

	mov rdi, [rbp - 8]
	mov rdi, [rdi + 8 * rbx]
	call free

	inc rbx
	jmp .loop
.end_loop:
	mov rdi, [rbp - 8]
	call free

	pop rbx
	leave
	ret
.error:
	xor rax, rax
	leave
	ret


; rdi - float** matrix
; rsi - size_t n
; rdx - size_t m
gauss:
	enter 32, 0
	push rbx
	push r12

	test rdi, rdi
	jz .error
	test rsi, rsi
	jz .error
	test rdx, rdx
	jz .error
	
	mov r8, rdx
	and r8, -8

	mov [rbp - 8], rdi
	mov [rbp - 16], rsi
	mov [rbp - 24], rdx
	mov [rbp - 32], r8
	xor rbx, rbx
.loop1:
	cmp rbx, [rbp - 16]
	je .end_loop1
	
	mov rdi, [rbp - 8]
	mov rsi, [rbp - 24]
	mov rdx, rbx
	call min_colum
	
	mov rdi, [rbp - 8]
	mov rsi, rbx
	mov rdx, rax
	mov rcx, rbx
	mov r8, [rbp - 24]
	call change_lines

	mov r12, rbx
	inc r12
	.loop2:
		cmp r12, [rbp - 16]
		je .end_loop2

		mov rdi, [rbp - 8]
		mov rsi, [rdi + 8 * r12]
		movss xmm0, [rsi + 4 * rbx] ;arr[j][i]

		xorps xmm1, xmm1
		subss xmm1, xmm0
	
		mov rsi, [rdi + 8 * rbx]
		movss xmm0, [rsi + 4 * rbx] ;arr[i][i]
		
		divss xmm1, xmm0
		
		mov r8, rbx ; r8 = k
		mov r9, [rbp - 24]
		sub r9, 8
		.loop3:
			cmp r8, r9
			jnl .tail_loop3

			mov rsi, [rdi + 8 * r12]
			vmovups ymm2, [rsi + 4 * r8] ;arr[j][k]

			mov rsi, [rdi + 8 * rbx]
			vmovups ymm3, [rsi + 4 * r8] ;arr[i][k]
	
			vbroadcastss ymm4, xmm1
			vmulps ymm3, ymm3, ymm4

			vaddps ymm2, ymm2, ymm3
			
			mov rsi, [rdi + 8 * r12]
			vmovups [rsi + 4 * r8], ymm2

			add r8, 8
			jmp .loop3
		
		.tail_loop3:
			cmp r8, [rbp - 24]
			je .end_loop3

			mov rsi, [rdi + 8 * r12]
			movss xmm2, [rsi + 4 * r8]
			
			mov rsi, [rdi + 8 * rbx]
			movss xmm3, [rsi + 4 * r8]

			mulss xmm3, xmm1
			addss xmm2, xmm3
			
			mov rsi, [rdi + 8 * r12]
			movss [rsi + 4 * r8], xmm2

			inc r8
			jmp .tail_loop3
		.end_loop3:
			inc r12
			jmp .loop2

	.end_loop2:
	inc rbx
	jmp .loop1	
.end_loop1:

	pop r12
	pop rbx
	leave
	ret
.error:
	pop r12
	pop rbx

	xor rax, rax
	leave
	ret



