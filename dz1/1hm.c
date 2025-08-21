#include <stdio.h>


int main(){
    int num1, num2, flag = 1;
    char c;
    c = getchar();
    num1 = c - '0';
    while((c = getchar()) != '\n'){
        num2 = c - '0';
        if (num2 < num1){
            flag = 0;
            break;
        }
        num1 = num2;
    }
    if (flag == 1){
        printf("YES");
        
    } else{
        printf("No");
    }
    return 0;
}
