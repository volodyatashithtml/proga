/*

for(int i = 0; i < n - 1; i++){
    for(int j = 0; j < n - 1 - i; j++){
        if(cmp(arr[j], arr[j + 1])){            default bubble sort
            swap;                               cmp - true if 1 arguent > 2 arguement
        }
    }
}

for(int i = 0; i < n - 1; i++){
    bool flag = false;
    for(int j = 0; j < n - 1 - i; j++){
        if(cmp(arr[j], arr[j + 1])){            modifed bubble sort
            flag = true;
            swap;
        }
    }
    if(flag)break;
}



for(int i = 0; i < n - 1; i++){
    int max_pos = 0;
    for(int j = 1; j < n - 1 - i){
        if(cmp(arr[j], arr[max_pos])){      default sort vstavkoi
            max_pos = j
        }
    }
    swap(arr[max_pos], arr[n - 1 - i]);
}





есть несколько файло, они хранят числа, размер файлов колосально огромный, настолько большой
что прочитать все данные и сох в буфер за раз нельзя
нужно отсортировать - создать один файл и где все файлы из исходных(через пробел в исходниках)

можно использовать любой алгоритм сортировки(слияние больше(внешняя сортировка))
срок - до конца марта



for(int i = 1; i < n - 1 - i; ++i){
    int x = arr[j];
    for(int j = i - 1; cmp(arr[j], x) && j >= 0; --j){
        arr[j + 1] = arr[j];                            vstavka vyborom;
    }
    arr[j] = x; 
}




void merge_sort(int arr[ ], int n, int l, int r){
    if(r - l > 1){
        int m = (l + r)/ 2;
    }
    merge_sort(arr, n, l, m);
    merge_sort(arr, n, m + 1, r);
    merge(arr, n, l, m, r);
}

void merge(int arr[], int n, int l, int m. int r){
    int buf[r - l + 1]; 
    int i, j, k = 0; n, nl = m - l + 1, nr = r - m;
    while(i < nl && j < nr){
        if(arr[i] < arr[j]){
            buf[k++] = arr[i++];
        } else {buf[k++] = arr[j++];}
    } 
    for(int p = 0; p < k; p++){
        arr[l+p] = buf[k];
    }
}



quicksort

void quick_sort(int arr[], int n, int l, int l){
    if(r - l > 1){
        int pivot = partition(arr, n, l, r);
        quick_sort(arr, n, l, pivot - 1);
        quick_sort(arr, n, pivot + 1, r);
    
    }
}


psevdo dlya partition
pivot = arr[l + r /2];

while(1){
    while(arr[i] < arr[pivot]) i++;
    while(arr[j] > arr[pivot]) j--;
    if(i >= j) break;
    swap

}
















дз - сортировка естественным слиянием
*/























