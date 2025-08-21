#include <stdio.h>
#include <stdlib.h>

void print_matrix(double** matrix, int n){
    for(int i = 0 ; i < n ; ++i){
        for(int j = 0 ; j < n ; ++j){
            printf("%f ", matrix[i][j]);
        }
        putchar('\n');
    }
    return;
}
void gaus(double** matrix, int n){
    /*
    1 элемент не нулевой -> делим сам на первый элемент строку -> умножаем единичку на число снизу и обнуляем
    и так далее
    1 элемент нулевой -> переставляем строки местами -> ебашим первый цикл
    7 49/5 14/5 /5 * 4 отнимаем от второй строки 
    0 1 хуй хуй делим на хуй получаем 1 домнажаем 
    0 хуй хуй
    2 * 2,
    1 2 3 4
    2 3 4 5
    3 4 5 6
    4 5 6 7
    588
    */
    for(int i = 0; i < n; i++){
        if(matrix[i][i] == 0){
            int flag = 0;
            for(int f = i + 1; f < n; f++){
                if(matrix[f][i] != 0){
                    flag = 1;
                    double* buf = matrix[i];
                    matrix[i] = matrix[f];
                    matrix[f] = buf; 
                }
            }
            if(!flag){
                continue;
            }
        }
        for(int j = i + 1; j < n; j++){
            double q = matrix[j][i] / matrix[i][i];
            for(int k = 0; k < n; k++){
                matrix[j][k] -= matrix[i][k] * q; 
            }
        }
    }
}
int main() {

    int n;
    scanf("%d", &n);
    double** matrix = (double**)malloc(n * sizeof(double*));
    for(int i = 0 ; i < n ; ++i){
        matrix[i] = (double*)malloc(n * sizeof(double));
        for(int j = 0 ; j < n ; ++j){
            scanf("%lf", &matrix[i][j]); 
        }
    }
    print_matrix(matrix, n);
    putchar('\n');
    gaus(matrix, n);
    print_matrix(matrix, n);
    for(int i = 0 ; i < n ; i++){
        free(matrix[i]);        
    }
    free(matrix);
    return 0;
}



//нененене не через динамические, древнее дз
// так нахуй звездочки
// дз еще древнее, мы на нем еще функции не прошли
// 