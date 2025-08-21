#include <stdio.h>
#include <stdlib.h>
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
    // while((c = getchar()) != ' ' && (c = getchar()) != '\n'){
    //     if(i == n - 1){
    //         n += DEFAULT_SIZE_WORD;
    //         word1 = realloc(word1, n*sizeof(char));
    //         if(word1 == NULL){
    //             // free(word1);
    //             return NULL;
    //         }
    //     }
    //     word1[i++] = c;
    // }
    // word1[i] = '\0';
    // return word1; // я не понимаю почему так не работает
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
// asdas asdas sadasd 123 12312 12312 aSADSA ASDASD SADDA
// -0.12413241
// +-121212.1323133232

int proverkaNum(char **sent){
    int count = 0, flag = 0, k;
    for(int i = 0; sent[i] != NULL; i++){
        for(int j = 0; sent[i][j] != '\0'; j++){
            if(sent[i][j] >= '0' && sent[i][j] <= '9'){
                flag = 1;
                if(sent[i][j+1] == '.'){
                    if(sent[i][j+1] >= '0' && sent[i][j+1] <= '9'){
                        flag = 1;
                    } else {
                        flag = 0;
                    }
                }  
            }
            if(sent[i][j] == '-'){
                if(sent[i][j+1] >= '0' && sent[i][j+1] <= '9'){
                    flag = 1;
                    if(sent[i][j+1] == '.'){
                        if(sent[i][j+1] >= '0' && sent[i][j+1] <= '9'){
                            flag = 1;
                        } else {
                            flag = 0;
                        }
                    }  
                }

            }
        }
        if(flag){
            count++;
            flag = 0;
        }
    }
    return count; 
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


int main(){
    char **mas = readsent();
    int x = proverkaNum(mas);
    printf("count %d\n", x);
    for(int i = 0; mas[i] != NULL; i++){
        printf("%s ", mas[i]);
    }
    dealloc(mas);
}