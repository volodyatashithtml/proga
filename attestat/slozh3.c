#include <stdio.h>
#include <stdlib.h>
/*
 3. Поиск всех элементов, которые встречаются чаще всего в массиве.
Входные данные:
 • Массив из n целых чисел.
Выходные данные:
 • Множество элементов, которые имеют наибольшую частоту вхождений в массиве.
*/
int *read_mas(int n){
    int* mass = malloc(n*sizeof(int));
    int i = 0;
    for(i; i < n; i++){
        scanf("%d", &mass[i]);
    }
    return mass;
    free(mass);
}

void poisk(int *mas1, int n1){
    int n2 = 2*n1;
    int *mass_sovp = malloc(n2*sizeof(int));
    int k = 0;
    for(int i = 0; i < n1; i++){
        int count = 0, flag = 0;
        for(int l = 0; l < k; l += 2){
            if(mass_sovp[l] == mas1[i]){
                flag = 1;
                break;
            }
        }
        if(flag) continue;
        for(int j = 0; j < n1; j++){
            if(mas1[i] == mas1[j]){
                count++;
                printf("%d = %d, %d\n", mas1[i], mas1[j], count);
            }
        }
        putchar('\n');
        mass_sovp[k++] = mas1[i];
        mass_sovp[k++] = count;
    }
    for(int i = 0; i < n2; i++){
        printf("%d ", mass_sovp[i]);
    }
    putchar('\n');
    int max = 0;
    for(int i = 1; i < k; i += 2){
        if(mass_sovp[i] > max){
            max = mass_sovp[i];
        } 
    }
    for(int i = 0; i < n2; i += 2){
        if(mass_sovp[i + 1] == max){
            printf("%d ", mass_sovp[i]);
        } 
    }
}

int main(){
    int n;
    scanf("%d", &n);
    int *mas1 = read_mas(n);
    poisk(mas1, n);
}