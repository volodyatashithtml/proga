#include <stdio.h>

// unsigned long long factorial(int x){
//     if(x != 1){
//        return x * factorial(x - 1);
//     } else {
//         return x;
//     }
// }

// int main(){
//     printf("%lld",factorial(2));
// }

int polindrom(int start, int end, int *arr){
    if(start >= end){
        return 1;
    }

    if(arr[start] != arr[end]){
        printf("err %d %d \n",arr[start], arr[end]);
        return 0;
    }
    printf("norm %d \n",arr[start]);
    polindrom(start + 1, end - 1, arr);
}

int main(){
    int n = scanf("%d", &n);
    int arr[n];
    for(int i = 0; i < n; i++){
        scanf("%d", &arr[i]);
    }

    printf("%d",polindrom(0, n -1 , arr));
}