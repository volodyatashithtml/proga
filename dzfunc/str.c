#include <stdio.h>
//Соеденить две строки
int stroka(char first[256], char second[256], int i, int j){
    for(int t = 0; t < j; t++){
        first[t + i] = second[t];
    }
    for(int t = 0; t < i + j; t++){
        printf("%c ", first[t]);
    }
}
int main(){
    int i = 0, j = 0;
    char c, d, first[256], second[256];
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
    stroka(first, second, i, j);
    return 0;
}