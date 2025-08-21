#include <stdio.h>
//У меня есть множество предметов с их весом и ценностью, нужно взять максимально ценные,
// не привысив вместимости рюкзака

int main(){
    int n, w;
    int sum = 0;
    scanf("%d %d", &n, &w);
    int weights[n], values[n];
    for(int i = 0; i < n; i++){
        scanf("%d", &weights[i]);     
    }
    for(int i = 0; i < n; i++){
        scanf("%d", &values[i]);     
    }
    for(int i = 0; i < n; i++){
        sum += weights[i];
        printf("%d ", sum);
    }
    // for(int i = -1; i < n + 1; i++){
    //     int kofic[n];
    //     if(i == -1){
    //         for(int j = 0; j<n; j++){
    //             kofic[j] = weights[n] / values[n];
    //         }
    //     }
    //     if(kofic[i] > kofic[i+1]){

    //     }
    // }




}