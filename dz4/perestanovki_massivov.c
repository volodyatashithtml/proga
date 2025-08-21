#include <stdio.h>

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
void proverka(int n, int n1, int *mas1, int *mas2){
    int flag = 0;
    if(n != n1){
        printf("Массивы не равны, нельзя перестановками получить другой");
    } else {
        sort(n, mas1);
        sort(n1, mas2);   
        for(int i = 0; i < n; i++){
            if(mas1[i] == mas2[i]){
                flag = 1;
            }
        }
    }
    if(flag == 1){
        printf("Один массив можно получить перестановками другого");
    } else{
        printf("Низя");
    }
}
int main(){
    int n, n1;
    scanf("%d %d", &n, &n1);
    int mas1[n], mas2[n1];
    for(int i = 0; i < n; i++){
        scanf("%d", &mas1[i]);
    }
    for(int i = 0; i < n1; i++){
        scanf("%d", &mas2[i]);
    }
    proverka(n, n1, mas1, mas2);
}

//1 4 6 6 6 9 3 2
//9 4 1 2 6 3 6 6
