#include <stdio.h>
#include <stdlib.h>

typedef struct node{
	int data;
	struct node *next;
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
	printf("%d\n", head -> data);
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


void circle_push_back(node **head, int x){
    for(int i = 0; i < x; i++){
        int n;
        scanf("%d", &n);
        push_back(&(*head), n);
    }
}


int pod_list(node *head, node *pod){
	node *start = pod;
	while(1){
		if(head -> next == NULL && pod -> next == NULL){
			if(head -> data == pod -> data){
				return 1;
			}
		} else if(head -> next == NULL){
			break;
		}

		if(head -> data == pod -> data){
			pod = pod -> next;
		} else {
			pod = start;
		}
		head = head -> next;

		if(pod -> next == NULL){
			return 1;
		}
	}
	return 0;
}

/*

1 4 4 3 4 5
4 3 4



*/