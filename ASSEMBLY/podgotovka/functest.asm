section .note.GNU-stack noexec

section .data
    prin db "%d", 0

section .text
global main
extern printf
foo:
    enter 0, 0
    mov rax, rdi
    add rax, rsi
    leave 
    ret 
main:
    enter 0, 0

    mov rdi, 2
    mov rsi, -7
    call foo

    sub rsp, 8
    mov rdi, prin
    mov rsi, rax
    xor rax, rax
    call printf

    add rsp, 8
    leave 
    ret

;void foo(int a, int b) {
;    return a + b;
;}

;int main() {
;    int x = add(5,10);
;    return 0;
;}