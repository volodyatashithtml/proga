section .note.GNU-stack noexec

section .data
    ; Пример массива из 8 вещественных чисел (32-битных float)
    array dd 1.0, -2.0, 3.0, -4.0, 5.0, -6.0, 7.0, -8.0
    count dd 0
    fmt db "%d", 10, 0

section .text
    global main
    extern printf

main:
    ; Загружаем массив в ymm0
    vmovups ymm0, [array]
    
    ; Сдвигаем массив на 1 элемент вправо
    vperm2f128 ymm1, ymm0, ymm0, 0x08 ; Переносим верхнюю половину в нижнюю
    vshufps ymm1, ymm1, ymm1, 0x93    ; Циклический сдвиг вправо на 32 бита
    vblendps ymm1, ymm1, ymm0, 0x80   ; Восстанавливаем последний элемент
    
    ; Вычисляем знаки исходного и сдвинутого массива
    vxorps ymm2, ymm2, ymm2           ; Обнуляем ymm2 для сравнения
    vcmpltps ymm0, ymm0, ymm2         ; Маска для отрицательных чисел в исходном массиве
    vcmpltps ymm1, ymm1, ymm2         ; Маска для отрицательных чисел в сдвинутом массиве
    
    ; Сравниваем знаки соседних элементов
    vxorps ymm3, ymm0, ymm1           ; XOR между знаками - 1 если знаки разные
    
    ; Подсчитываем количество изменений знака
    vmovmskps eax, ymm3               ; Преобразуем маску в битовую маску
    popcnt eax, eax                   ; Подсчитываем количество установленных битов
    
    ; Уменьшаем на 1, так как у нас на 1 сравнение больше, чем участков
    sub eax, 1
    
    ; Сохраняем результат
    mov [count], eax
    
    mov rdi, fmt
    mov rsi, [count]
    xor rax, rax
    call printf

    ; Выход из программы
    mov eax, 60
    xor edi, edi
    syscall