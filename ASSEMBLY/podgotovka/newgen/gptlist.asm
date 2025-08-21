section .note.GNU-stack noexec nowrite

section .rodata
    print_fmt db "%s %d %d", 10, 0     ; строка форматирования для printf

section .data
    DEF_SIZE dq 8
    DEF_SIZE_SENT dq 32
    nullptr dq 0
    end dq 0
    size dq 0
    size_str dq 0
    nd_cnt dq 24                      ; Размер структуры node в байтах

section .bss
; структура node:
;   data:        8 байт (указатель на строку)
;   word_count:  8 байт
;   index:       8 байт
;   next:        8 байт
; размер: 32 байта
node_data:      equ 0
node_word_cnt:  equ 8
node_index:     equ 16
node_next:      equ 24

section .text

global main
extern malloc, realloc, free, getchar, printf, putchar

; --- create_node(char* data, int index) ---
create_node:
    enter 0, 0
    push rdi             ; сохранить data

    mov rdi, [nd_cnt]
    call malloc          ; rax = malloc(24)
    pop rdi              ; восстановить data

    mov [rax + node_data], rdi
    xor r8, r8
.count_loop:
    cmp byte [rdi + r8], 0
    je .count_done
    inc r8
    jmp .count_loop
.count_done:
    mov [rax + node_word_cnt], r8
    mov [rax + node_index], rsi
    mov qword [rax + node_next], 0

    leave
    ret

; --- push_back(node* head, char* data, int index) ---
push_back:
    enter 0, 0
    push rdi
    push rsi

    mov rdi, rsi
    mov rsi, rdx
    call create_node
    mov r10, rax          ; new node
    pop rsi
    pop rdi

    cmp rdi, 0
    je .first_node
    mov r9, rdi
.traverse:
    mov rax, [r9 + node_next]
    cmp rax, 0
    je .append
    mov r9, rax
    jmp .traverse
.append:
    mov [r9 + node_next], r10
    mov rax, rdi
    leave
    ret
.first_node:
    mov rax, r10
    leave
    ret

; --- int menshe_nodes(node* left, node* right) ---
menshe_nodes:
    enter 0, 0
    xor r8, r8
    mov r9, [rdi + node_data]
    mov r10, [rsi + node_data]
.loop:
    mov al, byte [r9 + r8]
    mov bl, byte [r10 + r8]
    cmp al, 0
    je .right_greater
    cmp bl, 0
    je .left_greater
    cmp al, bl
    jb .right_greater
    ja .left_greater
    inc r8
    jmp .loop
.right_greater:
    mov rax, 1
    leave
    ret
.left_greater:
    mov rax, 0
    leave
    ret

; --- void print_list(node* head) ---
print_list:
    enter 0, 0
    mov rbx, rdi
.loop:
    cmp rbx, 0
    je .done
    mov rdi, print_fmt
    mov rsi, [rbx + node_data]
    mov rdx, [rbx + node_word_cnt]
    mov rcx, [rbx + node_index]
    call printf
    mov rbx, [rbx + node_next]
    jmp .loop
.done:
    leave
    ret

; --- char* readword() ---
readword:
    enter 0, 0
    mov rdi, [DEF_SIZE]
    call malloc
    mov r12, rax
    xor r13, r13
    mov r14, rdi
.loop:
    call getchar
    cmp al, 10
    je .end_input
    cmp al, 32
    je .finish
    cmp r13, r14
    jne .store
    add r14, [DEF_SIZE]
    mov rdi, r12
    mov rsi, r14
    call realloc
    mov r12, rax
.store:
    mov [r12 + r13], al
    inc r13
    jmp .loop
.finish:
    mov byte [r12 + r13], 0
    mov [size], r13
    mov rax, r12
    leave
    ret
.end_input:
    mov byte [r12 + r13], 0
    mov [size], r13
    mov byte [end], 1
    mov rax, r12
    leave
    ret

; --- char** readsent() ---
readsent:
    enter 0, 0
    mov rdi, [DEF_SIZE_SENT]
    call malloc
    mov r10, rax
    mov r8, [DEF_SIZE_SENT]
    xor r9, r9
.loop:
    call readword
    mov [r10 + r9*8], rax
    inc r9
    cmp byte [end], 1
    je .done
    cmp r9, r8
    jne .loop
    add r8, [DEF_SIZE_SENT]
    mov rdi, r10
    mov rsi, r8
    call realloc
    mov r10, rax
    jmp .loop
.done:
    mov qword [r10 + r9*8], 0
    mov [size_str], r9
    mov rax, r10
    leave
    ret

; --- node* create_list(char** sent) ---
create_list:
    enter 0, 0
    xor r8, r8      ; head
    xor r9, r9      ; i
.loop:
    mov rax, [rdi + r9*8]
    cmp rax, 0
    je .done
    mov rsi, r9
    mov rdi, rax
    call create_node
    mov [rax + node_next], r8
    mov r8, rax
    inc r9
    jmp .loop
.done:
    mov rax, r8
    leave
    ret

; --- int main() ---
main:
    enter 0, 0
    call readsent
    mov rdi, rax
    call create_list
    mov rdi, rax
    call print_list
    leave
    ret
