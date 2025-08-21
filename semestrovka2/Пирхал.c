#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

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
    int storage_index;
} CacheValue;

static void swap_chache(CacheValue* a, CacheValue* b) {
    CacheValue temp = *a;
    *a = *b;
    *b = temp;
}

static int partition_chache(CacheValue arr[], int low, int high) {
    CacheValue pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; ++j) {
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

static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static int partition(int arr[], int low, int high) {
    int mid = low + (high - low) / 2;
    int pivot = arr[mid];
    swap(&arr[mid], &arr[high]);
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

static void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

static void init_storage(FileStorage *s, const char *filename) {
    s->file = fopen(filename, "r");
    if (!s->file) {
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

static void next_value(FileStorage *s) {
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
            fclose(s->file);
            free(s->buffer);
            s->file = NULL;
            s->buffer = NULL;
        }
    }
}

int external_sort(const char **input, size_t max_size, size_t max_count) {
    int *buffer = malloc(max_size * sizeof(int));
    int chunk_count = 0;
    char temp_name[256];
    int num_files = sizeof(input) / sizeof(input[0]);
    
    for (int i = 0; i < num_files; ++i) {
        FILE *in = fopen(input[i], "r");
        if (!in) {
            exit(EXIT_FAILURE);
        }

        while (1) {
            int count = 0;
            while (count < max_size && fscanf(in, "%d", &buffer[count]) == 1) {
                ++count;
            }
            if (count == 0) break;

            quicksort(buffer, 0, count - 1);

            snprintf(temp_name, sizeof(temp_name), "temp_%d.txt", chunk_count);
            FILE *temp = fopen(temp_name, "w");
            for (int j = 0; j < count; ++j) {
                fprintf(temp, "%d\n", buffer[j]);
            }
            fclose(temp);
            ++chunk_count;
        }
        fclose(in);
    }
    free(buffer);

    FileStorage *storages = malloc(chunk_count * sizeof(FileStorage));
    CacheValue *cached_values = malloc(chunk_count * sizeof(CacheValue));

    for (int i = 0; i < chunk_count; ++i) {
        snprintf(temp_name, sizeof(temp_name), "temp_%d.txt", i);
        init_storage(&storages[i], temp_name);
        cached_values[i].value = storages[i].current_value;
        cached_values[i].storage_index = i;
    }

    int active_count = chunk_count;
    quicksort_chache(cached_values, 0, active_count - 1);

    FILE *out = fopen("output.txt", "w");
    if (!out) {
        exit(EXIT_FAILURE);
    }

    while (active_count > 0) {
        CacheValue min_val = cached_values[0];
        fprintf(out, "%d\n", min_val.value);

        int storage_index = min_val.storage_index;
        next_value(&storages[storage_index]);

        if (storages[storage_index].is_valid) {
            cached_values[0].value = storages[storage_index].current_value;
            for(int i = 0; i < active_count - 1; i++){
                swap_chache(&cached_values[i], &cached_values[i+1]);
                if(cached_values[i].value <= cached_values[i+1].value){
                    break;
                }
            }
        } else {
            swap_chache(&cached_values[0], &cached_values[active_count - 1]);
            --active_count;
            if (active_count > 0) {
                for(int i = 0; i < active_count - 1; i++){
                    swap_chache(&cached_values[i], &cached_values[i+1]);
                    if(cached_values[i].value <= cached_values[i+1].value){
                        break;
                    }
                }
            }
        }
    }
    for (int i = 0; i < chunk_count; ++i) {
        snprintf(temp_name, sizeof(temp_name), "temp_%d.txt", i);
        remove(temp_name);
    }
    free(storages);
    free(cached_values);
    fclose(out);
    return 1;
}
