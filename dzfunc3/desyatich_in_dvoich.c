#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE 40

void perevod(int num){
    if(num == 0){
        return;
    }
    perevod(num / 2);
    printf("%d", num % 2);
    
}


int main(){
    int num;
    scanf("%d", &num);
    perevod(num);
    putchar('\n');
}