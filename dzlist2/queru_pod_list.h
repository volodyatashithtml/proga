
#include <stdlib.h>
#define MAX 64

typedef struct node{
    int data;
    struct node *next;
}node;

typedef struct Queue{
	node *front, *back;
}Queue;


void init_queue(Queue *q){
	if(q == NULL) return;
	q -> front = NULL;
    q -> back = NULL; 
}



int is_empty(Queue *q){
	return q -> front == NULL || q == NULL;  
}


int enqueue(Queue *q, int x){
    if(q == NULL) return 1; // стек не инициализирован
    node *tmp = (node*)malloc(sizeof(node));
    if(tmp == NULL) return 2; // ошибка выделение памяти
    tmp -> data = x;
    tmp -> next = q -> front;
    q -> front = tmp;
}


int dequeue(Queue *q){
    if(q == NULL || is_empty(q)) return 1; // очередь не init or empty

    node *tmp = q -> front; // берем указатель на фронт
    int buf = tmp -> data;
    q -> front = q -> front -> next; // перемещаем указатель для удаления
    
    if(q -> front == NULL){  // если очередь пуста
        q -> back == NULL; // обнуляем бэк
    }
    
    free(tmp); // чистим
    return 0;
}



int peek(Queue *q, int *res){
    if(q == NULL || is_empty(q)) return 1; // очередь не init or empty
    if(res == NULL) return 2; // не передали указатель

    *res = q -> front -> data; // передаем значение
    return 0;

}




