section .note.GNU-stack noexec

section .data
    fmt db "%d", 0
section .text
global main
extern printf 

;rdi - n
factorial:
    enter 8, 0;

    cmp rdi, 1
    jle .base_case;

    mov [rbp - 8], rdi
    dec rdi 
    call factorial 

    mov rdi, [rbp - 8]
    add rsp, 8
    imul rax, rdi; n * factorial(n - 1)
    jmp .return



.base_case:
    mov rax, 1

.return:
    leave 
    ret


main:
    enter 8, 0

    mov rdi, 5
    call factorial


    mov rdi, fmt
    mov rsi, rax 
    xor rax, rax
    call printf


    leave
    ret

;int factorial(int n) {
;    if (n <= 1)
;        return 1;
;    return n * factorial(n - 1);
;}

;int main() {
;    int result = factorial(5);
;    return 0;
;}