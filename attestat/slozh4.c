#include <stdio.h>
#include <stdlib.h>
/*
 4. Нахождение отношения двух многочленов (частное и остаток).
Входные данные:
 • Два многочлена, представленных коэффициентами в виде массивов.
Выходные данные:
 • Многочлен, являющийся частным при делении первого многочлена на второй.
 • Остаток от деления в виде многочлена.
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

int *delezhka(int n, int *ishodnoe, int k, int *delitel){
    int *chastnoe = malloc(n * sizeof(int));
    int *ostatok = malloc(k * sizeof(int));
    int stepen_otveta = 0;
    double q;
    for(int i = n -1 ; i >= k-1 ; i--){
        q = ishodnoe[i] / delitel[k-1];
        chastnoe[stepen_otveta++] = q;
        for(int j = i , w = k-1 ; w >= 0; j--, w--){
            ishodnoe[j] -= delitel[w] * q;
        }
    }


    for(int i = 0 ; i < stepen_otveta ; ++i){
        printf("%d ", chastnoe[i]);
    }
    putchar('\n');
    if(ishodnoe[0] != 0) printf("Остаток %d", ishodnoe[0]);
    return chastnoe;

}
int main(){
    int n1 , n2;
    scanf("%d %d", &n1, &n2);
    printf("Пишем коэфициентв при x от нулевого: ");
    int *ishodnoe = read_mas(n1);
    printf("Пишем коэфициентs делителя при x от нулевого: ");
    int *delitel = read_mas(n2);
    int *chastnoe = delezhka(n1, ishodnoe, n2, delitel);
}
