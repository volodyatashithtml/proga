section .note.GNU-stack noexec
 

section .data
    num dq 0.0
    one dq 1.0
    two dq 2.0
    three dq 3.0
    format_scan db "%lf", 0
    format_print db "result: %.3f", 10, 0


section .bss
    result resq 1

section .text
global main
extern printf
extern scanf

; ln(1 + x) = x - x^2/2 + x^3/3
; int log(float num)
; x - xmm0, sum - xmm1, x^2 = xmm2 
log:
    enter 8, 0
    
    movsd xmm0, [num]
    subsd xmm0, qword [one]
    movsd [rbp - 8], xmm0; сохраняем x

    movsd xmm1, xmm0; sum = x


    mulsd xmm0, xmm0; x^2
    movsd xmm2, xmm0; сохр в регистр

    divsd xmm0, [two]; x^2/2
    subsd xmm1, xmm0; sum = x - x^2/2

    movsd xmm0, [rbp - 8]; вернули x
    mulsd xmm2, xmm0; x^3
    divsd xmm2, [three]; x^3/3

    addsd xmm1, xmm2; sum = x - x^2/2 + x^3/3
    movsd [result], xmm1
    leave 
    ret
    

main:
    enter 0, 0

    mov rdi, format_scan
    mov rsi, num
    xor rax, rax
    call scanf

    call log




    mov rdi, format_print
    movsd xmm0, [result]
    mov rax, 1
    call printf

    leave
    ret
