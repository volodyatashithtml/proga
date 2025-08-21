#include <stdio.h>
#include <stdlib.h>



// Структура списка и базовые функци 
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

void circle_push_back(node **head, int x){
    for(int i = 0; i < x; i++){
        int start, end;
        scanf("%d", &start);
		scanf("%d", &end);
        push_back(&(*head), start, end);
    }
}

void print_list(node *head){
	if(head == NULL) return;
	printf("[%d,%d] ", head -> start, head -> end);
	print_list(head -> next);
}




void sort_list(node *head){
    node *end;                    // конец не остортированной части списка
    while(head -> next != end){   // до того пока end не перейдет в начало = отстортирует до конца
        node *tmp = head;         // буфер
        while(tmp -> next != end && tmp -> next != NULL){
            if(tmp -> start > tmp -> next -> start){
                int buf = tmp -> start;
                tmp -> start = tmp -> next -> start;    // just bubble sort
                tmp -> next -> start = buf;
            }
            tmp = tmp -> next;
        }
        end = tmp; // передвигаем конец
    }
}

// объединение интервалов

void split_int(node *head){
	if (!head || !head-> next) return;

	node *temp = head;

    while(temp -> next){
        if(temp -> end >= temp -> next -> start){
            if(temp -> end <= temp -> next -> end){
                temp -> end = temp -> next -> end;
                node *tmp = temp -> next;
                temp -> next = temp -> next -> next;
                free(tmp);
            } else {
                node *tmp = temp -> next;
                temp -> next = temp -> next -> next;
                free(tmp);
            }
        } else {
            temp = temp -> next;
        }
    }

}



// a b -> a<b  a<c
// c d -> c<d

// b <= d

/*

1 6 2 5

1 2 3 4 5 6
    3 4 5

*/





