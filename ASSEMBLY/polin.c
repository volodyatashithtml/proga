#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DEFAULT_SIZE_WORD 16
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
int provNaPolin(char *word){
    int flag = 1, n = strlen(word);
    for(int i = 0; i < n; i++){
        if(word[n - (n - i)] != word[n - i - 1]){
            flag = 0;
            break;
        }
    }
    return flag;   
}
int main(){
    char *word = readword();
    if(provNaPolin(word)){
        printf("YES");
    } else {
        printf("NO");
    }


}
