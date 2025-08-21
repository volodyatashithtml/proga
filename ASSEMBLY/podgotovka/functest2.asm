section .note.GNU-stack noexec

section .data
    prin db "%d", 0

section .text
global main
extern printf

sum:
    enter 8, 0 
    
    mov [rbp - 8], rdi
    add [rbp - 8], rsi 
    mov rax, [rbp - 8] 

    leave
    ret

main: 
    enter 8, 0

    mov rdi, 7
    mov rsi, 8 
    call sum

    mov rdi, prin
    mov rsi, rax
    xor rax, rax
    call printf


    leave
    ret

;int sum(int a, int b){
;    int c = a + b;
;    return c;
;}

;int main(){
;    int a = 7
;    int b = 8
;    c = sum(a, b);
;}
