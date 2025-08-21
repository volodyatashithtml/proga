#include <stdio.h>
#include <stdlib.h>

/*
 5. Пересечение двух массивов:
Входные данные:
 • Два массива целых чисел произвольной длины.
Выходные данные:
 • Массив, содержащий пересечение элементов из двух исходных массивов.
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

void srav(int *mas1, int *mas2, int n1, int n2){
    int *mas_peresech = malloc(n1*sizeof(int));
    int k = 0;
    for(int i = 0; i < n1; i++){
        for(int j = 0; j < n2; j++){
            if (mas1[i] == mas2[j]){
                int flag = 0;
                for(int l = 0; l < k; l++){
                    if(mas_peresech[l] == mas1[i]){
                        flag = 1;
                        break;
                    }
                } 
                if(!flag){
                    mas_peresech[k] = mas1[i];
                    k++;
                    break;
                }
            }
        }
    }

    for(int i = 0; i < k; i++){
        printf("%d ", mas_peresech[i]);
    }

}

int main(){
    int n1, n2;
    scanf("%d %d", &n1, &n2);
    int *mas1 = read_mas(n1);
    int *mas2 = read_mas(n2);
    srav(mas1, mas2, n1, n2);
}