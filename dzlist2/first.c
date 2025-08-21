#include <stdio.h>
#include "queru_pod_list.h"

int main(){
    //Stack *stck;
    Queue *q;
    init_queue(q);
    // init_stack(stck);
    // push(stck, 1);
    // push(stck, 2);
    // push(stck, 3);
    // printf("%d ", pop(stck));
    // printf("%d ", pop(stck));
    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    int element;
    if(peek(q, &element) == 0){
        printf("%d ",element);
    }
    dequeue(q);
    if(peek(q, &element) == 0){
        printf("%d ",element);
    }
    dequeue(q);
}

