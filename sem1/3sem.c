#include <stdio.h>
// найти факториал числа
int main(){
    int num, fact;
    scanf("%d", &num);
    fact = num;
    for(int i = 1; i < num; i++){
        fact = fact * (num - i);

    }
    printf("%d", fact);

}