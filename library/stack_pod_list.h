#include <stdlib.h>
#define MAX 64

typedef struct node{
    int data;
    struct node *next;
} node;

typedef struct Stack{
	node *top;
}Stack;

void init_stack(Stack *stck){
	if(stck == NULL) return; // если неверно передан указатель то завершаем
	stck -> top = NULL; //топ стека указываем на NULL = стек пуст и инициализирован
}

int is_empty_stack(Stack *stck){
    return stck == NULL || stck -> top == NULL; //возвращает 1 если стэк не инициадизирован или пуст
}

/*
Нам не нужно проверять заполнен ли стэк, у нас нет ограничений по памяти
*/

int push(Stack *stck, int x){
    if(stck == NULL) return 1; // стек не инициализирован
    node *tmp = (node*)malloc(sizeof(node));
    if(tmp == NULL) return 2; // ошибка выделение памяти
    tmp -> data = x;
    tmp -> next = stck -> top;
    stck -> top = tmp;
}

int pop(Stack *stck){
    if(stck == NULL) return 1; // ошибка стек не инициализирован
    if(is_empty_stack(stck)) return 2; // стек пустой = нечего удалять

    node *tmp = stck -> top; // во временной переменной указываем голову
    int buf = tmp -> data; // то, что возвращаем
    stck -> top = stck -> top -> next; // обновляем ссылку на голову
    
    free(tmp); // удаляем
    return buf;
}




int pick(Stack *stck, int *res){
	if(is_empty_stack(stck)) return 1; // стек пуст = нечего брать
	if(stck == NULL) return 2; // ошибка стек не инициализирован
	if(res == NULL) return 3; // зачем правильно ли передали res
	*res = stck -> top -> data; // берем значение головы стэка
	return 0;
}

// т.к память динамическая, нужно стэк чистить
void delete_list(node **head){
    if(*head == NULL) return;
    delete_list(&((*head) -> next));
    free(*head);
    *head = NULL;
}
