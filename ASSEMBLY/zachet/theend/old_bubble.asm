sort_list_size_old:
    enter 0,0
    push rbx
    push rcx
    push r12
    xor r8, r8
    mov rbx, [rdi + head]
    mov r12, 0


.cycle_1:
    cmp qword [rbx + next], nullptr; tmp -> next == null
    je .end_cycle_1
    mov r9, rbx
    .cycle_2:
        cmp qword [r9 + next], nullptr
        jne .end_cycle2

        mov r10, byte [r9 + data]
        mov r11, byte [r9 + next + data]

        cmp r10, r11
        jg .cycle_2_true
        .cycle_2_true:
            mov rcx, r9
            mov r9, [r9 + next]
            mov [r9 + next], rcx

        mov r9, [r9 + next]
        jmp .cycle_2

    .end_cycle2:
        mov r9, rbx

    jmp .cycle_1

.end_cycle_1:

    pop rcx
    pop rbx

    leave
    ret
