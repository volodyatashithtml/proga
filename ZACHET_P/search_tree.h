#include <stdio.h>
#include <stdlib.h>
#//include "queuenstack.h"

//бинарное дерево поиска

typedef struct node {
    int data;
    struct node* left; struct node* right;
} node;

node *tree_create_node(int data) {
    node* temp = (node*)malloc(sizeof(node));
    temp->data=data;
    temp->left=NULL;
    temp->right=NULL;
    return temp;
}

void tree_insert(node **root, int x) {
    if (*root==NULL) {
        *root=tree_create_node(x);
        return;
    }
    if ((*root)->data>x) {
        tree_insert(&((*root)->left), x);
    }
    if ((*root)->data<x) {
        tree_insert(&((*root)->right), x);
    }
}

void tree_print(node* root) {
    if (root==NULL) { return; }
    tree_print(root->left);
    printf("%d ", root->data);
    tree_print(root->right);
}

int tree_sum(node* root) {
    if (root==NULL) {return 0;}
    return tree_sum(root->left) + tree_sum(root->right) + root->data;
}

int tree_depth(node* root) {
    if(root==NULL) { return 0; }
    int l = tree_depth(root->left);
    int r = tree_depth(root->right);
    return 1 + (l>r ? l: r); // условие ? если условие правда: если условие ложь
}

node* tree_search(node* root, int x) {
    if (root==NULL) { return NULL; }
    if (root->data==x) { return root; } 
    if (x < root->data) { 
        return tree_search(root->left, x);
    }
     return tree_search(root->right, x);
}

node* tree_min(node* root) {
    if (root==NULL) { printf("empty\n"); return NULL; }
    if (root->left==NULL) {
        return root;
    } 
    return tree_min(root->left);
}

node* tree_max(node *root) {
    if(root==NULL) { printf("empty\n"); return NULL; }
    if (root->right==NULL) {
        return root;
    }
    return tree_max(root->right);
}

void delete_tree(node **root) {
    if (root==NULL) { 
        return;
    }
    delete_tree(&((*root)->left));
    delete_tree(&(*root)->right);
    free(*root);
    *root=NULL;
}



void tree_delete_element(node **root, node **elm) {
    if (*elm==NULL || *root==NULL) { printf("tell me why?\n"); return; }



if ((*elm) == (*root)) {
    // Случай 1: Корень не имеет потомков
    if ((*root)->left == NULL && (*root)->right == NULL) {
        free(*root);
        *root = NULL;
        return;
    }

    // Случай 2: Корень имеет только правого потомка
    if ((*root)->left == NULL && (*root)->right != NULL) {
        node* temp = *root;
        *root = (*root)->right;  // Новый корень — правый потомок
        free(temp);
        return;
    }

    // Случай 3: Корень имеет только левого потомка
    if ((*root)->left != NULL && (*root)->right == NULL) {
        node* temp = *root;
        *root = (*root)->left;  // Новый корень — левый потомок
        free(temp);
        return;
    }

    // Случай 4: Корень имеет двух потомков
    if ((*root)->left != NULL && (*root)->right != NULL) {
        // Находим минимальный элемент в правом поддереве
        node* rmin = tree_min((*root)->right);
        
        // Переносим значение минимального элемента в корень
        (*root)->data = rmin->data;
        
        // Рекурсивно удаляем минимальный элемент из правого поддерева
        tree_delete_element(&(*root)->right, &rmin);
        return;
    }
}




    node *parent = *root; int flag=2;
    while(1) {
        if (parent->right==(*elm)) {flag=1; flag=1;break;}
        if (parent->left==(*elm)) {flag=0;break;}
        if (parent->data < (*elm)->data) {
            parent = parent->right;
        }
        else {
            parent = parent->left;
        }
    }

    if ((*elm)->left==NULL && (*elm)->right==NULL) {
        if (parent->left==(*elm)) {
            parent->left=NULL;
        }
        else { parent->right=NULL; }
        free(*elm); return;
    }

    if ((*elm)->right!=NULL && (*elm)->left==NULL) {
        if (flag==1) parent->right = (*elm)->right;
        if (!flag) parent->left = (*elm)->right; 
        free(*elm); return;
    }

    if ((*elm)->left!=NULL && (*elm)->right==NULL) {
        if (!flag) parent->left = (*elm)->left; 
        if (flag==1) parent->right = (*elm)->left;
        free(*elm); return;
    }

    if ((*elm)->right!=NULL && (*elm)->left!=NULL) {
        node *temp = (*elm)->right;
        node *newelm = tree_min(temp);
        if (flag==1) {
            parent->right=newelm;
        }
        else if(flag==0) {
            parent->left=newelm;
        }
        newelm->left=(*elm)->left;
        if ((*elm)->right==newelm) {
            newelm->right=NULL;
        }
        else {
            newelm->right=(*elm)->right;
        }
        free(*elm); return;
    }
}

