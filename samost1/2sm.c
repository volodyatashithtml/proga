#include <stdio.h>

int main(){
    int count, firstmax = 0, secondmax = 0, num;
    scanf("%d", &count);
    for(count; count > 0; count--){
        scanf("%d", &num);
        if(num > firstmax){
            secondmax = firstmax;
            firstmax = num;
        }
        if(firstmax > num && secondmax < num){
            secondmax = num;
        }
    }
    printf("%d\n", secondmax);
    return 0;
}


