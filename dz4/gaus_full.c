#include <stdio.h>
void gaus(int n, double matrix[n][n]){
    for(int i = 0; i < n; i++){
        if(matrix[i][i] == 0){
            int flag = 0;
            for(int f = i + 1; f < n; f++){
                if(matrix[f][i] != 0){
                    flag = 1;
                    int buf = matrix[i][i];
                    matrix[i][i] = matrix[f][i]; 
                    matrix[f][i] = buf;
                }
            }
            if(!flag){
                continue;
            }
        }
        for(int j = i + 1; j < n; j++){
            double q = matrix[j][i] /  matrix[i][i];
            for(int k = 0; k < n; k++){
                matrix[j][k] -= matrix[i][k] * q;
            }
        }
    }
}
int main(){
    int n;
    scanf("%d", &n);
    double matrix[n][n];
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            scanf("%lf", &matrix[i][j]);
        }
    }
    gaus(n, matrix);
    putchar('\n');
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            printf("%lf ", matrix[i][j]);
        }
        putchar('\n');
    }
}