#include <stdio.h>
#include <stdlib.h>

#include "my_list.h"


/*

1) первое вхождение
2) по элементно проверяем

*/

int pod_list(node *head1, node *head2){
    node *list1 = head1;
    node *list2 = head2;
    while(list1 -> next != NULL){
        if(list2 -> data != list1 -> data){
            list1 = list1 -> next;
            continue;
        } else{
            list1 = list1 -> next;
            list2 = list2 -> next;
        }
        if (list2 -> next == NULL){
            return 1;
        }
    }
    return 0;
}


int main(){
    node *head1 = NULL, *head2 = NULL;
    circle_push_back(&head1, 10);
    circle_push_back(&head1, 3);
    putchar('\n');
    printf("%d", pod_list(head1, head2));

}