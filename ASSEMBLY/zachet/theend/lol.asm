print_list:
    enter 0, 0
    push rbx

    cmp rdi, nullptr
    je .finish

    mov rbx, [rdi + head]
.cycle:
    cmp rbx, nullptr
    je .end

    ; Печатаем строку (data)
    mov rdi, fmtstr        ; формат "%s"
    lea rsi, [rbx + data]  ; адрес строки
    xor rax, rax           ; нет floating-point аргументов
    call printf

    ; Печатаем пробел
    mov rdi, ' '
    call putchar

    ; Печатаем индекс
    mov rdi, fmt           ; формат "%d"
    mov rsi, [rbx + index]
    xor rax, rax
    call printf

    ; Печатаем пробел
    mov rdi, ' '
    call putchar

    ; Печатаем размер
    mov rdi, fmt           ; формат "%d"
    mov rsi, [rbx + size_word]
    xor rax, rax
    call printf

    ; Печатаем перевод строки
    mov rdi, `\n`
    call putchar

    mov rbx, [rbx + next]
    jmp .cycle
.end:
.finish:
    pop rbx
    leave
    ret