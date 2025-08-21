#include <stdio.h>
#include "stack.h"

int main(){
    Stack *stck;
    init_stack(stck);
    push(stck, 1);
    push(stck, 2);
    push(stck, 3);
    printf("%d ", pop(stck));
    printf("%d ", pop(stck));
    node *head = stck -> top;
    delete_list(&head);
}

