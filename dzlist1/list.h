#include <stdio.h>
#include <stdlib.h>

typedef struct node{
	int data;
	struct node *next, *pre;
}node;

node *create_node(int data){
	node *temp = (node*)malloc(sizeof(node));
	temp -> next = NULL;
	temp -> data = data;
	return temp;
}

void push_back(node **head, int data){
	if(*head == NULL) {
		*head = create_node(data);
		return;
	}
	node *temp = *head;
	while(temp -> next != NULL){
		temp = temp -> next;
	}
	temp -> next = create_node(data);
	return;
} 

void push_back_tail(node **head, node **tail, int data){
	if(*head == NULL){
		*head = create_node(data);
		*tail = *head;
		return;
	}
	(*tail) -> next = create_node(data);
	*tail = (*tail) -> next;

}

void push_front(node **head, int data){
	if(*head == NULL){
		*head = create_node(data);
	}
	node *temp = create_node(data);
	temp -> next = *head;
	*head = temp;
	
}

void print_list(node *head){
	if(head == NULL) return;
	printf("%d ", head -> data);
	print_list(head -> next);
}

void print_list_back(node *head){
	if(head == NULL) return;
	print_list_back(head -> next);
	printf("%d ", head -> data);
}

void put_node(node **head, int n, node* x){
	if(*head == NULL){
		(*head) -> next = x;
		return;
	}
	if(n == 0){
		x -> next = (*head) -> next;
		(*head) -> next = x;
		return;
	}
	put_node(&((*head) -> next), n - 1, x);
}

void connect_node(node **head, node *neww){
	if(head == NULL){
		*head = neww;
		return;
	}
	node *temp = *head;
	while(temp -> next != NULL) temp = temp -> next;
	temp -> next = neww;
	return;
}

