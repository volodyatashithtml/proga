#include <stdio.h>

// найти n число в последовательности 1 22 333 4444…
// 1 2 2 3 3 3 4 4 4 4 5 5 5 5 5
// 1 2 2 3 3 3 4 4 4 4 5 5 5 5 5
// 5 = 1 + 2 + 3 перебор 

int main(){
    int n, buf = 1, buf1 = 1;
    scanf("%d", &n);
    while(1){
        if(buf >= n){
            break;
        }
        buf1++;
        buf += buf1;
    }
    printf("%d", buf1);
    return 0;

}