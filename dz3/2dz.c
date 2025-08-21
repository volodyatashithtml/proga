//Соеденить две строки
#include <stdio.h>
int main(){
    char c, d, first[256], second[256];
    int i = 0, j = 0;
    while(1){
        c = getchar();
        if(c == '\n'){
            break;
        }
        first[i++] = c; 
    }
    while(1){
        d = getchar();
        if(d == '\n'){
            break;
        }
        second[j++] = d;
    }
    for(int t = 0; t < j; t++){
        first[t + i] = second[t];
    }
    for(int t = 0; t < i + j; t++){
        printf("%c ", first[t]);
    }
    return 0;
}