section .note.GNU-stack noexec

section .rodata
    DEF_SIZE dq 8
    probel db " "
    perrenos db "\n"
    nullptr dq 0


section .data
    fmt db "%d", 0 

section .text


global main
extern malloc 
extern realloc 
extern getchar
extern free
extern printf 

; je если равно
; r14 - default, r12 - adress, r13 - i(cnt), r15 - c 
readword:
    enter 0, 0 

    push r12 ; адресс
    push r13 ; cnt  
    push r14 ; def_size
    push r15 ; char c 


    mov rdi, [DEF_SIZE]
    xor rax, rax
    call malloc 


    lea r12, [rax]
    xor r13, r13
    mov r14, 8
    xor r15, r15
    
    cmp r12, [nullptr]
    je .error_start

.cycle:
    xor rax, rax
    call getchar ;получаем символ
    mov r15, rax 

    cmp r15, 10
    je .end_cycle      ;проверка на остановку цикла
    cmp r15, 32
    je .end_cycle

    cmp r13, r14; проверка на заполненность
    je .realloc


    mov [r12 + r13], r15; word[i++] = c 
    inc r13

    jmp .cycle


.realloc:
    add r14, [DEF_SIZE]

    mov rdi, r12
    mov rsi, r14 ;подготовка к realloc
    xor rax, rax
    call realloc

    mov r12, rax

    cmp r12, [nullptr]
    je .error_cycle

    mov [r12 + r13], r15 
    inc r13

    jmp .cycle 


.end_cycle: 
    mov byte [r12 + r13], 0

    mov rax, r13
    
    
    pop r15
    pop r14
    pop r13
    pop r12

    leave
    ret

.error_start: 
    mov rax, -1
    lea rdi, [r12]    
    call free

    pop r15
    pop r14
    pop r13
    pop r12
    leave 
    ret


.error_cycle: 
    mov rax, -1

    pop r15
    pop r14
    pop r13
    pop r12
    leave 
    ret




main:
    mov rbp, rsp; for correct debugging
    enter 8, 0
    call readword

    mov rdi, fmt
    mov rsi, rax
    xor rax, rax
    call printf

    leave 
    ret

;Зачет
;1) Написать 2 функции, первая считывает посимвольно срочку, 
;до пробела или до символа новой строчки, 
;с возможностью динамического расширения,
;вторая функция вводит слова, ввод слов заканчивается символом новой строки. 
;Функция считывания слов вызывают функцию считывания одного слова