#include <stdio.h>

int main(){
    int buf2, num_2, dvoika = 1, num_10 = 0, buf;
    scanf("%d", &num_2);
    while(num_2 > 0){
        buf2 = num_2 % 10;
        buf = buf2 * dvoika;
        num_10 += buf;
        num_2 /= 10;
        dvoika *= 2;
    }
    printf("%d", num_10);
    return 0;
}