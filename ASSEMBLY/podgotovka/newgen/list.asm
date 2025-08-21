section .note.GNU-stack noexec

section .rodata
    DEF_SIZE dq 8
    DEF_SIZE_SENT dq 32
    nullptr dq 0
    nullptr_list equ 0


section .data
    size dq 0
    end dq 0
    print_frmt db "%s %d %d", 0
    size_str dq 0
    nd_cnt dq 24


section .bss
    struc node
        data resb 64
        word_count resq 1
        index resq 1
        next resq 1
    endstruc


section .text


global main
extern malloc 
extern realloc 
extern getchar
extern free
extern printf 
extern putchar

;node* create_node(char *data, int index)
; rdi - char*data, rsi - index
; r8 - size_word
; r9 - [rax + data]
create_node:
    enter 0, 0

    push rdi

    mov rdi, [nd_cnt]
    call malloc
    pop rdi

    mov qword [rax + data], data

    xor r8, r8
    mov r9, [rax + data]

    .cycle_create:
        cmp qword [r9 + r8], 0
        je .end_cycle_create
        inc r8
        jmp .cycle_create
    .end_cycle_create:
        mov [rax + word_count], r8
        mov [rax + index], rsi
        mov qword [rax + next], nullptr_list

        leave
        ret


;node *push_back(node *head, char *data, int index)
;r8 - new_node, r9 - tmp, r10 - new node

push_back:
    enter 0, 0
    push rdi
    push rsi

    mov rdi, rsi
    mov rsi, rdx
    call create_node
    pop rsi
    pop rdi

    cmp rdi, nullptr
    je .first_end_push
    mov r10, rax

    lea r9, [rdi]

    .cycle_push:
        cmp qword [r9 + next], nullptr_list
        je .end_cycle_push

        mov r9, [r9 + next]

    .end_cycle_push:
        mov [r9 + next], r10
        mov rax, rdi
        leave
        ret

.first_end_push:
    leave
    ret


;int menshe_nodes(node* left, node *right)
;r8 - i, r9 - left->data[i], r10 - right->data[i],
;r11, r12
menshe_nodes:
    enter 0, 0
    push r12

    cmp rdi, nullptr_list
    je .menshe_dosrok
    xor r8, r8

    mov r9, [rdi + data]; left i
    mov r10, [rsi + data]; 

    .cycle_menshe:
        cmp byte [r9 + r8], 0
        je .next_iter
        cmp byte [r10 + r8], 0
        je .next_iter

        mov al, byte [r9 + r8]
        mov bl, byte [r10 + r8]

        cmp bl, al
        ja .right_bolshe
        cmp al, bl
        ja .left_bolshe

        inc r8
        jmp .cycle_menshe
    
    .right_bolshe:
        pop r12
        mov rax, 1
        leave
        ret
    .left_bolshe:
        pop r12
        mov rax, 0
        leave
        ret
    .next_iter:
        jmp .cycle_menshe


.menshe_dosrok:
    pop r12
    mov rax, 1
    leave
    ret

;rdi - node
print_list:
    enter 0, 0
    push rbx

    cmp rdi, nullptr_list
    je .finish

    mov rbx, rdi

.cycle:
    cmp rbx, nullptr_list
    je .end

    mov rdi, print_frmt
    mov rsi, [rbx + data]
    mov rdx, [rbx + word_count]
    mov rcx, [rbx + index]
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

;insert(node **before, node **new)
; r8 - before, r9 - new
insert:
    cmp rdi, nullptr_list
    je .true_insert

    mov r8, rdi
    mov r9, rsi

    push r9

    mov r9, [r9 + next]
    mov r8, [r8 + next]
    mov r9 ,r8

    pop r9
    mov r8, r9
    leave
    ret

.true_insert:
    mov rdi, rsi
    leave
    ret


;createlist(char **sent)
;r8 - head
; r9 - i
;r10 - cure
; r11 - ptr
create_list:
    mov r8, nullptr_list
    xor r9, r9


    .cycle_create_list:

        cmp qword [rdi + r9], nullptr
        je .end_cycle_create_list

        push rdi
        mov rdi, [rdi + r9]
        mov rsi, r9
        xor rax, rax
        call create_node
        pop rdi
        mov r10, rax

        lea r11, [r8]

        .cycle2_create_list:
            cmp r11, nullptr_list
            je .next_iter_list

            push rdi
            
            mov rdi, r10
            lea rsi, [r11]
            xor rax, rax
            call menshe_nodes

            cmp rax, 1
            je .end_cycle2_create_list

            mov r11, [r11 + next]
            jmp .cycle2_create_list

        .next_iter_list:
            jmp .cycle2_create_list

        .end_cycle2_create_list:
            mov [r10+next], r11
            mov r11, r10

            jmp .cycle_create_list

    .end_cycle_create_list:
        mov rax, r8
        leave
        ret



main:
    mov rbp, rsp; for correct debugging
    enter 8, 0
    push rbx
    call readsent
    
    mov rdi, rax
    xor rax, rax
    call create_list
    mov rbx, rax ; 


    mov rdi, rbx
    call print_list

    pop rbx
    leave 
    ret