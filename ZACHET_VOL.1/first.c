#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_SIZE_ARR 64

// 1 1 1 1 4 1 1 1 1
/*

1 1 1 1 4 1 1 1 1
left sum = 0
right sum = 11

l 1     0
r 10
 
l 2      1
r 9

l 3      2
r 8

l 4      3
r 7


l 9
r 8
*/

int balanse_dote(int *array, int n){
    int index_dote = -1;
    int right_sum = 0;
    int left_sum = 0; 
    for(int i = 1; i < n; i++){
        right_sum += array[i];
        printf("%d right sum\n", right_sum); // отладка
    }
    for(int i = 1; i < n; i++){
        if(left_sum != right_sum){
            left_sum += array[i - 1];
            right_sum -= array[i];
            printf("i = %d, right sum: %d, left sum: %d\n",i, right_sum, left_sum); // отладка
        } else {
            index_dote = i - 1;
            break;
        }
    }
    return index_dote;
}



int main(){
    int n = 10001;
    int array[n];
    // for(int i = 0; i < n; i++){
    //     array[i] = 1;
    //     if(i == 5){
    //         array[i] = 5;
    //     }
    // }
    for(int i = 0; i < n; i++){
        array[i] = 1;
        if(i == 5000){
            array[i] = 2;
        }
    }
    
    // for(int i = 0; i < n; i++){
    //     printf("%d ", array[i]);
    // }
    printf("balance dote index%d\n", balanse_dote(array, n));

}