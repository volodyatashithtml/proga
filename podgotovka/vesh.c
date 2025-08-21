#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE_WORD 64
//являеться ли строка записью вещественнного чисал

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
int proverka_num(char *number){
    int i;
    if(number[0] == '-' || number[0] == '+'){
        for(i = 1; number[i] != '.'; i++){
            if(number[i] >= '0' && number[i] <= '9'){
                continue;
            } else{
                return 0;
            }
        }
        for(int j = i + 1; number[j] != '\0'; j++){
            if(number[j] >= '0' && number[j] <= '9'){
                continue;
            } else{
                return 0;
            }
        }
    }
    return 1;
}

int main(){
    char *num = readword();
    printf("%d", proverka_num(num));
}