/*
1) В массиве из n найти количество подмассивов длины k, сумма которых превышает  x
2) Даны 2 строки представляющие запись больших чисел, найти их произведение
3) В строке найти максимальную подстроку, состоящую из уникальных символов
4) Метод Гаусса для обратной матрицы
5) Дан набор слов, вывести все уникальные слова
*/

#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE_WORD 64
//максимальная подстрока из уникальных символов

char* readword(){
    int n = DEFAULT_SIZE_WORD, i = 0, c;
    char *word1 = calloc(n, sizeof(char));
    if(word1 == NULL){
        free(word1);
        return NULL;
    }
    while(1){
        c = getchar();
        if(c == '\n' || c == ' '){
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

void searсh_podstr(char *str){
    int max_lenght = 1;
    int start_ind = 0;
    int left_ind = 0;
    int right_ind = 1; 

    /*
    
    absdcsdvfbsgnb
    
    */
    for(right_ind; right_ind != '\0'; right_ind++){
        if(str[right_ind] != str[left_ind]){
            start_ind = left_ind;
            max_lenght ++;
        } else{
            left_ind++;
            max_lenght = 0;
            start_ind = 0;
        }
    }

    for(int i = start_ind; i < max_lenght; i++){
        printf("%c ", str[i]);
    }

}

int main(){


}