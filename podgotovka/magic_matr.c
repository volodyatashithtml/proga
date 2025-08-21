#include <stdio.h>
#include <stdlib.h>

void init_matrix(int n, int matrix[n][n]){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            scanf("%d", &matrix[i][j]);
        }
    }
}

void print_matrix(int n, int matrix[n][n]){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            printf("%d ", matrix[i][j]);
        }
        putchar('\n');
    }
}

int magic_matr(int n, int matrix[n][n]){
    int magic_sum = 0, buffer = 0;

    for(int i = 0; i < n; i++){
        magic_sum += matrix[i][i];
    }
    for(int i = 0; i < n; i++){
        buffer += matrix[i][n - i - 1];
    }

    if(magic_sum != buffer){
        return 0;
    }

    for(int i = 0; i < n; i++){
        int row_sum = 0;
        for(int j = 0; i < n; j++){
            row_sum += matrix[i][j];
        }
        if(row_sum != magic_sum){
            return 0;
        }
    }

    for(int i = 0; i < n; i++){
        int colmn_sum = 0;
        for(int j = 0; i < n; j++){
            colmn_sum += matrix[j][i];
        }
        if(colmn_sum != magic_sum){
            return 0;
        }
    }
    
    return 1;


}

int main(){
    int n = 3;
    int matrix[n][n];
    init_matrix(n, matrix);
    putchar('\n');
    printf("%d", magic_matr(n, &(*matrix)));
}