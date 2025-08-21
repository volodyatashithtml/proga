#pragma once

#include <stdlib.h>

typedef struct {
    int dst; //индекс узла с которым связано ребро
    int weight; 
} Edge;

typedef struct AdjListNode {
    Edge edge;
    struct AdjListNode *next;
} AdjListNode;

typedef struct {
    AdjListNode *head, *tail;
} Vertex;

typedef struct {
    size_t vcount;
    int isdirected;
    Vertex *vertices;
} Graph;

Graph *createGraph(size_t vcount, int isdirected){
    Graph *g = malloc(sizeof(Graph));
    if (!g) { 
        perror("createGraph: malloc ");
        return NULL;
    }
    g -> vcount = vcount;
    g -> isdirected = isdirected;
    g -> vertices = calloc(vcount, sizeof(Vertex));

    if(!g -> vertices){
        perror("createGraph: malloc ");
        free(g);
        return NULL;
    }

}

AdjListNode *pushBack(Vertex *v, int dst, int weight) {
    AdjListNode *nd = createAdjListNode(dst, weight);
    if (!nd) {
        return NULL;
    }
    if (v->head) {
        v->tail->next = nd;
        v->tail = nd;
    } else {
        v->head = v->tail = nd;
    }
    return nd;
}

int addEdge(Graph *g, int src, int dst, int weight){
    pushBack(&g -> vertices[src], dst, weight);

    if(g->isdirected){
        pushBack(&g->vertices[dst], src, weight);
    }

}