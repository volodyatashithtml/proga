/*
Поиск подмассива с максимальной суммой в массиве из n элементов длины k.
Входные данные:
 • Целое число n — количество элементов в массиве.
 • Массив из n целых чисел.
 • Целое число k — длина подмассива.
Выходные данные:
 • Подмассив длины k с максимальной суммой его элементов.
*/
#include <stdio.h>
#include <stdlib.h>

int *read_mas(int n){
    int* mass = malloc(n*sizeof(int));
    int i = 0;
    for(i; i < n; i++){
        scanf("%d", &mass[i]);
    }
    return mass;
    free(mass);
}


void pod_mass(int *mas1, int n, int k){
    int sum = 0, max = 0, sum1 = 0;
    int *high = malloc(k*sizeof(int));
    for(int j = 0; j < k; j++){
        sum1 += mas1[j];
    }
    sum1 = max;
    int j;
    for(int i = 0; i <= n - k; i++){
        for(j = i; j < k + i; j++){
            sum += mas1[j];
        }
        if(sum > max){
            max = sum;
            for(int i = 0; i < k; i++){
                high[i] = mas1[j - i - 1];
            }
        }
        sum = 0;
        j = 0;
    }
    for(int i = k - 1; i >= 0; i--){-
        printf("%d ", high[i]);
    }
    putchar('\n');
    printf("max summ %d", max);
}

int main(){
    int n, k;
    scanf("%d %d", &n, &k);
    int *mass = read_mas(n);
    pod_mass(mass, n, k);
}