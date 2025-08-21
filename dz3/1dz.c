// Сортировка столбчатая, ищем максимальный элемент и меняем его местами с последним
#include <stdio.h>

int main(){
    int n;
    scanf("%d", &n);
    int mas[n];
    for(int i = 0; i<n; i++){
        scanf("%d", &mas[i]);
    }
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
    for(int i = 0; i < n; i++){
        printf("%d ", mas[i]);
    }
    printf("\n");
    return 0;
}
//1 54 9 3 86