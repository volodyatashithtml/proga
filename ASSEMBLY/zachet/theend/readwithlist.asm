section .note.GNU-stack noexec

section .rodata
    nullptr equ 0
    print_frmt db "%s %lld %lld", 0
    DEF_SIZE dq 8
    DEF_SIZE_SENT dq 32

section .data
    size_w dq 0
    end dq 0
    fmt db "%d", 0
    fmtstr db "%s", 0 
    size_str dq 0

section .bss

    struc node
        data resb 1
        size_word resq 1
        index resq 1
        next resq 1
    endstruc

    struc list
        head resq 1
        cnt resq 1
    endstruc

section .text

extern malloc
extern printf
extern putchar
extern realloc 
extern getchar
extern free
global main
;rdi rsi rdx rcx
; rdi - data ;rsi index ; rdx - size_word


;section list
create_node:
    enter 0, 0
    sub rsp, 8; для выравнивания

    push rdi
    push rsi 
    push rdx

    mov rdi, node_size
    call malloc

    pop rdx
    pop rsi
    pop rdi

    mov [rax + data], rdi
    mov [rax + index], rsi
    mov [rax + size_word], rdx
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

; rdi - list, rsi - data, rdx - index, rcx - size_word
push_back:
    enter 0, 0

    cmp rdi, nullptr
    je .finish

    push rdi
    push rsi
    push rdx
    push rcx

    mov rdi, rsi
    mov rsi, rdx
    mov rdx, rcx
    call create_node

    pop rcx
    pop rdx
    pop rsi
    pop rdi

    cmp qword [rdi + head], nullptr
    jne .non_empty
        mov [rdi + head], rax
        jmp .end
    .non_empty:
        mov r8, [rdi + head]
        mov [r8 + next], rax
.end:
    inc qword[rdi + cnt]
    leave
    ret
.finish:
    mov rax, nullptr
    leave
    ret

; rdi - list
print_list:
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
    jmp .cycle
.end:
    mov rdi, `\n`
    call putchar

.finish:
    pop rbx
    leave
    ret

; rdi - head**, rsi - data, rdx - index, rcx - size_word
recur_push_back:
    enter 0, 0
    push rbx

    cmp rdi, nullptr
    je .finish

    mov rbx, rdi
    cmp qword [rbx], nullptr
    jne .non_empty
    
    mov rdi, rsi
    mov rsi, rdx
    mov rdx, rcx
    call create_node

    mov [rbx], rax
    jmp .finish

.non_empty:

    mov rdi, [rdi]
    lea rdi, [rdi + next]
    call recur_push_back

.finish:
    pop rbx
    leave
    ret



;section readword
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
    mov [size_w], r13
    
   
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
    mov [size_w], r13
   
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

;r8 - size, r9 - cnt, r10 - **sent, r11 - *char, **l - r
readsent:
    enter 0, 0

    push rdi ; сохраняем ссылку на лист

    mov rdi, [DEF_SIZE_SENT]
    xor rax, rax
    call malloc

    pop rdi ; ыозращаем ссылку на лист

    mov r8, [DEF_SIZE_SENT]
    dec r8
    
    xor r9, r9
    lea r10, [rax]

    cmp r10, nullptr
    je .error_start_sent

.cycle_sent:
    call readword

    mov rdi, rdi
    mov rsi, rax
    mov rdx, r9
    mov rcx, [size_w]
    call recur_push_back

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



main:
    enter 0, 0
    push rbx
    push r12



    call create_list
    mov rbx, rax



    mov rdi, rbx 
    call readsent

    

    ;mov rdi, rbx
   ; mov rsi, 5
  ;  mov rdx, 3
 ;   mov rcx, 4
;    call recur_push_back


    mov rdi, rbx
    call print_list

    pop rbx
    leave
    ret




