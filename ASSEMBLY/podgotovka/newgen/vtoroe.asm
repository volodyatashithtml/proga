section .note.GNU-stack noexec

section .data
    prompt_size db "Введите количество элементов массива: ", 0
    prompt_element db "Введите элемент %d: ", 0
    output_msg db "Количество знакопеременных участков: %d", 10, 0
    scan_int db "%d", 0
    scan_float db "%lf", 0

section .bss
    array_size resd 1
    array resq 100       ; Максимум 100 элементов double

section .text
    global main
    extern printf, scanf

main:
    push rbp
    mov rbp, rsp

    ; Ввод размера массива
    mov rdi, prompt_size
    xor eax, eax
    call printf

    mov rdi, scan_int
    mov rsi, array_size
    xor eax, eax
    call scanf

    ; Проверка на корректный размер
    cmp dword [array_size], 0
    jle .empty_array
    cmp dword [array_size], 100
    jg .too_large

    ; Ввод элементов массива
    mov ebx, 0          ; Индекс
    mov r12, array      ; Указатель на массив

.input_loop:
    cmp ebx, [array_size]
    jge .input_done

    ; Вывод приглашения для элемента
    mov rdi, prompt_element
    mov esi, ebx
    inc esi             ; Нумерация с 1 для пользователя
    xor eax, eax
    call printf

    ; Ввод элемента
    mov rdi, scan_float
    mov rsi, r12
    xor eax, eax
    call scanf

    add r12, 8          ; Переход к следующему элементу (double = 8 байт)
    inc ebx
    jmp .input_loop

.input_done:
    ; Подсчет знакопеременных участков
    mov ecx, 0          ; Счетчик
    mov ebx, 0          ; Индекс
    mov r12, array

.count_loop:
    mov eax, [array_size]
    dec eax
    cmp ebx, eax
    jge .count_done

    movsd xmm0, [r12]
    movsd xmm1, [r12 + 8]
    mulsd xmm0, xmm1
    xorpd xmm2, xmm2
    comisd xmm0, xmm2
    jae .no_change

    inc ecx

.no_change:
    add r12, 8
    inc ebx
    jmp .count_loop

.count_done:
    ; Вывод результата
    mov rdi, output_msg
    mov esi, ecx
    xor eax, eax
    call printf
    jmp .exit

.empty_array:
    mov rdi, output_msg
    xor esi, esi
    xor eax, eax
    call printf
    jmp .exit

.too_large:
    mov rdi, output_msg
    xor esi, esi
    xor eax, eax
    call printf

.exit:
    mov rsp, rbp
    pop rbp
    xor eax, eax
    ret