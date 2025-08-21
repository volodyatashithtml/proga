#include <stdio.h>

int main(){
    //Дано число х, найти ближайшую степень двойки, не превосходящую х
    int i = 1, x, step = 2, count = 0, buf;
    scanf("%d", &x);
    while(1){
        buf = step;
        if (x < buf){
            break;
        } else if(x == buf){
            count++;
            break;
        } else if (x > buf){
            step *= 2;
        }
        count++;
    }
    printf("%d\n", count);

    return 0;
}

