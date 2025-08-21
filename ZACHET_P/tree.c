#include <stdio.h>

#include "search_tree.h"

int main(){
    node* root = NULL;
    tree_insert(&root, 2);
    tree_insert(&root, 1);
    tree_insert(&root, 2);
    tree_insert(&root -> left, 3);
    tree_insert(&root -> left, 4);
    tree_insert(&root -> right, 4);
    tree_insert(&root -> right, 3);
    tree_print(root);
    printf("\n");
    printf("sum = %d\n", tree_sum(root));
    printf("depth = %d\n", tree_depth(root));
    printf("is symmetric = %d\n", isSymmetric(root));
    // printf("search 10 = %d\n", tree_search(root, 10)->data);
    // printf("search 5 = %d\n", tree_search(root, 5)->data);
    // printf("search 15 = %d\n", tree_search(root, 15)->data);
    // printf("search 3 = %d\n", tree_search(root, 3)->data);
    // printf("search 7 = %d\n", tree_search(root, 7)->data);
    // printf("search 12 = %d\n", tree_search(root, 12)->data);
    // printf("search 17 = %d\n", tree_search(root, 17)->data);
    // printf("search 1 = %d\n", tree_search(root, 1)->data);
    // printf("search 4 = %d\n", tree_search(root, 4)->data);
    // printf("search 6 = %d\n", tree_search(root, 6)->data);
    // printf("search 8 = %d\n", tree_search(root, 8)->data);
    // printf("search 11 = %d\n", tree_search(root, 11)->data);
    // printf("search 13 = %d\n", tree_search(root, 13)->data);
    // printf("search 16 = %d\n", tree_search(root, 16)->data);
    // printf("search 18 = %d\n", tree_search(root, 18)->data);
    // printf("search 2 = %d\n", tree_search(root, 2)->data);
}