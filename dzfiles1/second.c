/*
Дз

2) найти позиции всех вхождений заданного слова в файле
*/

#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE_WORD 64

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
        }                                     //default readword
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

void pos_word(FILE *fptr, char *word){
    char c;
    while(1){
        c = fgetc(fptr);
        if(c == EOF){
            break; // условие выхода
        }
        long pos = ftell(fptr); //считываем позицию
        int flag, i = 0; // иницилизируем флаг
        
        for(int i = 0; c != ' ' && c != EOF; i++){
            if(word[i] != c){ //символы не совпадают
                while((c = fgetc(fptr)) != ' ' && c != EOF); // идем до следующего слова
                flag = 0; // флаг, с помощью которого мы выводим позицию в случае если он 1
                break;
            } else{
                flag = 1; 
                c = getc(fptr); // берем следующий символ
            }
        }
        if(flag) printf("%ld ", pos); // если слово полностью совпадает то выводим позицию входа
    }
}

int main(){
    FILE *fptr = fopen("lol.txt", "r");
    char *word = readword();
    pos_word(fptr, word);
    fclose(fptr);
}