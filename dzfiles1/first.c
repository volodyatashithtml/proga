/*
Дз
1) распечатать все числа из файла

*/

#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE_WORD 64

int is_number(int c){
    return c >= '0' && c <= '9';
}

void proverka_num(FILE *fptr){
    char c;
    while(1){
        int count = 0; // размер всего числа
        c = fgetc(fptr); //
        if(c == EOF){
            break; // условие выхода
        }

        while(c != ' ' && c != EOF){
            if(is_number(c)){
                count++; // если число в своем промежутке, увеличиваем счеткик
            } else{
                count = 0; // обнуляем счеткик если не число хоть один символ
                while((c = fgetc(fptr)) != ' ' && c != EOF);// доходим цикла до пробела
                break;
            }
            c = fgetc(fptr); // считываем след элемент
        }
        if(count > 0){ // если число
            fseek(fptr, -(count + (c == ' ' ? 1 : 0)), SEEK_CUR); // идентификатор ставим на начало числа
            // если c пробел - то прибавляем единицу к размеру, насколько возвращать, если EOF то ничего не добавляем
            for(int i = 0; i < count; i++){
                c = fgetc(fptr);     //выводим циклом число
                printf("%c", c);
            }
            putchar('\n');
        }
    }
}


int main(){
    FILE *fptr = fopen("lol.txt", "r");
    proverka_num(fptr);
    fclose(fptr);
}