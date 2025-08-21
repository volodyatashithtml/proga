#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>


#define BUFF_SIZE 20000000    
#define READ_BUF_SIZE 16364   

typedef struct {
    FILE *file;
    int *buffer;         
    int buf_size;        
    int buf_pos;         
    int current_value;   
    bool is_valid;       
} FileStorage;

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

int compare_ints(const void *a, const void *b) { 
    return (*(int*)a - *(int*)b); 
}

void init_storage (FileStorage *s, const char *filename) {
    s->file = fopen(filename, "rb");
    if (!s->file) { 
        perror("Ошибка открытия файла"); 
        exit(EXIT_FAILURE); 
    }
  
    s->buffer = malloc(READ_BUF_SIZE * sizeof(int));
    //s->buf_size = fread(s->buffer, sizeof(int), READ_BUF_SIZE, s->file);
    for(s -> buf_size = 0; s -> buf_size < READ_BUF_SIZE && fscanf(s->file, "%d", &s->buffer[s -> buf_size]) == 1; ++s -> buf_size);
    s->buf_pos = 0;
    
    s->is_valid = (s->buf_size > 0);
    if (s->is_valid) s->current_value = s->buffer[0];
}

void next_value(FileStorage *s) {
    s->buf_pos++;
    
    if (s->buf_pos < s->buf_size) {
        s->current_value = s->buffer[s->buf_pos];
    } else {
        for(s -> buf_size = 0; s -> buf_size < READ_BUF_SIZE && fscanf(s->file, "%d", &s->buffer[s -> buf_size]) == 1; ++s -> buf_size);
        s->buf_pos = 0;
        
        s->is_valid = (s->buf_size > 0);
        if (s->is_valid) {
            s->current_value = s->buffer[0];
        } else if (s->file) {
            fclose(s->file);
            s->file = NULL;
            free(s->buffer);
        }
    }
}

int external_sort(const char *input, const char *prefix) {
    clock_t start_0 = clock();
    FILE *in = fopen(input, "r");
    if (!in) { 
        perror("Ошибка открытия файла"); 
        exit(EXIT_FAILURE); 
    }

    int *buffer = malloc(BUFF_SIZE * sizeof(int));
    int chunk_count = 0;
    char temp_name[256];

    while (1) {
        int count = 0;
        while (count < BUFF_SIZE && fscanf(in, "%d", &buffer[count]) == 1) {
            ++count;
        }
        if (count == 0) break;
        
        qsort(buffer, count, sizeof(int), compare_ints);
        
        snprintf(temp_name, sizeof(temp_name), "%s%d.txt", prefix, chunk_count++);
        FILE *temp = fopen(temp_name, "wb");
        for(int i = 0; i < count; ++i) {
            fprintf(temp, "%d\n", buffer[i]);
        }
        fclose(temp);
    }

    fclose(in);
    free(buffer);
    //printf("Sort of temp files: %.2f second\n", (double)(clock() - start_0) / CLOCKS_PER_SEC);
    return chunk_count;
}

void merge_all_chunks(const char **prefixes, int *chunks, int num_files, const char *output, clock_t start) {
    int total_chunks = 0;
    for (int i = 0; i < num_files; ++i) {
        total_chunks += chunks[i];
    }

    FileStorage *storages = malloc(total_chunks * sizeof(FileStorage));
    CacheValue *cached_values = malloc(total_chunks * sizeof(int));
    int storage_id = 0;
    char temp_name[256];

    for (int i = 0; i < num_files; ++i) {
        for (int j = 0; j < chunks[i]; ++j) {
            snprintf(temp_name, sizeof(temp_name), "%s%d.txt", prefixes[i], j);
            init_storage (&storages[storage_id], temp_name);
            cached_values[storage_id].value = storages[storage_id].current_value;
            cached_values[storage_id].temp_file_num = storage_id;
            storage_id++;
        }
    }

    FILE *out = fopen(output, "w");
    if (!out) { 
        perror("Ошибка открытия файла"); 
        exit(EXIT_FAILURE); 
    }
    int remaining = total_chunks;
    while (remaining > 0) {
        int min_val = 1000000;
        int min_id = -1;

        // for (int i = 0; i < total_chunks; ++i) {
        //     if (storages[i].is_valid && cached_values[i] < min_val) {
        //         min_val = cached_values[i];
        //         min_id = i;
        //     }
        // }

        quicksort(cached_values, 0, remaining - 1);
        min_val = cached_values[0].value;
        min_id = cached_values[0].temp_file_num;

        //if (min_id == -1) break;

        fprintf(out, "%d\n", min_val);
        next_value(&storages[min_id]);
        
        if (storages[min_id].is_valid) {
            cached_values[min_id].value = storages[min_id].current_value;
        } else {
            // cached_values[min_id].value = 10000000; // Помечаем как неактивный
            memmove(cached_values, cached_values + 1, (remaining - 1) * sizeof(CacheValue));
            
            // Уменьшаем размер
            --remaining;
            
            // Опционально: уменьшаем выделенную память
            // struct NumFile *temp = realloc(arr, current_size * sizeof(struct NumFile));
            // if(temp) {
            //     arr = temp;
            // }
            // --remaining;
        }
    }

    printf("Full sort time: %.2f second\n", (double)(clock() - start) / CLOCKS_PER_SEC);

    storage_id = 0;
    for (int i = 0; i < num_files; ++i) {
        for (int j = 0; j < chunks[i]; ++j) {
            snprintf(temp_name, sizeof(temp_name), "%s%d.txt", prefixes[i], j);
            remove(temp_name);
            storage_id++;
        }
    }

    free(storages);
    free(cached_values);
    fclose(out);
}

int main() {
    clock_t start = clock(); 
    const char *files[] = {"input1gb_1.txt"};

    int num_files = sizeof(files) / sizeof(files[0]);
    
    char **prefixes = malloc(num_files * sizeof(char *));
    for (int i = 0; i < num_files; ++i) {
        prefixes[i] = malloc(20);
        snprintf(prefixes[i], 20, "temp%d_", i);
    }
    
    int *chunks = malloc(num_files * sizeof(int));
    for (int i = 0; i < num_files; ++i) {
        chunks[i] = external_sort(files[i], prefixes[i]);
    }

    merge_all_chunks((const char **)prefixes, chunks, num_files, "output.txt", start);

    for (int i = 0; i < num_files; ++i) {
        free(prefixes[i]);
    }
    free(prefixes);
    free(chunks);

    return 0;
}