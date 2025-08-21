/*
Быстрое возведение в степень
Описание: вычислить x^n с использованием метода быстрого возведения в степень.
Ввод: Число x и степень n.
Вывод: Результат возведения x^n.
Ограничение на сложность: O(log n)
Особенности: Поддержка отрицательных степеней.



8 = 2*2 *2

16 = 2*2 * 2*2 

8 = 2^3

*/
#include <stdio.h>
#include <stdbool.h>

double step(double x, int n){
    bool flag = false;
    if(x < 0){
        x *= -1;
        flag = true;
    } else if(n % 2 != 0){
        x = x *x;
    }
    

    for(int i = 0; i < n / 2; i++){
        x = x*x;
        printf("%d\n", i);
    }
    if(flag){
        x = 1/x;
    }
    return x;
} 

int main(){
    printf("%f", step(2, 4));
}


