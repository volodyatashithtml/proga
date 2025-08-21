/*
Деревья
typedef struct node{
    int data;
    struct node* left, right;

} node;

сумаа всех узлов 1 + 2 +... 2^n-1 = 2^n - 1

void insert(node **root, int x){
    if(root == NULL) return;
    if(*root == NULL){
        *root = create_node(x);
        return;
    }
    if((*root) -> data > x){
        insert(&((*root) -> left), x);
    } else {
        insert(&((*root) -> right), x);
    }
}

void print_tree(node *root){
    if(root == NULL) return;
    print_tree(root -> left);
    printf("%d", root -> data);
    print_tree(rott -> right) 
}

int sum_tree(node *root){
    if(root == NULL) return 0;
    return sum_tree(root -> left) + sum_tree(root -> right) + root -> data;
}

int max_d(node *root){
    if(root == NULL) return 0;
    int l = max_d(root -> left);
    int r = max_d(root -> right);
    return (r > l ? r : l) + 1;
}


node *search(node *root, int x){
    if(root == NULL) return NULL;
    Stack st;
    init(&st);
    node *tmp = root;
    while(tmp != NULL){
        if(tmp -> data == x) return tmp;
        if(tmp -> right) push(&st, tmp -> right); // stack change na uzly dereva
        if(tmp -> left) push(&st, tmp -> left);    
        if(pop(&st, &tmp) == 1){
            tmp = NULL;
        }
    }
    return tmp;
}


*/