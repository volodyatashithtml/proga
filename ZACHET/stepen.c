#include <stdio.h>

/*

2^5 = 2^2 * 2^2 * 2 = (2^2)^2 * 2
2^10 = 2^2 * 2^2 * 2^2 * 2^2 * 2 = (2^2)^4 * 2

2^4 = 2^2 * 2^2

четные
2^n = (2^2)^(n/2)
нечетные
2^n = (2^2)^((n/2) + 1)

*/
double stepen(double x, int n){
    int flag_min = 0; 
    if(n < 0){
        n *= -1;
        flag_min = 1;
    }

    int end_loop = n / 2, buf = x;
    for(int i = 0; i < end_loop; i++){
        x = x*x;
        printf("i: %d, x: %f\n", i, x);
    }
    if(n % 2 != 0){
        x *= buf;
    }

    if(flag_min){
        return 1/x;
    }
    return x;
}

int main(){
    printf("%f\n", stepen(2, -4));
}