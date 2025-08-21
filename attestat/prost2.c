#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DEFAULT_SIZE_WORD 32
/*
 2. Сумма двух чисел, представленных строками:
Входные данные:
 • Две строки, каждая из которых представляет число.
Выходные данные:
 • Строка, представляющая сумму этих чисел.
*/
char* readword(){
    int n = DEFAULT_SIZE_WORD, i = 0, c;
    char *word1 = calloc(n, sizeof(char));
    if(word1 == NULL){
        free(word1);
        return NULL;
    }
    while(1){
        c = getchar();
        if(c == '\n'){
            break;
        }
        if(i == n - 1){
            n += DEFAULT_SIZE_WORD;
            word1 = realloc(word1, n * sizeof(char));
            if(word1 == NULL){
                return NULL;
            }
        }
        word1[i++] = c;
    }
    word1[i] = '\0';
    return word1;
}

void perevod(char *mass){
    if (mass[0] == '-'){
        for(int i = 1; mass[i] != '\0'; i++){
            mass[i] -= '0';
        }
    } else{
        for(int i = 0; mass[i] != '\0'; i++){
            mass[i] -= '0';
        }
    }
}
int perevoInNum(char *mass){
    int num = 0, n, ten = 1;
    if(mass[0] == '-'){
        for(n = 1; mass[n] != '\0'; n++);
        int buf = n - 1;
        for(int i = 0; i < buf - 1; i++){
            ten *= 10;
        }
        perevod(mass);
        for(int i = 1; i < n; i++){
            num += mass[i] * ten;
            ten /= 10;
        }
        num /= -1;
    } else {
        n = strlen(mass);
        int buf = n;
        for(int i = 0; i < buf - 1; i++){
            ten *= 10;
        }
        perevod(mass);
        for(int i = 0; i < n; i++){
            num += mass[i] * ten;
            ten /= 10;
        }
    }
    free(mass);
    return num;
}
int summ(){
    char *mas1 = readword();
    char *mas2 = readword();
    int num1 = perevoInNum(mas1);
    int num2 = perevoInNum(mas2);
    return num1 + num2;
    free(mas1);
    free(mas2);
}

void* perevodNum2(){
    int num_res = summ(), n = DEFAULT_SIZE_WORD, n1 = 0, temp = num_res, i = 0;
    int *mas = malloc(n* sizeof(char));
    if(mas == NULL){
        return NULL;
    }
    if(num_res == 0){
        mas[i] = 0;
        printf("%d\n", mas[i]);
        free(mas);
    } else if(num_res > 0){
        for(n1 = 1; temp > 0; n1++){
            temp /= 10;
        }
        for(i = n1 - 1; i > 0; i--){
            mas[i] = num_res % 10;
            num_res /= 10;
        }
        for(int i = 1; i < n1; i++){
            printf("%d", mas[i]);
        }
        free(mas);    
    } else if(num_res < 0){
        temp = -temp;
        num_res = -num_res;
        for(n1 = 1; temp > 0; n1++){
            temp /= 10;
        }
        for(i = n1 - 1; i > 0; i--){
            mas[i] = num_res % 10;
            num_res /= 10;
        }
        putchar('-');
        for(int i = 1; i < n1; i++){
            printf("%d", mas[i]);
        }
        free(mas);
    }
    for(n1 = 0; temp > 0; n++){
        temp /= 10;
    }
}
int main(){
    perevodNum2();
}
