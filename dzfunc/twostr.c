#include <stdio.h>
int podstr(int n1, int n2, int *mas1, int *mas2){
    // первое вхождение -> все последующие сроавниваем ->
    for(int i = 0; i < n1; i++){
        for(int j = 0; j < n2; j++){
            if(mas1[i] == mas2[j]){
                int ind_i = i;
                int ind_j = j;
                for(int k = ind_i, d = ind_j; ;k++, d++){
                    if(mas1[k] != mas2[k]){
                        break;
                    }
                }
            }
        }
    }    

    return 1;
}
//abcddddefg
//dddef
int main(){
    int c, j = 0, i = 0, flag = 1;
    int mas1[256], mas2[256];
    while(1){
        if((c = getchar()) == '\n' || i == 255){
            break;
        }
        mas1[i++] = c;
    }
    mas1[i] = '\0';
    while(1){
        if((c = getchar()) == '\n' || i == 255){
            break;
        }
        mas2[j++] = c;
    }
    mas2[j] = '\0';
    int x = srav(i, j, mas1, mas2);
    printf("%d", x);
    return 0;
}