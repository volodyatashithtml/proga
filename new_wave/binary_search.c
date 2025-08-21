#include <stdio.h>


int binary_search(int *arr, int n, int num){
    int left = arr[0], right = arr[n - 1], mid = left + right;
    
    while(left < right){
        int mid = (left + right) / 2;
        if(arr[mid] == num){
            return 1;
        }
        if(arr[mid] > num){
            right = mid - 1; 
        } else{
            left = mid + 1;
        }
        printf("arr[mid] : %d\n", arr[mid]);
    }
    return 0;
}


int main(){
    int n = 1000;
    int arr[n];
    for(int i = 0; i < n; i++){
        arr[i] = i + 1;
    }
    if(binary_search(arr, n, 345)){
        printf("Есть");
    } else {
        printf("IDI NAX");
    }

}