#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void stolb_sort(int n, char *arr){
    for(int i = n - 1, j; i >= 0; i--){
        int max = arr[0], count = 0, buf;
        for(int j = 0; j <= i; j++){
            if (arr[j] > max){
                max = arr[j];
                count = j;
            }
        }
        buf = arr[i];
        arr[i] = max;
        arr[count] = buf;
    }
}

void perestanovka(char *str1, char *str2){
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    if(len1 != len2){
        return;
    }
    stolb_sort(len1, str1);
    for(int i = 0; i < len1; i++){
        printf("%c", str1[i]);
    }
    putchar('\n');
    stolb_sort(len1, str2);
    for(int i = 0; i < len1; i++){
        printf("%c", str2[i]);
    }
    putchar('\n');
    for(int i = 0; str1[i] != '\0'; i++){
        if(str1[i] != str2[i]){
            printf("NET");
            return;
        }
    }
    printf("YESCHAPSKIY");
}

int main(){
    char *str1 = readword();
    char *str2 = readword();
    perestanovka(str1, str2);
}