#include <stdio.h>

int perevod(int num10){
    int ost[32], n;
    for(n = 0; num10 > 0; n++){
        ost[n] = num10 % 2;
        num10 /= 2;
    }
    for(int i = n - 1; i >= 0; i--){
        printf("%d", ost[i]);
    }
}
int main(){
    int num10;
    scanf("%d", &num10);
    perevod(num10);
}