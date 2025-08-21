#include <stdio.h>

int main(){
    int n, i, j;
    scanf("%d", &n);
    double matr[n][n];
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            scanf("%lf", &matr[i][j]);
        }
    }
    for(i = 0; i < n - 1; i++){
        for(j = i + 1; j < n; j++){
            double q = matr[j][i] / matr[i][i];
            for(int k = 0; k < n; k++){
                matr[j][k] -= (matr[i][k] * q);
            }
            for(int l = 0; l < n - 1; l++){
                if(matr[i + 1][j] == 0){
                    double buf = matr[i + 1][j];
                    matr[i + 1][j] = matr[i][j];
                    matr[i][j] = buf;
                }
            }
            
        }
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                printf("%g ", matr[i][j]);
            }
            putchar('\n');
        }
        putchar('\n');
    }
    putchar('\n');
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            printf("%g ", matr[i][j]);
        }
        putchar('\n');
    }




    return 0;

}