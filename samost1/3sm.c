#include <stdio.h>

int main(){
    int num1, num2, count = 1, res = 0;
    char c;
    c = getchar();
    num1 = c - '0';
    while((c = getchar()) != '\n'){
        num2 = c - '0';
        if (num2 >= num1){ 
            count++;
        } else {
            if(count > res){
                res = count;
                count = 1;
            }
        }
        num1 = num2;
    } 
    if (count > res){
        res = count;
    } 
    if(res == 0){
        printf("%d", count);
    }else{
        printf("%d\n", res); 
    }
    return 0;
}

