#include <stdio.h>

// Вводим н, затем н чисел, найти максимальное
int main(){
    int n, buf, max;
    scanf("%d", &n);
    scanf("%d", &max);
    for(int i = 1; i < n; i++){
        scanf("%d", &buf);
        if (buf > max){
            max = buf;
        }
    }
    printf("%d", max);
}