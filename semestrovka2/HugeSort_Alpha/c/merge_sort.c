#include "merge_sort.h"

void merge_sort_start(int *arr, int n){
	int* tmp = malloc(n * sizeof(int));
	merge_sort(arr, tmp, 0, n-1);
	free(tmp);
}

void merge_sort(int *arr, int *tmp, int left, int right){ // Рекурсивно разбиваем массив на половины
        if(left < right){
                int m = (left + right)/2;
                merge_sort(arr, tmp, left, m);
                merge_sort(arr, tmp, m+1, right);
            	merge(arr, tmp, left, m+1, right);
    	}
}

void merge(int *arr, int *tmp, int left, int right, int endRight) {
    	int endLeft = right - 1;
    	int l = left;
	int r = right;
	int n = left;
    	
	while (l <= endLeft && r <= endRight) {
		if (arr[l] <= arr[r]) {
			tmp[n++] = arr[l++];
		} 
		else {
			tmp[n++] = arr[r++];
		}
    	}

    	while (l <= endLeft) {
		tmp[n++] = arr[l++];	
	}

    	while (r <= endRight) {
		tmp[n++] = arr[r++];	
	}

	for (int i = left; i <= endRight; i++) {
        	arr[i] = tmp[i];
    	}
}

