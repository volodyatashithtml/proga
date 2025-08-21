section .note.GNU-stack noexec

section .data
    arr dq 10, 20, 30, 40, 50
    sum dq 0 
    result db "%d", 0

section .bss


;rax - sum ;rbp - sum ;rcx - cnt; r8 - i

global main
extern printf
section .text

main:
    mov rsi, arr; записываем адресс массива
    mov rcx, 5; cnt элементов
    xor rax, rax ; sum = 0
    xor r8, r8
.loop:
    cmp r8, rcx
    jnl .end_loop
    add rax, [rsi + r8*8]
    inc r8
    jmp .loop 

.end_loop:
    mov [sum], rax


    sub rsp, 8
    mov rdi, result
    mov rsi, [sum] 
    xor rax, rax
    call printf
    add rsp, 8
    ret


;char arr[] = {10, 20, 30, 40, 50};
;for (int i = 0; i < 5; i++) {
;    sum += arr[i];
;}