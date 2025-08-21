#include <stdlib.h>
#include <stdio.h>

#define DEFAULT_SIZE_WORD 16
#define DEFAULT_SIZE_SENTENSE 8 

typedef struct node {
    char* data;
    int size_word;
    int index;
    struct node *next;
} node;

node *create_node(char *data, int index) {
    node *tmp = malloc(sizeof(node));
    tmp->data = data;

    int size_word = 0;
    for(int i = 0; data[i] != '\0'; i++) size_word++;
    tmp->size_word = size_word;

    tmp->index = index;
    tmp->next = NULL;
    return tmp;
}

node *push_back(node *head, char* data, int index) {
    node *new_node = create_node(data, index);
    if (head == NULL) return new_node;

    node *tmp = head;
    while (tmp->next != NULL)
        tmp = tmp->next;

    tmp->next = new_node;
    return head; // Важно возвращать голову списка
}



int menshe_nodes(node* left, node* right) {
    if (!left) return 1;
    int i = 0;
    while (left->data[i] != '\0' && right->data[i] != '\0') {
        if (left->data[i] < right->data[i]) return 1;
        if (left->data[i] > right->data[i]) return 0;
        i++;
    }
    return (left->data[i] == '\0'); // если left короче или равен
}

void print_list(node *l) {
    if (!l) return;

    for (node *tmp = l; tmp; tmp = tmp->next) {
        printf("%s %d %d", tmp->data,tmp->size_word, tmp->index);
        putchar('\n');
    }

}

void dealloc(char **ptr) { 
    int i = 0; 
    while (ptr[i]) free(ptr[i++]); 
 
    free(ptr); 
} 
char* readword(){
    int n = DEFAULT_SIZE_WORD, i = 0, c;
    char *word1 = calloc(n, sizeof(char));
    if(word1 == NULL){
        free(word1);
        return NULL;
    }
    while(1){
        c = getchar();
        if(c == '\n' || c == ' '){
            break;
        }
        if(i == n - 1){
            n += DEFAULT_SIZE_WORD;
            word1 = realloc(word1, n * sizeof(char));
            if(word1 == NULL){
                return NULL;
            }
        }
        word1[i++] = c;
    }
    word1[i] = '\0';
    return word1;
}
char **readsent(){
    int n = DEFAULT_SIZE_SENTENSE, i = 0;
    char **sent = calloc(n, sizeof(char*));
    if (sent == NULL){
        dealloc(sent);
        return NULL;
    }
    while(1){
        char *word = readword();
        if(*word == '\0'){
            break;
        }
        if(i == n - 1){
            n += DEFAULT_SIZE_SENTENSE;
            sent = realloc(sent, n*sizeof(char*));
            if(sent == NULL){
                dealloc(sent);
                return NULL;
            }
        }
        sent[i++] = word;
    }
    sent[i] = NULL;
    return sent;

}


void insert(node** before, node** new){
    if(*before == NULL){
        *before = *new; 
    } else {
        node* b = *before, *n = *new;
        n->next = b->next;
        b->next = n;
    }
    return;
}


node* create_list(char** sent) {
    node* head = NULL;

    for (int i = 0; sent[i] != NULL; i++) {
        node* cur = create_node(sent[i], i);

        node** ptr = &head;
        while (*ptr != NULL && !menshe_nodes(cur, *ptr)) {
            ptr = &((*ptr)->next);
        }

        cur->next = *ptr;
        *ptr = cur;
    }

    return head;
}


// d c a b

/*
прошелся до минимального а
запомнил где он стоял
кидаю на его место следующий
кидая а в лист
по новой с конца уже с меньшим размером


*/


void print_sent(char ** sent){
    for(int i = 0; sent[i] != NULL; i++){
        printf("%s ", sent[i]);
    }
}

void sort_list(node **head){

    if(!head || !(*head)) return;

    int swap = 1;

    while (swap){
        swap = 0;
        node **cur = head;
        while((*cur) && (*cur) -> next){
            node *a = *cur;
            node *b = a -> next;
            if(a -> size_word > b -> size_word){
                a -> next = b -> next;
                b -> next = a;
                *cur = b;

                swap = 1;
            }
            cur = &((*cur) -> next);
        }
    }

}



int main(){
    //char** s1= {"abc", "asdf", "dfgsd"};
    char **sent = readsent();


    //print_sent(sent);

    node* list = create_list(sent);


    //work_with_list(list, sent)
    print_list(list);
    putchar('\n');

    sort_list(&list);
    print_list(list);

     putchar('\n');
     printf("%lu", sizeof(node));

    return 0;

}





