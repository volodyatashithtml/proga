#include <stdio.h>
void sumStrok(int n, int m, int matrix[n][m]){
    int max, sum = 0, ind_i;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            sum += matrix[i][j];
        }
        if(sum > max){
            max = sum;
            ind_i = i;
        }
        sum = 0;
    }
    printf("Максимальная сумма в строке %d - %d\n", ind_i, max);
}
int main(){
    int n, m, sum = 0, max;
    scanf("%d %d", &n, &m);
    int matrix[n][m];
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            scanf("%d", &matrix[i][j]);
        }
    }
    sumStrok(n, m, matrix);
    return 0;
}