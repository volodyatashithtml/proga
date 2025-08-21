#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE_WORD 64
//#define DEFAULT_SIZE_SENTENSE 64

// void dealloc(char **ptr) { 
//     int i = 0; 
//     while (ptr[i]) free(ptr[i++]); 
 
//     free(ptr); 
// } 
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