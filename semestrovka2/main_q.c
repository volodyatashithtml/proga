#include <stdio.h>

typedef struct {
    int value; 
    int temp_file_num;
} CacheValue;

// Функция для перестановки элементов местами
void swap(CacheValue* a, CacheValue* b) {
    CacheValue temp = *a;
    *a = *b;
    *b = temp;
}

// Функция разделения массива
int partition(CacheValue arr[], int low, int high) {
    CacheValue pivot = arr[high]; // Выбираем последний элемент как опорный
    int i = (low - 1); // Индекс меньшего элемента

    for (int j = low; j <= high - 1; j++) {
        // Если текущий элемент меньше или равен опорному
        if (arr[j].value <= pivot.value) {
            i++; // Увеличиваем индекс меньшего элемента
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quicksort(CacheValue arr[], int low, int high) {
    if (low < high) {
        // pi - индекс разделения, arr[pi] теперь на правильном месте
        int pi = partition(arr, low, high);

        // Рекурсивно сортируем элементы до и после разделения
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main(){
    CacheValue arr[] = {{5, 2},{1, 3},{6, 1},{4, 4},{8, 7},{0, 5}};

    int n = sizeof(arr) / sizeof(arr[0]);
    quicksort(arr, 0, n - 1);

    printf("Отсортированный массив:\n");
    for (int i = 0; i < n; i++)
        printf("Число: %d (из файла %d)\n", arr[i].value, arr[i].temp_file_num);




}
