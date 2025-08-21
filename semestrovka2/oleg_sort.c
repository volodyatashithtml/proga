#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUF_SIZE 15000000
#define MAX_CHUNKS 1000
#define MAX_NUM 1000000

int compare(const void *x, const void *y){
  return (*(int*)x - *(int*)y);
}

int split_chunks(const char* input_file){
  
  FILE *file = fopen(input_file, "r");
  if(!file){
    perror("Failed to open file. sort");
    exit(1);
  
  }
  int *buf = malloc(BUF_SIZE * sizeof(int));
  if(!buf){
    perror("No memory for malloc");
    exit(1);
  }
  int num_chunks = 0;  
  while(!feof(file)){
    int counter = 0;
    while(counter < BUF_SIZE){
      fscanf(file, "%d", &buf[counter]);
      getc(file);
      ++counter;
    }
    
    qsort(buf, counter, sizeof(int), compare);

    char *chunk_name = calloc(64, 1);
    sprintf(chunk_name, "%s_temp%d", input_file, num_chunks);
    FILE *chunk_file = fopen(chunk_name, "w");
    for(int i = 0; i < counter; ++i)
      fprintf(chunk_file, "%d ", buf[i]);
    fclose(chunk_file);
    free(chunk_name);
    ++num_chunks;
  }

  free(buf);  
  return num_chunks;
}

void merge_chunks(int num_chunks, const char* input_file, const char *output_file){
  FILE* input[MAX_CHUNKS];
  int values[MAX_CHUNKS];
  
  char *chunk_name = calloc(64, 1);
  for(int i = 0; i < num_chunks; ++i){
    sprintf(chunk_name, "%s_temp%d", input_file, i);
    input[i] = fopen(chunk_name, "r");
    if(!input[i]){
      perror("Failed to open file");
      exit(1);
    }
    fscanf(input[i], "%d ", &values[i]);
  }
  free(chunk_name);
  FILE *output = fopen(output_file, "w");
  if(!output){
    perror("Filed to create file");
    exit(1);
  }
  while(1){
    int min_index = -1;
    for(int i = 0; i < num_chunks; ++i){
      if(values[i] != MAX_NUM + 1)
        if(min_index == -1 || values[i] < values[min_index])
          min_index = i;
    }
    //printf("%d", values[min_index]);
    if(min_index == -1) break;
    fprintf(output, "%d ", values[min_index]);
    if(fscanf(input[min_index], "%d ", &values[min_index]) != 1){
      values[min_index] = MAX_NUM + 1;
    }
  }

  for(int i = 0; i < num_chunks; ++i){
    fclose(input[i]);
  }
  fclose(output);
}

time_t sort_file(const char *input_file){
  time_t start = time(NULL);
  char *name_sorted = calloc(64, 1);
  sprintf(name_sorted, "%s_sorted", input_file);
  merge_chunks(split_chunks(input_file), input_file, name_sorted);
  return time(NULL) - start;
}

int main(int argc, char *argv[]){
  if(argc != 2){
    printf("%s <input_file>\n", argv[0]);
    return 1;
  }
  time_t all_time = sort_file(argv[1]);
  printf("Time to sort file %s: %ld", argv[1], all_time);
  return 0;
}
