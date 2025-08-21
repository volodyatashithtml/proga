#include <stdlib.h>
#include <stdio.h>
#include "list_my.h"

void circle_push_back(node **head, int x){
    for(int i = 0; i < x; i++){
        int n;                                     //n раз вызываем push_back
        scanf("%d", &n);
        push_back(&(*head), n);
    }
}
// head -> node          

// ... prev -> node -> node .....


void sort_list(node *head){
    node *end;                    // конец не остортированной части списка
    while(head -> next != end){   // до того пока end не перейдет в начало = отстортирует до конца
        node *tmp = head;         // буфер
        while(tmp -> next != end && tmp -> next != NULL){
            if(tmp -> data > tmp -> next -> data){
                int buf = tmp -> data;
                tmp -> data = tmp -> next -> data;    // just bubble sort
                tmp -> next -> data = buf;
            }
            tmp = tmp -> next;
        }
        end = tmp; // передвигаем конец
    }
}


int main(){
    int x;
    scanf("%d", &x);
    node *head = NULL;
    circle_push_back(&head, x);
    sort_list(head);
    print_list(head);
    putchar('\n');
    delete_list(&head);
}

