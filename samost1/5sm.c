//вычислить сумму 1 + 1/4 + 1/9+…+1/n^2 с точностью до 3 знаков после запятой
#include <stdio.h>

int main(){
    double n = 1, res1 = 0, res2 = 0, pogresh = 0.001;
    while(1){
        res1 += 1 / (n * n);
        if (res1 - res2 < pogresh){
            break;
        }
        n++;
        res2 = res1;
    }
    printf("%.3f", res2);
    return 0;
}