#include <stdlib.h>

typedef struct node {
    char* data;
    int size_word;
    int index;
    struct node *next;
} node;

typedef struct {
    node *head;
    size_t size;
} list;

node *create_node(char* data, int index, int size_word) {
    node *tmp = malloc(sizeof(node));
    tmp->data = data;
    tmp->size_word = size_word;
    tmp->index = index;
    tmp->next = NULL;
    return tmp;
}

node *push_back(list *l, int data, int index, int size_word) {
    
    node *tmp = create_node(data, index, size_word);
    if (l->head == NULL) {
        l->head = tmp;
    } else {
        l-> head -> next = tmp;
    }

    ++l->size;
    return tmp;
}

void print_list(list *l) {
    if (!l) return;

    for (node *tmp = l->head; tmp; tmp = tmp->next) {
        printf("%s %d %d", tmp->data,tmp->size_word, tmp->index);
    }

    putchar('\n');
}

void free_list(list *l) {
    if (!l) return;

    for (node *tmp = l->head; tmp;) {
        node *to_delete = tmp;
        tmp = tmp->next;
        free(to_delete);
    }

    l->size = 0;
    l->head = NULL;
}


void sort_list(node *head){
    node *end;                    // конец не остортированной части списка
    while(head -> next != end){   // до того пока end не перейдет в начало = отстортирует до конца
        node *tmp = head;         // буфер
        while(tmp -> next != end && tmp -> next != NULL){
            if(tmp->size_word > tmp->next->size_word){
                int buf = tmp;
                tmp = tmp -> next;    // just bubble sort
                tmp -> next = buf;
            }
            tmp = tmp -> next;
        }
        end = tmp; // передвигаем конец
    }
}

void sort_list_word(node *head){
    node *end;                    // конец не остортированной части списка
    while(head -> next != end){   // до того пока end не перейдет в начало = отстортирует до конца
        node *tmp = head;         // буфер
        while(tmp -> next != end && tmp -> next != NULL){
            if(tmp->data[1] > tmp->next->data[1]){
                int buf = tmp;
                tmp = tmp -> next;    // just bubble sort
                tmp -> next = buf;
            }
            tmp = tmp -> next;
        }
        end = tmp; // передвигаем конец
    }
}
/*
node *push_back(node **head, int data) {}
    if (*head == NULL) {
        *head = create_node(data);
        return;
    }
    push_back(&(*node)->next, data);
*/

int main(){
    return 0;
}