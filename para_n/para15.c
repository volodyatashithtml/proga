/*
generic struct

h.


#pragma once

typedef struct GenericNode{
    void *data;
    struct GenericNOde *next;
} GenericNode;
*/
#include <stdlib.h>
#include <stdio.h>


#pragma once

typedef struct GenericNode{
    void *data; // void -> нельзя разоменовать
    struct GenericNode *next;
} GenericNode;

typedef struct {
    GenericNode *tail, *head;
    int count;
    int datasize;
    void (*printer)(void *);
} GenericList;


int init_list(GenericList *l, int size, void (*printer)(void*)){
    if (l == NULL || size = 0 || printer == NULL) return 1;
    l -> head = NULL;
    l -> tail = NULL;
    l -> count = 0;
    l -> datasize = size = NULL;
    l -> printer = printer;
}

GenericList *create_list(void *data) {

}


GenericNode * create_node(void *data){
    if(data == NULL){
        fprintf(stderr, "Invalid Data Argueemnt\n");
        return NULL;
    }

    GenericNode *tmp = (GenericNode*)malloc(sizeof(GenericNode));
    if (tmp == NULL){
        perror("malloc ");
        return NULL;
    }
    tmp -> data = data;
    tmp -> next = NULL;
    return tmp;

}

int push_back(GenericList *l, void *data){
    if(l == NULL && data == NULL) return 1;

    GenericNode *tmp = create_node(data);
    if(tmp == NULL) return 1;


    if(l -> head == NULL){
        l -> head = l -> tail;
        return 0;
    } else {
        l -> tail -> next = /*...*/..;
        l -> tail = l -> tail -> next;
        return 0;

    }
}

void print_list(GenericList* l){
    if (l == NULL || l -> head == NULL) return;

    GenericNode *tmp = l -> head;

    while(tmp){
        l -> printer(tmp -> data);
        putchar(' ');
        tmp = tmp -> next;
    }
}


/*
ГРАФЫЫ
представляются в виде матрици или списка, если в матрице то она всегда
квадратная

Список смежностей
n вершин A[n] списков
Под каждую веишну выделяем свой список
В спике хранятся все данные о вершине





*/