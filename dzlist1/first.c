#include <stdlib.h>
#include <stdio.h>
#include "list_my.h"

// добавление в конец списка массива 

void circle_push_back(node **head, int x){
    for(int i = 0; i < x; i++){
        int n;                                     //n раз вызываем push_back
        scanf("%d", &n);
        push_back(&(*head), n);
    }
}

int main(){
    int x;
    scanf("%d", &x);
    node *head = NULL;
    circle_push_back(&head, x);
    putchar('\n');
    print_list(head);
    delete_list(&head);
}

