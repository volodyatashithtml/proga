#include <stdio.h>

int sedlo(int n, int m, int mass[n][m]){
    int sedl = 0, k;
    for(int i = 0; i < n; i++){
        int min_row = mass[i][0];
        int ind_j = 0;
        for(int j = 0; j < m; j++){
            if(mass[i][j] < min_row){
                min_row = mass[i][j];
                ind_j = j;
            }
        }
        int max_col = min_row;
        for(k = 0; k < n; k++){
            if(mass[k][ind_j] > max_col){
                max_col = mass[k][ind_j];
            }
        }
        if(max_col == min_row){
            sedl = 1;
            printf("Седловая точка есть %d", max_col);
        }
    }
    if(!sedl){
        printf("Седловой точки нет\n");
    }
}
int main(){
    
    int n, m;
    scanf("%d %d", &n, &m);
    int mass[n][m];
    for(int i = 0 ; i < n; i++){
        for(int j = 0 ; j < m; j++){
            scanf("%d", &mass[i][j]);
        }
    }
    sedlo(n, m, mass);
    return 0;
    
}