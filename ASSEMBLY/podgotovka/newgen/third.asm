section .note.GNU-stack noexec


section .data
    x dq 1.0
    y dq 2.0
    fmt db "f(%f, %f) = %f", 10, 0

section .text
    global main
    extern printf, sin, log, exp, cos

main:
    push rbp
    mov rbp, rsp

    movsd xmm0, [x]
    mulsd xmm0, xmm0
    movsd xmm1, [y]
    mulsd xmm1, xmm1
    addsd xmm0, xmm1

    call sin
    movsd xmm2, xmm0

    movsd xmm0, xmm2
    call log
    movsd xmm3, xmm0

    movsd xmm0, [x]
    addsd xmm0, [y]

    call exp
    movsd xmm4, xmm0

    movsd xmm0, xmm4
    call cos
    addsd xmm0, xmm0

    addsd xmm0, xmm3

    mov rdi, fmt
    movsd xmm1, [x]
    movsd xmm2, [y]
    mov rax, 1
    call printf

    mov rsp, rbp
    pop rbp
    xor eax, eax
    ret