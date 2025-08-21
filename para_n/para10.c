/*
автоматизация процесса компиляции проекта с множеством файлов

очистка памяти списков

void delete_list(node **head){
    if(*head == NULL) return;
    delete_list(&((*head) -> next));
    free(*head);
    *head = NULL;
}

удаление элемента списка с значением x
void del_x(node **head, int x){
    if((*head) -> data == x){
        node *tmp = head;
        *head = (*head) -> next;
        free(tmp);
        return;
    }
    node *tmp = *head;
    while(tmp != NULL){
        if(tmp -> next -> data == x){
            node *tmp1 = tmp -> next;
            tmp -> next = tmp -> next -> next;
            free(tmp1);
            break; // если нужно удалить все вхождения x - убираем break;
        }
        tmp = tmp -> next;
    }
}


!!!!!!!!!!!!!
создание stack - очереди 

typedef struct Stack{
    int data[MAX]
    int top;
} Stack;

инициализация стэка
void init_stack(Stack *st){
    if (st == NULL) return;
    st -> top = -1;
}

проверка на пустоту
int is_empty(Stack *st){
    if (st == NULL) return;
    return st -> top == -1;
}

проверка на заполненость по максимуму
int is_full(Stack *st){
    if (st == NULL) return;
    return st -> top == MAX - 1;
}

добавляем 
void push(Stack *st, int x){
    if (st == NULL) return;
    if(is_full(st)){
        printf("full stack bro");
        return;
    }
    st -> top++; // быстрее будет ++(st -> top);
    st -> data[st -> top] = x;
}

удаляй последний элемент
void pop(Stack *st){
    if (st == NULL) return;
    if(is_empty(st)){
        printf("Stack is empty");
        return;
    }
    --(st -> top); // нам рне нужно чистить из за статического массива, просто передвигаем top;
}

возвращаем последний элемент

int peek(Stack *st, int *res){
    if (st == NULL) return;
    if(is_empty(st)){
        printf("Stack is empty\n");
        return 1;
    }
    if(res == NULL){
        printf("bad argument");
        return 1;
    }
    *res = st -> data

}

хз что

typedef struct Queue{
    int data[MAX],
    int front, back;
} Queue;

void init_queue(Queue *q){
    if(q == NULL) return;
    q -> front = q -> back = -1;
}

int is_empthy(Queue *q){
    return q -> front == q -> back;
}

int is_full(Queue *q){
    q -> back == MAX - 1;
}

переполнение
void enqueue(Queue *q, int x){
    if(is_full(q)){
        if((q -> front) != -1){
            for(int i = (q -> front); i <= (q -> back); i++){
                q -> data[i - q -> front] = q -> data[i]
            }
            q -> back
        }
    }


}

// Стэк и очередь под список переписать задание
// удаление элемента из очереди


















































































мщш
*/