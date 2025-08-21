#include <stdio.h>
//Сравнение двух массивов посимвольно, больше меньше равно вывод
//abcdefg
//abcdefg
char c, c1;
int cnt1 = 0, cnt2 = 0, flag = 0;
int proverka(char *mas1, char *mas2){
    while(1){
        int i = 0;
        if(mas1[i] == mas2[i]){
            flag = 1;
        } else if(mas1[i] > mas2[i]){ 
            flag = 2;
            break;
        } else if(mas1[i] < mas2[i]){ 
            flag = 3;
            break;
        }
        if(c1 == '\n' || cnt1 == 254 || cnt2 == 254){
            break;
        }
        i++;
    }
    return flag;
}
int main(){
    char mas1[256], mas2[256];
    for(cnt1; c != '\n' & cnt1 != 254; cnt1++){
        c = getchar();
        mas1[cnt1] = c;
    }
    mas1[cnt1] = '\0';
    for(cnt2; c1 != '\n' & cnt2 != 254; cnt2++){
        c1 = getchar();
        mas2[cnt2] = c1;
    }
    mas2[cnt2] = '\0';
    int x = proverka(mas1, mas2);
    if (x == 2 || cnt1 > cnt2) printf("Первый больше");
    if (x == 3 || cnt1 < cnt2) printf("Первый меньше");
    if (x == 1 & cnt1 == cnt2) printf("Равные");
}
/*
int main(){
    char mas1[256], mas2[256];
    for(cnt1; c != '\n' & cnt1 != 254; cnt1++){
        c = getchar();
        mas1[cnt1] = c;
    }
    mas1[cnt1] = '\0';
    for(cnt2; c1 != '\n' & cnt2 != 254; cnt2++){
        c1 = getchar();
        mas2[cnt2] = c1;
    }
    mas2[cnt2] = '\0';
    int x = proverka(mas1, mas2);
    if (x == 2 || cnt1 > cnt2) printf("Первый больше");
    if (x == 3 || cnt1 < cnt2) printf("Первый меньше");
    if (x == 1 & cnt1 == cnt2) printf("Равные");
}

*/