#include <stdio.h>

int main(){
    //Есть число, разбить его на простые делители
    int num;
    scanf("%d", &num);
    for(int i = 2; num != 1;){
        if (num % i == 0){
            int flag = 1;
            for (int j = 2; j*j <= i; j++){
                if (i % j == 0){
                    flag = 0;
                    break;
                }
            }
            if (flag){
                num /= i;
                printf("%d", i);
            }
        } else {
            i++;
        }
    }
}