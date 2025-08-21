section .rodata
    scanf_format db "%lld", 0
    printf_format db "%lld ", 0
section .bss
    row1 resq 3
    row2 resq 3
    row3 resq 3
section .data
    matr dq row1, row2, row3
section .text
global main
extern scanf, printf, putchar
main:
    enter 0, 0
    lea rdi, [matr]
    mov rsi, 3
    mov rdx, 3
    call read_matrix
    lea rdi, [matr]
    mov rsi, 3
    mov rdx, 3
    call print_matrix
    leave
    ret
;rdi - matr, rsi - m, rdx - n
read_matrix:
    enter 32, 0
    push r12
    push r13
    mov [rbp - 8], rdi; matr
    mov [rbp - 16], rsi; m
    mov [rbp - 24], rdx; n
    xor r12, r12; i
.main_cycle:
    cmp r12, [rbp - 16]
    jnl .end_main_cycle
    xor r13, r13; j
    mov rdi, [rbp - 8]
    mov rdi, [rdi + r12 * 8]
    mov [rbp - 32], rdi
.inner_cycle:
    cmp r13, [rbp - 24]
    jnl .end_inner_cycle
    lea rdi, [scanf_format]
    mov rsi, [rbp - 32]
    lea rsi, [rsi + r13 * 8]
    call scanf
    inc r13
    jmp .inner_cycle
.end_inner_cycle:
    inc r12
    jmp .main_cycle
.end_main_cycle:
    pop r13
    pop r12
    leave
    ret
;rdi - A, rsi - B, rdx - C, rcx - m, r8 - n, r9 - k
mul_matrix:
    enter 32, 0
    push r12 ; i
    push r13 ; j
    push r14 ; k

    xor r12, r12
.cycle1:
    cmp r12, rcx
    jnl .end1
    mov rax, [rdi + 8 * r12]
    mov [rbp - 8], rax; A[i]

    mov rax, [rdx + 8 *  r12]
    mov [rbp - 16], rax; C[i]
    xor r13, r13
.cycle2:
    cmp r13, r9
    jnl .end2

    mov rax, [rbp - 16]
    lea rax, [rax + 8 * r13]
    mov [rbp - 24], rax; &C[i][j]

    xor r10, r10; sum

    xor r14, r14
.cycle3:
    cmp r14, r8
    jnl .end3

    ; A[i][k]
    mov rax, [rbp - 8]
    mov rax, [rax + 8 * r14]

    mov [rbp - 32], rax; A[i][k]

    mov rax, [rsi + 8 * r14]
    mov rax, [rax + 8 * r13]
    
    imul rax, [rbp - 32]
    add r10, rax

    inc r14
    jmp .cycle3
.end3:
    mov rax, [rbp - 24]
    mov [rax], r10

    inc r13
    jmp .cycle2
.end2:
    inc r12
    jmp .cycle1
.end1:

    pop r14
    pop r13
    pop r12
    leave
    ret
