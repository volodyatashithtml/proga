section .note.GNU-stack noexec

;  Дан массив вещественных чисел
;
; Посчитать кол-во знакопеременных участков
;
;
;   ln(sin(x^2 + y^2)) + 2cos(e^(x + y))    
;        
;    
;   (-1.0, 2.0. 3.0)
;    


section .data
    scan_int db "%d", 0
    scan_float db "%lf", 0
    fmt db "%d", 10, 0
    ;array_size dq 4
    ;array dq -1.0, -1.0, 2.0, -4.0

section .bss
    array_size resq 1
    array resq 100

section .text


global main
extern printf
extern scanf

;rbx - 
scan_array:
    enter 0, 0
    push rbx
    push r12

    mov rbx, rdi ;закидываю массив
    xor r12, r12 ; i

    .scan_cycle:
        cmp r12, [array_size]
        jge .scan_end


        mov rdi, scan_float
        lea rsi, [rbx + r12*8]
        xor rax, rax
        call scanf

        inc r12
        jmp .scan_cycle
    .scan_end:
        pop r12
        pop rbx
        leave 
        ret


;rdi - array
;r8 - cnt, r9 - i, r10 - i + 1, r11 - array_size
znak_per:
    enter 0, 0
    push rbx

    mov rbx, rdi
    mov r11, [array_size]
    xor r9, r9 ; i
    xor r8, r8 ; cnt

    .loop:
        mov r10, r9
        inc r10
        cmp r10, r11    ; i+1 < arr_size
        jge .end_loop

        movsd xmm0, [rbx + r9*8] 
        movsd xmm1, [rbx + r10*8]
        mulsd xmm0, xmm1
        xorpd xmm2, xmm2         ; arr[i] * arr[i + 1] >= 0?
        comisd xmm0, xmm2
        jnb .no_change 

        inc r8
        .no_change:
            inc r9
            jmp .loop

    .end_loop:
        mov rdi, fmt
        mov rsi, r8
        xor rax, rax
        call printf
    
        pop rbx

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