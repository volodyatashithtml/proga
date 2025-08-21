#include <stdio.h>

int main(){
    char c;
    int count = 0;
    while ((c = getchar()) != '\n'){
        if (count < 0){
            break;
        } else{
            if (c == '('){
                count++;
            } else if (c == ')'){
                count--;
            }
        }
        printf("%d\n", count);
    }
    if (count != 0){
        printf("NOOOO");

    } else printf("YEES");
    return 0;
}