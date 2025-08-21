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

int max_period_up(node *head){
    if (head == NULL) return 0;
    int count = 0;
    node *tmp = head;
    node *buf = head -> next -> data;
    while(tmp != NULL){
        if(buf > tmp -> data){ // сравниваем элемент с предыдущим
            count++;
            if(buf -> next != NULL){ // защита от поcледнего элемента
                buf = buf -> next;
            }
        } else{
            count = 0; // если порядок возрастания нарушится, обнуляем счетчик
        }
        tmp = tmp -> next;
    }
    return count;
}

int main(){
    int x;
    scanf("%d", &x);
    node *head = NULL;
    putchar('\n');
    print_list(head);
    putchar('\n');
    printf("period: %d", max_period_up(head));
}

