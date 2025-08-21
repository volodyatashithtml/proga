section .note.GNU-stack noexec

section .data
    result db "%d", 0

section .text

extern printf
global main
; rdi - 2; r9 - cnt; rax - число получаемое; rsi - num 
main:
    mov rdi, 2 
    mov rax, 2
    mov rsi, 32
    xor r9, r9
.cycle:
    cmp rax, rsi
    jle .end_cycle
    mul rdi
    inc r9
    jmp cycle

.end_cycle: 

    sub rsp, 8
    mov rdi, result
    mov rsi, r9 
    xor rax, rax
    call printf

    add rsp, 8
    ret


;int main(){
;    int num = 33, dva_v_step = 2, cnt = 0; 
;    while(dva_v_step < num){
;        dva_v_step *= 2;
;        cnt++;
;    }
;    printf("%d\n", cnt);
;
;}