#include <stdio.h>

int nod(int num1, int num2){
    int nod = 0;
    if(num1 > num2){
        for(int i = 1; i < num2 + 1; i++){
            if(num1 % i == 0 & num2 % i == 0){
                nod = i;
            }
        }
    } else {
        for(int i = 1; i < num1 + 1; i++){
            if(num1 % i == 0 & num2 % i == 0){
                nod = i;
            }
        }
    }
    printf("%d\n", nod);
}
int main(){
    int number, number2;
    scanf("%d %d", &number, &number2);
    nod(number, number2);
    return 0;

}