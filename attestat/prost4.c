#include <stdio.h>
#include <stdlib.h>
/*
 4. Циклический сдвиг массива на k позиций вправо:
Входные данные:
 • Массив из n элементов.
 • Целое число k — количество позиций для сдвига.
Выходные данные:
 • Массив из n элементов, сдвинутый циклически вправо на k позиций.
*/
int *sdvig(int n, int k, int *mas1){
    int *last = (int*)malloc(k*sizeof(int));
    for(int i = 0; i < k; i++){
        last[i] = mas1[n - k + i];
    }
    for(int i = n - 1 ; i >= k; i--){ 
        mas1[i] = mas1[i - k];
    }
    for(int i = 0; i < k; i++){
        mas1[i] = last[i];
    }
    return mas1;
    free(mas1);
}

int main(){
    int n, k;
    scanf("%d", &n);
    int *mass = (int*)malloc(n*sizeof(int));
    for(int i = 0; i < n; i++){
        scanf("%d", &mass[i]);
    }
    scanf("%d", &k);
    int *new_mas = sdvig(n, k, mass);
    for(int i = 0; i < n; i++){
        printf("%d", new_mas[i]);
    }
    free(new_mas);
}
// 1 2 2 3 4 5 6 7
// 1 5 2 5 6 2 4 5