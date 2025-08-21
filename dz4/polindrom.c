#include <stdio.h>

void proverka(char *mas, int n){
    int flag = 0;
    for(int i = 0; i < n/2; i++){
        if(mas[n - (n - i)] != mas[n - i - 1]){
            break;
        } else{
            flag = 1;
        }
    }
    if(flag == 1){
        printf("polindrom");
    } else{
        printf("ne polindrom");
    }
}

int main(){
    int n = 0;
    char c, mas1[100];
    while((c = getchar()) != '\n' && n < 99){
        mas1[n] = c;
        n++;
    }
    mas1[n] = '\0';
    proverka(mas1, n);
    return 0;
}