int is_balanced(node* root) {
    if(root==NULL) { return 0; }
    int l = is_balanced(root->left);
    int r = is_balanced(root->right);
    if (r>l) {
        if (r>l+1) {
            return 0;
        }
        return 1+r;
    }
    else {
        if (l>r+1) {
            return 0;
        }
        return 1+l;
    }
} // return 0 if not balanced and return depth if balanced

int tree_ancestor (node *tree, int x, int y) {
    if (tree==NULL) {
        return -1;
    }
    if ((x<tree->data && y>tree->data) || (x>tree->data && y<tree->data)) {
        return tree->data;
    }
    if (tree->left!=NULL) {
        if (tree->left->data == x || tree->left->data == y) {
        return tree->data;
        }
    }
    if (tree->right!=NULL) {
        if (tree->right->data == x || tree->right->data == y) {
        return tree->data;
        }
    }
    int left = tree_ancestor(tree->right, x, y);
    int right = tree_ancestor(tree->left, x, y);
    if (left != -1) {
        return left;
    }
    else {
        return right;
    }
}

void print_level(node *tree, int level) {
    if (tree == NULL) return; 
    if (level == 0) { 
        printf("%d ", tree->data);
        return;
    }
    print_level(tree->left, level - 1);
    print_level(tree->right, level - 1);
}

typedef struct nodee {
    int data; struct nodee *next;
} nodee;

typedef struct stack {
    nodee* top;
} stack;

stack *create_stack() {
    stack *st = (stack*)malloc(sizeof(stack));
    if (!st) { return NULL; }
    st->top=NULL;
    return st;
}

int stack_is_empty(stack *st) {
    return st->top == NULL;
}

void stack_push(stack *st, int x) {
    nodee* temp = (nodee*)malloc(sizeof(nodee));
    if(temp==NULL) {
        printf("stack is empty"); return;
    }
    temp->data=x;
    temp->next=st->top;
    st->top=temp;
}

int stack_pop(stack *st) {
    if (stack_is_empty(st)) { printf("empty\n"); return -1; }
    int value = st->top->data;
    nodee *temp = st->top;
    st->top=st->top->next;
    free(temp);
    return value;
}

void stack_delete(stack *st) {
    if (stack_is_empty(st)) { return; }
    while (st->top) {
        nodee *temp = st->top;
        st->top = st->top->next;
        free(temp);
    }
}

node* tree_search_loop(node *root, int x) {
    if(!root) {return NULL;}
    if(root->data==x) {return root;}
    stack *st = create_stack();
    stack_push(st, root->data);
    while(!stack_is_empty(st)) {
        int p = stack_pop(st);
        if(!root) {return NULL;}
        if (x<p) {
            root=root->left;
            stack_push(st, root->data);
        }
        else if (x>p) {
            root=root->right;
            stack_push(st, root->data);
        }
        else if (x==p) {
            stack_delete(st); return root;
        }
    }
    stack_delete(st);
    return NULL;
}


int isMirror(node* t1, node* t2) {
    if (!t1 && !t2) return 1;
    if (!t1 || !t2) return 0;
    return (t1->data == t2->data) && isMirror(t1->left, t2->right) && isMirror(t1->right, t2->left);
}

// Функция проверки симметрии дерева
int isSymmetric(node* root) {
    if (!root) return 1;
    return isMirror(root->left, root->right);
}
