
// Реализация цикличиской очереди с взятием и удалением элемента с позиции front
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
typedef struct {
	int *elem;
	int M;
	int front, tail, len;	
} Queue, *pQueue;

typedef struct Item{
	int *item;
	struct Item *next;	
} clist, *clist;

int is_empty(clist l){
	return l -> next == NULL;  
}

clist createCL(clist p, int *t){
	clist c = (clist)malloc(sizeof(*((clist)NULL)));
	c -> item = t;
	c -> next = p;
	return c;
}

void insertHead(clist *l, int *t){
	if(*l == NULL){
		*l = createCL(NULL, t);
		(*l) -> next = *l;
		return;
	}
	(*l) -> next = createCL((*l) -> next, t);
}

void insertTail(clist *l, int *t){
	insertHead(l, t);
	*l = (*l) -> next;
}

//Удаление элемента с позиции front
void removeHead(clist *l){
	if(*l == NULL){
		fprintf(stderr, "List is empty\n");
		return;
	}
	if(*l == (*l) -> next){
		free(*l);
		*l = NULL;
		return;
	}
	clist p = (*l) -> next;
	(*l) -> next = p -> next;
	free(p);
	return;
}
//Взятие элемента с позиции front
int *headCL(clist l, Queue *p){
	if(is_empty(l)){
		fprintf(stderr, "Queue: Undeflow");
		return;	
    }
	return &(p -> front);
}

int *tailCL(clist l, Queue *p){
	if(is_empty(l)){
		fprintf(stderr, "Queue: Undeflow");
		return;	
    }
	return &(p -> front);
}


void destroyCL(clist *l){
	while(*l)
		removeHead(l);
}

