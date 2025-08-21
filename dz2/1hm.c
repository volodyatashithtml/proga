
#include <stdio.h>
// Вводится число n, найти все совершенные числа до числа N

int main(){
    int n;
    scanf("%d", &n);
    for(int numb = 2; numb <= n; numb++){
        int summ = 0;
        for(int del = 1; del <= numb / 2; del++){
            if(numb % del == 0){
                summ += del;
            }
        }
        if(numb == summ){
            printf("%d", numb);
        } 
    }
    return 0;
}
