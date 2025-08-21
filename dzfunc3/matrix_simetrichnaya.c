/*
1 2 3  1 2 3
2 2 1  2 2 1
3 1 2  3 1 2 
*/

#include <stdio.h>
#include <stdlib.h>

void print_matrix(int** matrix, int n){
    for(int i = 0 ; i < n ; ++i){
        for(int j = 0 ; j < n ; ++j){
            printf("%d ", matrix[i][j]);
        }
        putchar('\n');
    }
    return;
}

void simetriya(int **matrix, int n){
    int flag = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(matrix[i][j] == matrix[j][i]){
                flag = 1;
            }
        }
    }
    if(!flag){
        printf("no\n");
    } else{
        printf("yes\n");
    }

}
int main(){
    int n;
    scanf("%d", &n);
    int **matrix = (int**)malloc(n * sizeof(int*));
    for(int i = 0; i < n; i++){
        matrix[i] = (int*)malloc(n * sizeof(int));
        for(int j = 0; j < n; j++){
            scanf("%d", &matrix[i][j]);
        }
    }
    simetriya(matrix, n);
    print_matrix(matrix, n);

}