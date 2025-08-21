#include <stdio.h>
#include <stdlib.h>

typedef struct node{
	int start, end;
	struct node *next;
}node;

node *create_node(int start, int end){
	node *temp = (node*)malloc(sizeof(node));
	temp -> next = NULL;
	temp -> start = start;
	temp -> end = end;
	return temp;
}

void push_back(node **head, int start, int end){
	if(*head == NULL) {
		*head = create_node(start, end);
		return;
	}
	node *temp = *head;
	while(temp -> next != NULL){
		temp = temp -> next;
	}
	temp -> next = create_node(start, end);
	return;
} 

// void push_back_tail(node **head, node **tail, int data){
// 	if(*head == NULL){
// 		*head = create_node(data);
// 		*tail = *head;
// 		return;
// 	}
// 	(*tail) -> next = create_node(data);
// 	*tail = (*tail) -> next;

// }

void push_front(node **head, int start, int end){
	if(*head == NULL){
		*head = create_node(start, end);
	}
	node *temp = create_node(start, end);
	temp -> next = *head;
	*head = temp;
	
}

void print_list(node *head){
	if(head == NULL) return;
	printf("[%d,%d] ", head -> start, head -> end);
	print_list(head -> next);
}

void print_list_back(node *head){
	if(head == NULL) return;
	print_list_back(head -> next);
	printf("[%d,%d] ", head -> start, head -> end);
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

// void sort_list(node *head){
//     node *end;                    // конец не остортированной части списка
//     while(head -> next != end){   // до того пока end не перейдет в начало = отстортирует до конца
//         node *tmp = head;         // буфер
//         while(tmp -> next != end && tmp -> next != NULL){
//             if(tmp -> data > tmp -> next -> data){
//                 int buf = tmp -> data;
//                 tmp -> data = tmp -> next -> data;    // just bubble sort
//                 tmp -> next -> data = buf;
//             }
//             tmp = tmp -> next;
//         }
//         end = tmp; // передвигаем конец
//     }
// }


void circle_push_back(node **head, int x){
    for(int i = 0; i < x; i++){
        int start, end;
        scanf("%d", &start);
		scanf("%d", &end);
        push_back(&(*head), start, end);
    }
}

void split_int(node *head){
	if (!head || !head-> next) return;


	node *temp = head;

	while(temp -> next){
		if(temp -> end <= temp -> next -> start){
			temp -> end = temp -> next -> end;

			node *tmp = temp -> next;
			temp -> next = temp -> next -> next;
			free(tmp);
		} else {
			temp = temp -> next;
		}
	}

}