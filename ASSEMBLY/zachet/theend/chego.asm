section .note.GNU-stack noexec


section .rodata
    nullptr equ 0
    nullptr_sent dq 0
    print_frmt db "%s %lld %lld", 0
    
    DEF_SIZE dq 8
    DEF_SIZE_SENT dq 32

section .data
    size dq 0
    end dq 0
    size_str dq 0
    first dq 0

section .bss

    struc node
        data resb 64
        size_word resq 1
        index resq 1
        next resq 1
        first_letter resq 1
    endstruc

    struc list
        head resq 1
        cnt resq 1
    endstruc

section .text


global main
extern malloc
extern printf
extern putchar
extern realloc
extern free
extern getchar

;rdi rsi rdx rcx
; rdi - data ;rsi index ; rdx - size_word; rcx - first_letter
create_node:
    enter 0, 0
    sub rsp, 8; для выравнивания

    push rdi
    push rsi 
    push rdx
    push rcx

    mov rdi, node_size
    call malloc
    
    pop rcx
    pop rdx
    pop rsi
    pop rdi

    mov [rax + data], rdi
    mov [rax + index], rsi
    mov [rax + size_word], rdx
    mov [rax + first_letter], rcx
    mov qword [rax + next], nullptr

    leave
    ret

; void
create_list:
    enter 0, 0

    mov rdi, list_size
    call malloc

    mov qword [rax + head], nullptr
    mov qword [rax + cnt], 0

    leave
    ret


recur_push_back:
    enter 0, 0
    push rbx
    push r12
    push r13

    cmp rdi, nullptr
    je .finish

    mov rbx, rdi
    cmp qword [rbx], nullptr
    jne .non_empty
    
    mov rdi, rsi
    mov rsi, rdx
    mov rdx, rcx
    mov rcx, r8
    call create_node

    mov [rbx], rax
    jmp .finish


    cmp rdi, nullptr
    je .finish
    

.non_empty:
    mov rdi, [rdi]
    lea rdi, [rdi + next]
    call recur_push_back

.finish:
    pop r13
    pop r12
    pop rbx
    leave
    ret

; rdi - list
print_list_old:
    enter 0, 0
    push rbx

    cmp rdi, nullptr
    je .finish

    mov rbx, [rdi + head]
.cycle:
    cmp rbx, nullptr
    je .end

    mov rdi, print_frmt
    mov rsi, [rbx + data]
    mov rdx, [rbx + index]
    mov rcx, [rbx + size_word]
    call printf

    mov rbx, [rbx + next]

    mov rdi, `\n`
    call putchar
    jmp .cycle


.end:
    mov rdi, `\n`
    call putchar

.finish:
    pop rbx
    leave
    ret
global main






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
    
    cmp r12, [nullptr_sent]
    je .error_start

.cycle:
    xor rax, rax
    call getchar ;получаем символ
    mov r15, rax 

    cmp r13, 0
    je .first_letter

    cmp r15, 10
    je .end_cycle_all     ;проверка на остановку цикла
    cmp r15, 32
    je .end_cycle

    cmp r13, r14; проверка на заполненность
    je .realloc


    mov [r12 + r13], r15; word[i++] = c 
    inc r13

    jmp .cycle

.first_letter:
    mov [first], r15
    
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

    cmp r12, [nullptr_sent]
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

;r8 - size, r9 - cnt, r10 - **sent, r11 - *char, rbx - list
readsent:
    enter 0, 0
    push rbx
    mov rbx, rdi
    
    mov rdi, [DEF_SIZE_SENT]
    xor rax, rax
    call malloc

    mov r8, [DEF_SIZE_SENT]
    dec r8
    
    xor r9, r9
    lea r10, [rax]

    cmp r10, nullptr_sent
    je .error_start_sent

.cycle_sent:
    call readword


    push r8
    push r9
    push r10
    push r11
    push rax

    mov rdi, rbx
    mov rsi, rax
    mov rdx, r9
    mov rcx, [size]
    mov r8, [first]
    call recur_push_back

    pop rax
    pop r11
    pop r10
    pop r9
    pop r8
    

    cmp r9, r8
    je .realloc_sent

    mov [r10 + r9*8], rax
    inc r9
    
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

    cmp r10, nullptr_sent
    je .error_start_sent


