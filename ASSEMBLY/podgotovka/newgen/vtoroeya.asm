section .note.GNU-stack noexec


section .data
    scan_int db "%d", 0
    scan_float db "%f", 0

section .bss
    array_size resq 1
    array resq 100

section .text


global main
extern printf
extern scanf



scan_array:
    enter 0, 0
    push rdi
    push rbx

    xor rbx, rbx
    .scan_cycle:
        cmp rbx, [array_size]
        jge .scan_end
        mov r12, rdi
        
        mov rdi, scan_float
        mov rsi, r12
        xor rax, rax
        call scanf


        mov r12, [r12 + 8]

        inc rbx
        jmp .scan_cycle
    .scan_end:
        pop rbx
        pop rdi
        leave 
        ret

;r8 - cnt uchastkov, r9 - i, r10 - кол во
znak_per:
    enter 0, 0

    xor r8, r8
    xor r9, r9

    mov r10, [array_size]
    dec r10

    mov r12, rdi

    .cycle_shet:
        cmp r9, r10
        jge .cycle_shet_end

        movsd xmm0, [r12]
        movsd xmm1, [r12 + 8]
        mulsd xmm0, xmm1
        xorpd xmm2, xmm2
        comisd xmm0, xmm2
        jae .no_change

        inc r9
        inc r8

    .no_change:
        add r12, 8
        inc r9
        jmp .cycle_shet
    
    .cycle_shet_end:
        mov rdi, scan_int
        mov rsi, r8
        xor rax, rax
        call printf


    leave
    ret


main:
    enter 0, 0

    mov rdi, scan_int
    mov rsi, array_size ;размер массива 
    xor rax, rax
    call scanf

    mov rdi, array
    call scan_array


    mov rdi, array
    call znak_per



    leave
    ret