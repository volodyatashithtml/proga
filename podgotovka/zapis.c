#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DEFAULT_SIZE_WORD 64
//сравнить большие числа в строке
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
    word1[i] = 'a';
    return word1;
}

void srav(char *num1, char *num2){
    int len1 = strlen(num1), len2 = strlen(num2);
    if(len1 > len2){
        printf("num1 > num2");
        return;
    } else{
        printf("num1 < num2");
        return;
    }
    for(int i = 0; num1[1] != '\a'; i++){
        if(num1[i] != num2[i]){
            if(num1[i] > num2[i]){
                printf("num1 > num2");
                return;
            } else{
                printf("num1 < num2");
                return;
            }
        }
    }
    printf("num1 == num2");
}

int main(){
    char *num1 = readword();
    char *num2 = readword();
    
    srav(num1, num2);
}