section .note.GNU-stack noexec


section .data
    input_vector dd 1, 2, 3, 4, 5, 6, 7, 8
    mask dd 1

section .bss

    buffer_input resq 1
    buffer_output resq 1

section .text

global main
extern scanf

; ymm0 - vec
vector:
    enter 0, 0

    vmovss xmm1, [mask]
    vpermilps ymm1, ymm1, 0; маска

    vpxor ymm3, ymm3, ymm3

    vpand ymm2, ymm0, ymm1 ; получаем маску
    vblendvps ymm4, ymm0, ymm3, ymm2 ; здесь четные
    vblendvps ymm5, ymm3, ymm0, ymm2 ; здесь нечетные

    

    mov rdi, ymm0
    mov rsi, ymm2
    mov rbx, ymm3
    xor r8, r8

    .cycle_chet:
        cmp r8, 8
        jge .end_cycle
        
        vmovss xmm0, [rdi + 4 * r8]
        vmovss xmm1, [rsi + 4 * r8]
        cmp xmm0, 1
        je .chetnoe

        mov rcx, r9

        vpinsrd xmm2, ymm0, xmm0, rcx
        vinserti128 ymm3, ymm0, xmm2, 0

        inc r8
        inc r9
        jmp .cycle_chet
    .chetnoe:
        inc r8
        jmp .cycle_chet
    .end_cycle:
        xor r8, r8
        jmp .cycle_nechet

    .cycle_nechet:
        cmp r8, 8
        jge .end_cycle_nechet
        
        vmovss xmm0, [rdi + 4 * r8]
        vmovss xmm1, [rsi + 4 * r8]
        cmp xmm0, 0
        je .nechet

        vpinsrd xmm2, xmm1, xmm0, r9
        vinserti128 ymm3, ymm0, xmm2, 1

        inc r8
        inc r9
    .nechet:
        inc r8
        jmp .cycle_chet

    .end_cycle_nechet:
        leave
        ret


main:
    enter 0, 0

    vmovdqa ymm0, [input_vector]

    vmovdqa ymm1, [mask]



    leave 
    ret


find:
    vpmovdqu ymm0, [input_vector]

    vpbroadcast ymm1, [one]
    vpand ymm2, ymm0, ymm1

    vpxor ymm4, ymm4 , ymm4
    vpcmpeqd ymm3, ymm2, ymm4
    vmovmskps eax, ymm3

    xor r8, r8
    mov r9d, eax
.loop:
    cmp r8, 8
    je. end_loop

    

    inc r8
    jmp .loop
.end_loop:

    vpcmp
    vmovmskps