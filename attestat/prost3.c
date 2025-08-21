#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DEFAULT_SIZE_WORD 32
/*
 3. Извлечение подматрицы из матрицы m x n:
Входные данные:
 • Матрица размера m x n.
 • Четыре целых числа: i, j, k, l, где i, j — начальная позиция подматрицы, а k, l — ее размер.
Выходные данные:
 • Подматрица размера k x l, начинающаяся с позиции (i, j) в исходной матрице.
*/
void dealloc(int **ptr, int n) { 
    int i = 0; 
    while (i < n) free(ptr[i++]); 
    free(ptr); 
} 

void print_matrix(int **matrix, int k, int l){
    for(int i = 0 ; i < k ; ++i){
        for(int j = 0 ; j < l ; ++j){
            printf("%d ", matrix[i][j]);
        }
        putchar('\n');
    }
}

void new_matr(int **matrix, int k, int l, int i, int j){
    int **new_matrix = (int**)malloc(k * sizeof(int*));
    for(int d = 0; d < k ; ++d){
        new_matrix[d] = (int*)malloc(l * sizeof(int));
        for(int b = 0; b < l ; ++b){
            new_matrix[d][b] = matrix[d + i][b + j];
        }
    }
    print_matrix(new_matrix, k, l);
    dealloc(new_matrix, k);
}
/*
1(0.0) 2(0.1) 3(0.2)
4(1.0) 5(1.1) 6(1.2)
7(2.0) 8(2.1) 9(2.2)
*/
int main(){
    int n, m;
    scanf("%d %d", &n, &m);
    int i, j, k, l;
    scanf("%d %d", &k, &l);
    scanf("%d %d", &i, &j);
    int** matrix = (int**)malloc(n * sizeof(int*));
    for(int d = 0 ; d < n ; ++d){
        matrix[d] = (int*)malloc(m * sizeof(int));
        for(int b = 0 ; b < m ; ++b){
            scanf("%d", &matrix[d][b]); 
        }
    }
    putchar('\n');
    new_matr(matrix, k, l, i, j);
    dealloc(matrix, n);
}