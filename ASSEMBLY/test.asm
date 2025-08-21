section .data
    format db "data ", 10, 0 ; 10, 0 для переноса строки
                                    ; или писать обратными кавычками
section .text


extern printf

global main

main:   
    ;enter 0, 0
    ;and rsp, -15 ;способ добить 

    ;mov rdi, format
    lea rdi, [format]
    call printf


    ;leave
    ret