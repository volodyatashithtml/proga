section .note.GNU-stack noexec


section .rodata
    nullptr equ 0
    print_frmt db "%lld ", 0

section .data

section .bss

    struc node
        data resq 1
        next resq 1
    endstruc

    struc list
        head resq 1
        tail resq 1
        cnt resq 1
    endstruc

section .text

extern malloc
extern printf
extern putchar

; rdi - data
create_node:
    enter 0, 0
    sub rsp, 8; для выравнивания

    push rdi
    mov rdi,  node_size
    call malloc
    pop rdi
    mov [rax + data], rdi
    mov qword [rax + next], nullptr

    leave
    ret

; void
create_list:
    enter 0, 0

    mov rdi, list_size
    call malloc

    mov qword [rax + head], nullptr
    mov qword [rax + tail], nullptr
    mov qword [rax + cnt], 0

    leave
    ret

; rdi - list, rsi - data
push_back:
    enter 0, 0

    cmp rdi, nullptr
    je .finish

    push rdi
    push rsi

    mov rdi, rsi
    call create_node
    pop rsi
    pop rdi

    cmp qword [rdi + head], nullptr
    jne .non_empty
        mov [rdi + head], rax
        jmp .end
    .non_empty:
        mov rdx, [rdi + tail]
        mov [rdx+ next], rax
.end:
    mov [rdi + tail], rax
    inc qword[rdi + cnt]
    leave
    ret
.finish:
    mov rax, nullptr
    leave
    ret

; rdi - list
print_list:
    enter 8, 0
    push rbx

    cmp rdi, nullptr
    je .finish

    mov rbx, [rdi + head]
.cycle:
    cmp rbx, nullptr
    je .end

    lea rdi, [print_frmt]
    mov rsi, [rbx + data]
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

; rdi - head**, rsi - data
recur_push_back:
    enter 0, 0
    push rbx

    cmp rdi, nullptr
    je .finish

    mov rbx, rdi
    cmp qword [rbx], nullptr
    jne .non_empty
    
    mov rdi, rsi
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

global main
main:
    enter 8, 0
    push rbx

    call create_list
    mov rbx, rax

    mov rdi, rbx
    mov rsi, 4
    call recur_push_back

    mov rdi, rbx
    mov rsi, -5
    call recur_push_back

    mov rdi, rbx
    mov rsi, 10
    call recur_push_back

    mov rdi, rbx
    call print_list

    pop rbx
    leave
    ret




