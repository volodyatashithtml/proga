#pragma once

// #define NEWEST_VERSION

// void func(){
                             //rofl
//     #ifdef NEWEST_VERSION
//     // some 
//     #endif

// }

#include <stdlib.h>
#include <stdio.h>
typedef struct AdjListNode{
    int dst;
    struct AdjListNode *next;
} AdjListNode;

typedef struct {
    AdjListNode *head, *tail;
} AdjList;

typedef struct {
    int vcount; // vershina count
    AdjList *vertices;
} Graph;

Graph *create_graph(int vcount){
    Graph *tmp = (Graph*) malloc(sizeof(Graph));
    if(tmp == NULL) {
        perror("malloc ");
        return NULL;
    }
    tmp -> vcount = vcount;
    tmp -> vertices = (AdjList*)malloc(vcount * sizeof(AdjList));
    if(tmp -> vertices == NULL){
        perror("malloc ");
    }
}