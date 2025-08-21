section .note.GNU-stack noexec

section .rodata
    DEF_SIZE dq 8
    DEF_SIZE_SENT dq 32
    nullptr dq 0


section .data
    size dq 0
    end dq 0
    fmt db "%d", 0
    fmtstr db "%s", 0 
    size_str dq 0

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
    
    
    push r8
    push r9
    push r10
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
    je .end_cycle_all     ;проверка на остановку цикла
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

    lea rax, [r12]
    mov [size], r13
    
   
    pop r15
    pop r14
    pop r13
    pop r12
    pop r10
    pop r9
    pop r8

    leave
    ret
    
.end_cycle_all: 
    mov byte [r12 + r13], 0

    lea rax, [r12]
    mov [size], r13
   
    mov byte [end], 1
    
   
    pop r15
    pop r14
    pop r13
    pop r12
    pop r10
    pop r9
    pop r8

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
    pop r10
    pop r9
    pop r8
    leave 
    ret


.error_cycle: 
    mov rax, -1

    pop r15
    pop r14
    pop r13
    pop r12
    pop r10
    pop r9
    pop r8
    leave 
    ret





;r8 - i, r9 - **sent
dealloc:
    enter 0, 0
    xor r8, r8
    lea r9, [rdi]

.cycle_dealloc:
    cmp byte [r9 + r8], 0
    je .end_cycle_dealloc

    lea rdi, [r9 + r8]
    call free
    inc r8

    jmp .cycle_dealloc

.end_cycle_dealloc:
    lea rdi, [r9]
    call free

    leave
    ret

;r8 - size, r9 - cnt, r10 - **sent, r11 - *char
readsent:
    enter 0, 0

    mov rdi, [DEF_SIZE_SENT]
    xor rax, rax
    call malloc


    mov r8, [DEF_SIZE_SENT]
    dec r8
    
    xor r9, r9
    lea r10, [rax]

    cmp r10, nullptr
    je .error_start_sent

.cycle_sent:
    call readword

    cmp r9, r8
    je .realloc_sent

    mov [r10 + r9*8], rax
    inc r9
    
;    push r8
;    push r9
;    mov r9, [end]
;    mov r8, [size]
;    lea r11, [rax]
;    cmp qword [r11 + r8*8], r9
;    jne .end_cycle_sent
;    pop r9
;    pop r8
    push r8
    push r9
    mov r8 , 0
    mov r9, [end]
    cmp r8, r9
    pop r9
    pop r8
    jne .end_cycle_sent

    jmp .cycle_sent

.end_cycle_sent: 
    
    mov byte [r10 + r9], 0
    mov [size_str], r9
    lea rax, [r10]
    
    leave
    ret


.realloc_sent:
    add r8, [DEF_SIZE_SENT]

    mov rdi, r10
    mov rsi, r8
    xor rax, rax
    call realloc
    lea r10, [rax]

    cmp r10, nullptr
    je .error_start_sent


.error_start_sent:
    mov rdi, r10
    call dealloc
    mov rax, -1

    leave
    ret



; r13 - i; r14 - adress; r12 - size_str
print_str: 
    enter 0, 0
    
    mov r12, [size_str]
    mov r14, rax

.print_loop:
    if



main:
    mov rbp, rsp; for correct debugging
    enter 8, 0
    call readsent
    
    xor r13, r13
    call print_str

    mov rdi, fmtstr
    mov rsi, rax
    xor rax, rax
    call printf

 ;   mov rdi, fmt
;    mov rsi, rax
;    xor rax, rax
;    call printf

    leave 
    ret
; список слов, в элементе храниться - само слово, порядковый номер в последовательности
; количество букв 

;Задачи
;вывод хотя бы напиши
;Отсортировать слова в массиве или списке по фалфавиту
; соритровка элементов списка по значению кол ва слов
; хранить номер в исходной последовательности 