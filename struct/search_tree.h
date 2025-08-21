#include<stdio.h>
#include<stdlib.h>
typedef node* key_t;
typedef struct Node node;
typedef struct Stack stack;
typedef struct list {
    key_t data; struct list *next;
} list_st;

struct Stack {
    list_st* top;
};
struct Node{
	int data;
	node *left, *right;
};

stack* create_stack() {
    stack *st = (stack*)malloc(sizeof(stack));
    if (!st) { return NULL; }
    st->top=NULL;
    return st;
}

int stack_is_empty(stack *st) {
    return st->top == NULL;
}

void stack_push(stack *st, key_t x) {
    list_st* temp = (list_st*)malloc(sizeof(list_st));
    if(temp==NULL) {
        printf("stack is empty"); return;
    }
    temp->data=x;
    temp->next=st->top;
    st->top=temp;
}

key_t stack_pop(stack *st) {
    if (stack_is_empty(st)) { printf("empty\n"); return -1; }
    key_t value = st->top->data;
    list_st *temp = st->top;
    st->top=st->top->next;
    free(temp);
    return value;
}

//поп только не удаляет элемент круто да
key_t stack_peek(stack *st) {
    if(stack_is_empty(st)) { printf("empty"); return 1; };
    return st->top->data;
}

void stack_delete(stack *st) {
    if (stack_is_empty(st)) { return; }
    while (st->top) {
        list_st *temp = st->top;
        st->top = st->top->next;
        free(temp);
    }
}

node* create_node(int data){
	node *tmp = (node*)malloc(sizeof(node));
	tmp -> data = data;
	tmp -> left = NULL;
	tmp -> right = NULL;
	return tmp;
}
void insert(node **root, int data){
	if(root == NULL) return;
	if(*root == NULL){
		*root = create_node(data);  
		return;
	}
	if(((*root) -> data) < data){
		insert(&((*root) -> left), data);
	}else if(((*root) -> data) >= data){
		insert(&((*root) -> right), data);
	}
}

void print_tree(node *root){
	if(root == NULL) return;
	print_tree(root -> left);
	printf("%d ", root -> data);
	print_tree(root -> right);
}

int sum_tree(node *root){
	if(root == NULL) return 0;
	return sum_tree(root -> left) + sum_tree(root -> right) + root -> data;
}
int max_depth(node *root){
	if(root == NULL) return 0;
	int l = max_depth(root -> left);
	int r = max_depth(root -> right);
	return (l > r ? l : r) + 1;
}

int is_mirror(node* left, node* right) {
    if (left == NULL && right == NULL) return 1;
    if (left == NULL || right == NULL) return 0;
    return (left->data == right->data) &&
           is_mirror(left->left, right->right) &&
           is_mirror(left->right, right->left);
}

int is_symmetric(node* root) {
    if (root == NULL) return 1;
    return is_mirror(root->left, root->right);
}

node* search(node *root, int x){
	if(root == NULL) return NULL;
	stack* st = create_stack();
	node *tmp = root;
	while(tmp != NULL){
		if(tmp -> data == x) return tmp;
		if(tmp -> right) stack_push(st, (tmp->right));
		if(tmp -> left) stack_push(st, (tmp->left));
		if(stack_pop(st)) tmp = NULL;
	}
	return tmp;
}
