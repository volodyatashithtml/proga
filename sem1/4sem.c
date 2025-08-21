#include <stdio.h>
// числа фибоначи
// 0 1 1 2 3 5 8 13 21 34

int main(){
    int n, fibn, fibprev = 1, fibprevprev = 0;
    scanf("%d", &n);
    if (n == 1){
        fibn = 0;
    } else if (n == 2){
        fibn = 1;
    }
    for(int i = 2; i < n; i++){
        fibn = fibprevprev + fibprev;
        fibprevprev = fibprev;
        fibprev = fibn;
    }
    printf("%d", fibn);
}