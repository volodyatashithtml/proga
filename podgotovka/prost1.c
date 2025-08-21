/*
Простые задачи
1) Найти все простые число от 2 до n
2) Проверить, является ли матрица симметричной относительно побочной диагонали
3) Даны две строки, проверить, является ли первая перестановка второй
4) Даны две строки, представляющие запись длинного числа, сравнить их 
*/

/*

1 0
0 1

a00 == a11


1 1 0
1 0 1
0 1 1

a00 == a22   2 = n - i - 1 2 = n - j - 1
a01 == a12   1 = n - i - 1
a10 == a21


1 1 1 0
1 1 0 1
1 0 1 1
0 1 1 1
*/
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

int proverka_simetr(int n,int matrix[n][n]){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(matrix[i][j] != matrix[n - i - 1][n - j - 1]){
                fprintf(stderr, "matrix not simetr: ");
                return 0;
            } 
        }
    }
    return 1;
}
int main(){
    int n = 4;
    int matrix[n][n];
    init_matrix(n, matrix);
    putchar('\n');
    print_matrix(n, matrix);
    putchar('\n');
    printf("%d", proverka_simetr(n, matrix));
    
}