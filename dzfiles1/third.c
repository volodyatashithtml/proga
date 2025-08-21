// все маленькие буквы в большие

#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE_WORD 64

int is_number(int c){
    return c >= '0' && c <= '9';
}

void zamena(FILE *fptr){
    char c;
    while(1){
        c = getc(fptr);
        if(c == EOF){
            break; // условие выхода 
        }
        if(c == ' '){
            putchar(' '); // пробел когда нашли
        }
        if(c >= 'a' && c <= 'z'){
            c -= 'a' - 'A'; //если буква у нас буква - превращаем в большую путем отнятия const по коду ASCII
            printf("%c", c);
        }
    }
}


int main(){
    FILE *fptr = fopen("lol.txt", "r+");
    zamena(fptr);
    fclose(fptr);
}