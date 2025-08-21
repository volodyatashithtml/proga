/*

Списки
typedef struct node{
    поля{int date;
        strusct node *next; // если двусыязный список то еще + *prev;

} node;

Что нужно при работе со списком(только первый элемент)

node *head = NULL; // head list is empty
node *create_node(int data){
    node * tmp = malloc(sizeof(node));
    tmp -> next = NULL;
    tmp -> data = data;
    return tmp;rr
}

head = create_node(1);

head -> next = create_node(2);
node -> next -> next....//так не пойцдет, надо писать функцию

void push_back(node **head, int x){
    if (*head == NULL){
        *head = create_node(x);
        return;
    }
    node *tmp = *head;
    while(tmp -> next != NULL){
        tmp = tmp -> next;
    }
    tmp -> next = create_node(x);
}

// рекурсией
void push_back(node **head, int x){
    if (*head == NULL){
        *head = create_node(x);
        return;
    }
    push_back(&((*head) -> next), x)
}
// в одну строчку
хз

void push_back(node **head, node ** tail, int x){
    if(*head == NULL){
        *head = create_node(x);
        *tail = *head;
    }
    (*tail) -> next = create_node(x);
    *tail = (*tail) -> next;
}


void push_front(node**head, int x){
    if (*head == NULL){
        *head = create_node(x);
        return;
    }
    node *tmp = create_node(x);
    tmp -> next = *head;
    *head = tmp;
}

void print_list(node *head){
    if(head == NULL) return;
    printf("&d ", head -> data);
    print_list(head -> next);

}

void put_node(node **head, int n, node *x){
    if (*head == NULL){
        *head = x;
        return;
    }
    if(n == 0){
        x -> next = (*head) -> next;
        (*head) -> next = x;
        return;
    }
    put_node(&((*head) -> next), n - 1, x);
}

void concat_list(node **head1, node *head2){
    if(*head1 == NULL){
        *head1 = head2;
        return;
    }
    concat_list(&((*head) -> next), *head2);
}


void print_reverse_list(node *head){
    if(head == NULL) return;
    print_reverse_list(head -> next);
    printf("&d ", head -> data);
}

if(head == NULL) return;
printf("&d ", head -> data);
print_list(head -> next);





//Функция которая добавляет в конец массив чисел;
// Две функция сумма списков и максимальный элемент(рекурсия)
// методом пузырька отсортировать список
// Найти длинну максимального отрезка возрастания в списке
*/