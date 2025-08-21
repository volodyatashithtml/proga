section .note.GNU-stack noexec
section .data
    arr dq 1, 2, 3, 1, 5
    result db "%d", 0

global main
extern printf
section .text


;r8 - i, rsi - adress arr, rbx - min, 
main:
    xor r8, r8 
    mov r9, 5
    lea rsi, [arr]
    mov rbx, [rsi + r8*8]
.cycle:
    cmp r8, r9
    jnl .end_cycle

    cmp [rsi + r8*8], rbx
    jl .true_cycle
    inc r8
    jmp .cycle

.true_cycle:
    mov rbx, [rsi + r8*8]
    inc r8
    jmp .cycle

.end_cycle:

    sub rsp, 8
    mov rdi, result 
    mov rsi, rbx
    xor rax, rax
    call printf

    add rsp, 8
    ret


;int main(){
;    int arr[5] = {10, 20, 30, 40, 5};
;    int min = arr[0];
;    for(int i = 0; i < 5; i++){
;        if(arr[i] <= min){
;            min = arr[i];
;        }
;    }
;    printf("%d", min);
;
;}