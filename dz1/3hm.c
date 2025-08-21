#include <stdio.h>

int main(){
    int x, y;
    scanf("%d", &x);
    while(x > 0){
        y = x % 10;
        printf("%d", y);
        x /= 10;
    }
    printf("\n");
    return 0;
}