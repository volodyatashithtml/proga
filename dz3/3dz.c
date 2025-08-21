#include <stdio.h>

int main(){
    int m, n, k;
    scanf("%d", &m);
    scanf("%d", &n);
    scanf("%d", &k);
    int mas1[m][n], mas2[n][k], mas_res[m][k];
    for(int i = 0; i < m; i++){
        for(int j = 0; j < n; j++){
            scanf("%d", &mas1[i][j]);
        }
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < k; j++){
            scanf("%d", &mas2[i][j]);
        }
    }
    for(int i = 0; i < m; i++){
        for(int j = 0; j < k; j++){
            mas_res[i][j] = 0;
        }
    }
    for(int i = 0; i < m; i++){
        for(int j = 0; j < k; j++){
            for(int l = 0; l < n; l++){
                mas_res[i][j] += mas1[i][l] * mas2[l][j]; 
            }
        }
    }
    for(int i = 0; i < m; i++){
        for(int j = 0; j < k; j++){
            printf("%d ", mas_res[i][j]);
        }
        printf("\n");
    }
    return 0;
}