/*

#include <stdio.h>
#include <math.h>

double compute_function(double x, double y) {
    double term1 = sin(x * x + y * y);
    double term2 = exp(x + y);
    double result = log(term1) + 2 * cos(term2);
    return result;
}

int main() {
    double x = 1.0, y = 2.0;
    double res = compute_function(x, y);
    printf("f(%f, %f) = %f\n", x, y, res);
    return 0;
}




section .data
    x dq 1.0          ; x = 1.0
    y dq 2.0          ; y = 2.0
    fmt db "f(%f, %f) = %f", 10, 0  ; Формат вывода

section .text
    global main
    extern printf, sin, log, exp, cos

main:
    push rbp
    mov rbp, rsp

    ; Вычисляем x² + y²
    movsd xmm0, [x]    ; xmm0 = x
    mulsd xmm0, xmm0   ; xmm0 = x²
    movsd xmm1, [y]    ; xmm1 = y
    mulsd xmm1, xmm1   ; xmm1 = y²
    addsd xmm0, xmm1   ; xmm0 = x² + y²

    ; Вычисляем sin(x² + y²)
    call sin           ; xmm0 = sin(x² + y²)
    movsd xmm2, xmm0   ; xmm2 = term1 = sin(x² + y²)

    ; Вычисляем log(sin(x² + y²))
    movsd xmm0, xmm2
    call log           ; xmm0 = log(term1)
    movsd xmm3, xmm0   ; xmm3 = log(term1)

    ; Вычисляем x + y
    movsd xmm0, [x]
    addsd xmm0, [y]    ; xmm0 = x + y

    ; Вычисляем exp(x + y)
    call exp           ; xmm0 = exp(x + y)
    movsd xmm4, xmm0   ; xmm4 = term2 = exp(x + y)

    ; Вычисляем 2 * cos(exp(x + y))
    movsd xmm0, xmm4
    call cos           ; xmm0 = cos(term2)
    addsd xmm0, xmm0   ; xmm0 = 2 * cos(term2)

    ; Складываем результаты: log(term1) + 2*cos(term2)
    addsd xmm0, xmm3   ; xmm0 = итоговый результат

    ; Вывод результата
    mov rdi, fmt       ; Форматная строка
    movsd xmm1, [x]    ; 1-й аргумент (x)
    movsd xmm2, [y]    ; 2-й аргумент (y)
    mov rax, 1         ; Количество векторных аргументов
    call printf

    ; Завершение программы
    mov rsp, rbp
    pop rbp
    xor eax, eax       ; return 0
    ret














































Дан вектор, из 8 элементов, вернуть новый, 
где все нечетные идут первее четных

порядок не важен но лучше в том, каком стоят



АЛгоритм - записываем восемь чисел в вектор

потом получается

сначала ищем каждое четное число, пишем в вектор
далее ищем каждое нечетное числоб пишем в вектор

section .data
    ; Пример массива из 8 вещественных чисел (32-битных float)
    array dd 1.0, -2.0, 3.0, -4.0, 5.0, -6.0, 7.0, -8.0
    count dd 0

section .text
    global _start

_start:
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
    
    ; Выход из программы
    mov eax, 60
    xor edi, edi
    syscall




все










































































































































section .data
    new_val dd 99
    pos     dd 2    ; Позиция 0-7

section .bss
    result resd 8

section .text
    global _start

_start:
    vmovdqa ymm0, [input_vector]  ; Исходный вектор

    ; Извлекаем старшую и младшую части
    vextracti128 xmm1, ymm0, 0    ; Младшие 4 элемента (позиции 0-3)
    vextracti128 xmm2, ymm0, 1    ; Старшие 4 элемента (позиции 4-7)

    ; Проверяем позицию
    mov ecx, [pos]
    cmp ecx, 4
    jl .insert_low

    ; Вставка в старшую часть (позиции 4-7)
    sub ecx, 4
    vpinsrd xmm2, xmm2, [new_val], ecx
    jmp .merge

.insert_low:
    ; Вставка в младшую часть (позиции 0-3)
    vpinsrd xmm1, xmm1, [new_val], ecx

.merge:
    ; Собираем YMM-регистр обратно
    vinserti128 ymm3, ymm0, xmm1, 0
    vinserti128 ymm3, ymm3, xmm2, 1

    ; Сохраняем результат
    vmovdqa [result], ymm3

    ; Выход
    mov eax, 60
    xor edi, edi
    syscall


section .data
    ; Исходный вектор из 8 элементов (32-битных целых)
    input_vector dd 1, 2, 3, 4, 5, 6, 7, 8
    
    ; Маска для проверки четности (младший бит)
    parity_mask dd 1, 1, 1, 1, 1, 1, 1, 1
    
section .bss
    ; Результат - сначала нечетные, потом четные
    output_vector resd 8
    
section .text
    global _start


_start:
    ; Загружаем исходный вектор в ymm0
    vmovdqa ymm0, [input_vector]
    
    ; Загружаем маску для проверки четности в ymm1
    vmovdqa ymm1, [parity_mask]
    
    ; Проверяем четность элементов (AND с маской)
    vpand ymm2, ymm0, ymm1
    
    ; Создаем маску для сравнения (нечетные = 1, четные = 0)
    vpxor ymm3, ymm3, ymm3    ; Обнуляем ymm3
    vpcmpeqd ymm3, ymm2, ymm3 ; Сравниваем с 0 (четные)
    
    ; Применяем маску для разделения элементов
    vmovdqa ymm4, ymm0        ; Копируем исходный вектор
    
    ; 1. Собираем нечетные элементы (где маска ymm3 = 0)
    vpandn ymm5, ymm3, ymm0   ; AND-NOT с маской
    
    ; 2. Собираем четные элементы (где маска ymm3 = -1)
    vpand ymm6, ymm3, ymm0    ; AND с маской
    
    ; Теперь нужно компактно расположить элементы:
    ; Для этого используем инструкции сжатия (vpcompressd)
    
    ; Для нечетных:
    vpxor ymm7, ymm7, ymm7    ; Обнуляем маску
    vpcmpeqd ymm7, ymm3, ymm7 ; Маска для нечетных (0)
    vpcompressd ymm8, ymm5    ; Сжимаем нечетные
    
    ; Для четных:
    vpcompressd ymm9, ymm6    ; Сжимаем четные
    
    ; Объединяем результаты (нечетные + четные)
    vinserti128 ymm10, ymm8, xmm9, 1
    
    ; Сохраняем результат
    vmovdqa [output_vector], ymm10
    
    ; Выход из программы
    mov eax, 60
    xor edi, edi
    syscall
*/





