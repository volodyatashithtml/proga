/*
void delete_node(node **root){
    if(root == NULL || *root == NULL) return;
    if((*root) -> left == NULL && (*root) -> right == NULL){
        free(*root);
        *root = NULL;
        return;
    }
    if((*root) -> left != NULL && (*root) -> right != NULL){
        node *tmp = (*root) -> left;
        while(tmp -> right != NULL) { parent = tmp; tmp = tmp -> right; }
        (*root) -> data = tmp -> data;
        parent -> right = tmp -> left;
        free(tmp);
        return;
    }
    if((*root) -> left != NULL){
        node *tmp = *root;
        (*root) = (*root) -> left;
        free(tmp);
    }
    if((*root) -> rigth != NULL){
        node *tmp = *root;
        (*root) = (*root) -> right;
        free(tmp);
    }
}

void delete(node **root, int x){
    if(root == NULL || *root == NULL) return;
    node *tmp = *root, **parent = root
    while(tmp != NULL){
        if(tmp -> data > x){
            parent = &(*parent) -> left;
            tmp = tmp -> left;
        } else if(tmp -> data < x){
            parent = &(*parent) -> right;
            tmp = tmp -> right;
        } else {
            delete_node(parent);
            return;
        }
    }
}

void delete_tree(node **root){
    if(*root == NULL || root = NULL) return; 
    delete_node(&((*root) -> left));
    delete_node(&((*root) -> right));
    free(root);
    return;
}

СЕМЕСТРОВКАААААА
Словарь на основе красного-черного дерева

*/
