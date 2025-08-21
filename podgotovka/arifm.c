#include <stdio.h>

void stolb_sort(int n, int arr[n]){
    for(int i = n - 1, j; i >= 0; i--){
        int max = arr[0], count = 0, buf;
        for(int j = 0; j <= i; j++){
            if (arr[j] > max){
                max = arr[j];
                count = j;
            }
        }
        buf = arr[i];
        arr[i] = max;
        arr[count] = buf;
    }
}

int isArifm(int n, int *arr){
    stolb_sort(n, arr);
    int raznicha = arr[1] - arr[0];
    for(int i = 0; i < n - 1; i++){
        if(arr[i + 1] - arr[i] != raznicha){
            printf("%d %d %d\n", arr[i + 1] - arr[i], raznicha, i);
            printf("NOOO");
            return 0;
        }
    }
    return 1;

}


int main(){
    int n = 10, arr[n];
    for(int i = 0; i < n; i++){
        arr[i] = i;
        printf("%d ", arr[i]);
    }
    putchar('\n');

    printf("%d", isArifm(n, arr));
}