#include <stdlib.h>
#include <stdio.h>
#include "list_my.h"


// сумма всех элементов списка + максимальный элемент

int sum_list(node *head){
    if(head == NULL){
        return 0; // проверка на пустоту
    }
    return head -> data + sum_list(head -> next); // рекурсивно возвращаем сумму текущего элемента с следующим
}

// int max_in_list(node *head){
//     if(head == NULL) return 0;
//     int max = 0;
//     node *tmp = head;
//     while(tmp != NULL){
//         if(tmp -> data > max){                   //не рекурсией
//             max = tmp -> data;
//         }
//         tmp = tmp -> next;
//     }
//     return max;

// }

int max_in_list(node *head, int max){ // передаем максимум для рекурсии
    if(head == NULL || head->next == NULL) return max; // проверка на пустоту и условие выхода 
    if(head -> next -> data > max){
        max = head -> next -> data; // еслу следующий элемент больше текущего, добавляем в максимум
    }

    max =  max_in_list(head -> next, max); // вызываем с след элементом и текущим максимумом
}


int main(){
    int x;
    scanf("%d", &x);
    node *head = NULL;
    for(int i = 0; i < x; i++){
        int n;
        scanf("%d", &n);
        push_back(&head, n);
    }
    putchar('\n');
    print_list(head);
    putchar('\n');
    printf("sum: %d, max element: %d", sum_list(head), max_in_list(head, head -> data));
    delete_list(&head);
}
