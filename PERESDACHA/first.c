
/*
Дана строка. Выяснить, является ли она экспоненциально записью числа. Пример "-1.5e-2", "3e10"
*/

#include <stdio.h>
#include <stdlib.h>
#include "word.h"

int proverka(char *expr){
    int i = 0, cnt_e = 0, cnt_dote = 0, cnt_op = 0;
    for(int i = 0; expr[i] != '\0'; i++){
        if(expr[i] == '-' || expr[i] == '+'){
            if(expr[i + 1] == '-' || expr[i + 1] == '+'){
                return 0;
            } else {
                cnt_op ++;
                continue;
            }
        }

        if(expr[i] < '0' || expr[i] > '9'){
            if(expr[i] == 'e' && cnt_e == 0 && cnt_op < 2){
                cnt_e++;
                continue;
            } else if(expr[i] == '.' && cnt_dote == 0 && cnt_op < 2){
                cnt_dote++;
                continue;
            }
            return 0;
        }
    }
    return 1;
}


int main(){
    char *word = readword();
    //  char word[] = {'-','1','.','5','e','-','2'};
    if(proverka(word)){
        printf("YES");
    } else { 
        printf("NO");
    }

}
/*

+1.5e-
*/