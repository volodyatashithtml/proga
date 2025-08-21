#include <stdio.h>
#include "list.h"
int main(){
    node *head = NULL;
    node *pod = NULL;

    circle_push_back(&head, 6);
    circle_push_back(&pod, 3);
    
   if(pod_list(head, pod)){
        printf("YES");
    } else {
        printf("NO");
    }
}