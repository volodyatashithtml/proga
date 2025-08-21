#include <stdio.h>

// int main(){
//     int num = 33, dva_v_step = 2, cnt = 0; 
//     while(dva_v_step <= num){
//         dva_v_step *= 2;
//         cnt++;
//     }
//     printf("%d\n", cnt);

// }

//поиск минимального самый простой

int main(){
    int arr[5] = {10, 20, 30, 40, 5};
    int min = arr[0];
    for(int i = 0; i < 5; i++){
        if(arr[i] <= min){
            min = arr[i];
        }
    }
    printf("%d", min);

}

