#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE 64

/*
6. Проверка строки на вещественное число и преобразование:
Входные данные:
 • Строка, представляющая потенциальное вещественное число.
Выходные данные:
 • Вещественное число, если строка корректно его представляет.
 • Сообщение об ошибке, если строка не является вещественным числом.
*/
void readword(){
    int n = DEFAULT_SIZE, i = 0, c;
    char *number = calloc(n, sizeof(char)), k = 0;
    if(number == NULL){
        free(number);
        //return NULL;
    }
    while(1){
        c = getchar();
        if(c == '\n' || c == ' '){
            break;
        }
        if(i == n - 1){
            n += DEFAULT_SIZE;
            number = realloc(number, n * sizeof(char));
            if(number == NULL){
                //return NULL;
            }
        }
        number[i++] = c;
        k++;
    }
    int flag1= 0, j = 0;
    if(number[j] == '.'){
        for(int l = j + 1; l < k; l++){
            if(number[l] >= '0' & number[l] <= '9'){
                flag1 = 1;
            }
        }
        if(flag1){
            printf("Число вещественное");
        } else {
            printf("Error");
        }
    } else {
        for(j; number[j] != '.'; j++){
            if(number[j] == '-' && j == 0){
                continue;
            }
            if(number[j] >= '0' & number[j] <= '9'){
                flag1 = 1;
            } else {
                printf("Error do tochki");
                flag1 = 0;
                break;
            }
        }   
        if(flag1 == 1){
            for(int l = j + 1; l < k; l++){
                if(number[l] >= '0' & number[l] <= '9'){
                    flag1 = 1;
                }
            }
            printf("Число вещественное");
        } else {
            printf("Error flag1");
        }
    }
    
}

int main(){
    readword();
}
