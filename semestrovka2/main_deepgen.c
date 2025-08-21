#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#define BUFF_SIZE 10000000    
#define READ_BUF_SIZE 16364   

typedef struct {
    FILE *file;
    int *buffer;         
    int buf_size;        
    int buf_pos;         
    int current_value;   
    bool is_valid;       
} FileStorage;

//Функции для работы со стурктурой кэша

typedef struct {
    int value; 
    int storage_index; // Индекс в массиве storages
} CacheValue;

static void swap_chache(CacheValue* a, CacheValue* b) {
    CacheValue temp = *a;
    *a = *b;
    *b = temp;
}

static int partition_chache(CacheValue arr[], int low, int high) {
    CacheValue pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].value <= pivot.value) {
            i++;
            swap_chache(&arr[i], &arr[j]);
        }
    }
    swap_chache(&arr[i + 1], &arr[high]);
    return (i + 1);
}

static void quicksort_chache(CacheValue arr[], int low, int high) {
    if (low < high) {
        int pi = partition_chache(arr, low, high);
        quicksort_chache(arr, low, pi - 1);
        quicksort_chache(arr, pi + 1, high);
    }
}

////////////////////////////////////////////////////
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high) {
    int mid = low + (high - low) / 2;
    int pivot = arr[mid];
    swap(&arr[mid], &arr[high]);
    
    int i = low - 1; 
    
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

///////////////////////////////////////////////////////

void init_storage(FileStorage *s, const char *filename) {
    s->file = fopen(filename, "r");
    if (!s->file) { 
        perror("Ошибка открытия файла"); 
        exit(EXIT_FAILURE); 
    }
  
    s->buffer = malloc(READ_BUF_SIZE * sizeof(int));
    s->buf_size = 0;
    while (s->buf_size < READ_BUF_SIZE && fscanf(s->file, "%d", &s->buffer[s->buf_size]) == 1) {
        s->buf_size++;
    }
    s->buf_pos = 0;
    
    s->is_valid = (s->buf_size > 0);
    if (s->is_valid) s->current_value = s->buffer[0];
}

void next_value(FileStorage *s) {
    s->buf_pos++;
    
    if (s->buf_pos < s->buf_size) {
        s->current_value = s->buffer[s->buf_pos];
    } else {
        s->buf_size = 0;
        while (s->buf_size < READ_BUF_SIZE && fscanf(s->file, "%d", &s->buffer[s->buf_size]) == 1) {
            s->buf_size++;
        }
        s->buf_pos = 0;
        
        s->is_valid = (s->buf_size > 0);
        if (s->is_valid) {
            s->current_value = s->buffer[0];
        } else {
            if (s->file) {
                fclose(s->file);
                s->file = NULL;
                free(s->buffer);
                s->buffer = NULL;
            }
        }
    }
}

int external_sort(const char *input, const char *prefix) {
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
        quicksort(buffer,0 ,count - 1 );
        
        snprintf(temp_name, sizeof(temp_name), "%s%d.txt", prefix, chunk_count++);
        FILE *temp = fopen(temp_name, "w");
        for(int i = 0; i < count; ++i) {
            fprintf(temp, "%d\n", buffer[i]);
        }
        fclose(temp);
    }

    fclose(in);
    free(buffer);
    return chunk_count;
}

void merge_all_chunks(const char **prefixes, int *chunks, int num_files, const char *output, clock_t start) {
    int total_chunks = 0;
    for (int i = 0; i < num_files; ++i) {
        total_chunks += chunks[i];
    }

    FileStorage *storages = malloc(total_chunks * sizeof(FileStorage));
    CacheValue *cached_values = malloc(total_chunks * sizeof(CacheValue));
    int storage_id = 0;
    char temp_name[256];

    for (int i = 0; i < num_files; ++i) {
        for (int j = 0; j < chunks[i]; ++j) {
            snprintf(temp_name, sizeof(temp_name), "%s%d.txt", prefixes[i], j);
            init_storage(&storages[storage_id], temp_name);
            cached_values[storage_id].value = storages[storage_id].current_value;
            cached_values[storage_id].storage_index = storage_id;
            storage_id++;
        }
    }

    FILE *out = fopen(output, "w");
    if (!out) { 
        perror("Ошибка открытия файла"); 
        exit(EXIT_FAILURE); 
    }

    int active_count = total_chunks;
    quicksort_chache(cached_values, 0, active_count - 1);

    while (active_count > 0) {
        CacheValue min_val = cached_values[0];
        fprintf(out, "%d\n", min_val.value);

        int storage_index = min_val.storage_index;
        next_value(&storages[storage_index]);

        if (storages[storage_index].is_valid) {
            cached_values[0].value = storages[storage_index].current_value;
            //quicksort(cached_values, 0, active_count - 1);
            for(int i = 0; i < active_count - 1; i++){
                swap_chache(&cached_values[i], &cached_values[i+1]);
                if(cached_values[i].value <= cached_values[i+1].value){
                    //swap(&cached_values[0], &cached_values[i]);
                    break;

                }
            }
        } else {
            swap_chache(&cached_values[0], &cached_values[active_count - 1]);
            active_count--;
            if (active_count > 0) {
                //quicksort(cached_values, 0, active_count - 1);
                for(int i = 0; i < active_count - 1; i++){
                    swap_chache(&cached_values[i], &cached_values[i+1]);
                    if(cached_values[i].value <= cached_values[i+1].value){
                        //swap(&cached_values[0], &cached_values[i]);
                        break;
                    }
                }
            }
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