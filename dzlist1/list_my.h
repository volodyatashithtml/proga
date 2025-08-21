#include <stdlib.h>
#include <stdio.h>

typedef struct node{
    int data;
    struct node *next;
} node;

void delete_list(node **head){
    if(*head == NULL) return;
    delete_list(&((*head) -> next));
    free(*head);
    *head = NULL;
}

node *create_node(int data){
    node *temp = (node*)malloc(sizeof(node));
    temp -> next = NULL;
    temp -> data = data;
    return temp;
}


void push_back(node **head, int x){
    if (*head == NULL){
        *head = create_node(x);
        return;
    }
    push_back(&((*head) -> next), x);
}

void print_list(node *head){
	if(head == NULL) return;
	printf("%d ", head -> data);
	print_list(head -> next);
}



