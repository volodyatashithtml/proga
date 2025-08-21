#include <stdio.h>

int main(){
    int buf, num, reverse, num_not_trash;
    scanf("%d", &num);
    num_not_trash = num;
    if (num_not_trash < 10){
        printf("YEES");
    } else{
        for(int i = 1; num > 0; i++){
            if(i == 1){
                buf = num % 10;
                reverse = buf * 10;
                num /= 10;
            }
            buf = num % 10;
            reverse = (reverse + buf) * 10;
            num /= 10;
        }
        reverse /= 10;
        if (num_not_trash == reverse){
            printf("YESS");
        } else {
            printf("NOO");
        }
    }
    return 0;
}