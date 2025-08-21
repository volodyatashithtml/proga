#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE 32
/*
2. Слияние двух отсортированных массивов в один отсортированный.
Входные данные:
 • Два отсортированных массива целых чисел произвольной длины.
Выходные данные:
 • Один отсортированный массив, полученный в результате слияния двух исходных массивов.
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
void sort(int n, int *mas){
    for(int i = n - 1, j; i >= 0; i--){
        int max = mas[0], count = 0, buf;
        for(int j = 0; j <= i; j++){
            if (mas[j] > max){
                max = mas[j];
                count = j;
            }
        }
        buf = mas[i];
        mas[i] = max;
        mas[count] = buf;
    }

}

void double_mas(int *mas1, int *mas2, int n1, int n2){
    int *double_mas = malloc((n1 + n2)*sizeof(int));
    int i, j, n3 = n1 + n2;
    for(i = 0; i < n1; i++){
        double_mas[i] = mas1[i];
    }
    for(j = 0; j < n2; j++){
        double_mas[j + i] = mas2[j];
    }
    sort(n3, double_mas);
    for(int j = 0; j < (n1 + n2) ; j++){
        printf("%d ", double_mas[j]);
    }
}

int main(){
    int n, n1;
    scanf("%d %d", &n, &n1);
    int *mas1 = read_mas(n);
    int *mas2 = read_mas(n1);
    double_mas(mas1, mas2, n, n1);
}