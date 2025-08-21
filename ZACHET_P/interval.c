#include "interval.h"

#include <stdio.h>


int main(){
    node *head = NULL;

    circle_push_back(&head, 3);
    print_list(head);
    split_int(head);
    putchar('\n');
    print_list(head);
    

}