.error_start_sent:
    mov rdi, r10
    call dealloc
    mov rax, -1

    leave
    ret



; r13 - i; r14 - adress; r12 - size_str





; sort_list(node **list)
;
;r15 - buf, r12 - head, r13 - head -> next, r14 - flag
sort_list_letter:
    enter 0, 0
    push rbx
    push r12
    push r13
    push r14
    push r15

    mov rbx, [rdi + head]    ; текущий узел
    cmp rbx, nullptr
    je .done_letter

.cycle1_sortletter:
    mov r12, rbx             
    mov r13, [r12 + next]    
    xor r14, r14             

    cmp r13, nullptr
    je .done_letter                

    .cycle2_sortletter:
        cmp r13, nullptr
        je .next

        mov r8, [r12 + first_letter]
        mov r9, [r13 + first_letter] ; tmp -> data[0] & tmp -> next -> data[0]
        cmp r8, r9
        jbe .no_swap             

    

        mov r8, [r12 + data]
        mov r9, [r12 + index]
        mov r10, [r12 + size_word]
        mov r11, [r12 + first_letter]


        mov r15, [r13 + data]
        mov [r12 + data], r15
        mov r15, [r13 + index]
        mov [r12 + index], r15
        mov r15, [r13 + size_word]
        mov [r12 + size_word], r15
         mov r15, [r13 + first_letter]
        mov [r12 + first_letter], r15


 
        mov [r13 + data], r8
        mov [r13 + index], r9
        mov [r13 + size_word], r10
        mov [r13 + first_letter], r11

        mov r14, 1             

    .no_swap:
        mov r12, [r12 + next]
        mov r13, [r12 + next]
        jmp .cycle2_sortletter

    .next:  
        cmp r14, 0
        je .done_letter
        mov rbx, [rdi + head]
        jmp .cycle1_sortletter

.done_letter:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    leave
    ret



; rdi - указатель на list
;r15 - buf, r12 - head, r13 - head -> next, r14 - flag
sort_list_size:
    enter 0, 0
    push rbx 
    push r12
    push r13
    push r14
    push r15

    mov rbx, [rdi + head]    ; сохр лист
    cmp rbx, nullptr
    je .done

.cycle1_sortsize:
    mov r12, rbx ; текущее             
    mov r13, [r12 + next] ; следующее   
    xor r14, r14             

    cmp r13, nullptr
    je .done                

    .cycle2_sortsize:
        cmp r13, nullptr
        je .next_iter

        mov r8, [r12 + size_word]
        mov r9, [r13 + size_word] ;сравниваем кол во слов
        cmp r8, r9
        jbe .no_swap             

        mov r8, [r12 + data]
        mov r9, [r12 + index] ; r8, r10 - данные у текущего
        mov r10, [r12 + size_word]


        mov r15, [r13 + data]
        mov [r12 + data], r15
        mov r15, [r13 + index] ;запись элементов вв след из текущего
        mov [r12 + index], r15
        mov r15, [r13 + size_word]
        mov [r12 + size_word], r15

 
        mov [r13 + data], r8
        mov [r13 + index], r9   ;do swap
        mov [r13 + size_word], r10

        mov r14, 1             

    .no_swap:
        mov r12, [r12 + next]
        mov r13, [r12 + next]
        jmp .cycle2_sortsize

    .next_iter:
        cmp r14, 0
        je .done

        mov rbx, [rdi + head]
        jmp .cycle1_sortsize

.done:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    leave
    ret





main:
    mov rbp, rsp; for correct debugging
    enter 8, 0
    push rbx
    push r12

    call create_list
    mov rbx, rax


    mov rdi, rbx
    call readsent


    

;    mov rdi, rbx
;    mov rsi, 5
;    mov rdx, 3
;    mov rcx, 4
;    call recur_push_back



    mov rdi, rbx
    call print_list_old


    mov rdi, rbx
    call sort_list_letter

    
    mov rdi, rbx
    call print_list_old

    pop rbx
    leave
    ret




