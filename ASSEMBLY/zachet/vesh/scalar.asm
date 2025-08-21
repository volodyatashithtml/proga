; x1*x2 + y1*y2 + ...

section .note.GNU-stack noexec

section .data
    vec1 dd 1,2,3,4,5,6,7,3
    vec2 dd 4,2,4,6,2,1,4,2
    fmt db "%f", 0

section .text



global main

extern printf
; rdi - adress ymm0, rsi - adress ymm1, r8 - i
scalar:
    enter 0, 0
    xor r8, r8
    xor r9, r9
    vmovups ymm0, [vec1]
    vmovups ymm1, [vec2]
    vmulps ymm2, ymm0, ymm1

    vextractf128 xmm1, ymm2, 1
    vaddps xmm0, xmm0, xmm1

    vpermilps xmm1, xmm0, 0b00001110
    vaddps xmm0, xmm0, xmm1

    vpermilps xmm1, xmm0, 0b00000001
    vaddps xmm0, xmm0, xmm1    


    leave
    ret


main:
    enter 0, 0


    call scalar 

    mov rdi, fmt
    movsd xmm0, xmm0
    mov rax, 1
    call printf


    leave 
    ret


