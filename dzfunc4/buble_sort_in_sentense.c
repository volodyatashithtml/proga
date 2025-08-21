#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DEFAULT_SIZE_WORD 64
#define DEFAULT_SIZE_SENTENSE 64

void dealloc(char **ptr) { 
    int i = 0; 
    while (ptr[i]) free(ptr[i++]); 
 
    free(ptr); 
} 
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
char **readsent(){
    int n = DEFAULT_SIZE_SENTENSE, i = 0;
    char **sent = calloc(n, sizeof(char*));
    if (sent == NULL){
        dealloc(sent);
        return NULL;
    }
    while(1){
        char *word = readword();
        if(*word == '\0'){
            break;
        }
        if(i == n - 1){
            n += DEFAULT_SIZE_SENTENSE;
            sent = realloc(sent, n*sizeof(char*));
            if(sent == NULL){
                dealloc(sent);
                return NULL;
            }
        }
        sent[i++] = word;
    }
    sent[i] = NULL;
    return sent;

}
void sort(char **sentense){
    for(int i = 0; sentense[i] != NULL; i++){
        for(int j = 0; sentense[j + 1] != NULL; j++){
            if((strcmp(sentense[j], sentense[j+1])) > 0){
                char *buf = sentense[j];
                sentense[j] = sentense[j+1];
                sentense[j+1] = buf;
            }
        }
    }
}
int main(){
    char **mas = readsent();
    for(int i = 0; mas[i] != NULL; i++){
        printf("%s ", mas[i]);
    }
    putchar('\n');
    sort(mas);
    for(int i = 0; mas[i] != NULL; i++){
        printf("%s ", mas[i]);
    }
    dealloc(mas);
}