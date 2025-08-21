#include <stdio.h>

int main(){
    int x = 42, y = -105;
    //printf("1)%d\n", y %= x / 5); // вывод -1
    //printf("2)%d\n", y <<= (--x || --y)); // вывод -210
    //printf("3)%d\n", (y = 1) && (y = 2)); // вывод 1
    // printf("4)%d\n", x++ + --y); //вывод -64
    printf("5)%d\n", x += y);




}
