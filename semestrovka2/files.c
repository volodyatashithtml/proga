#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef unsigned long long int ulli;
#define FILE_SIZE 50000000//173253329
#define NUM_MIN 1
#define NUM_MAX 100000

time_t generate_file(const char*);

time_t generate_file(const char *output_file){
  srand(time(NULL));
  
  FILE *file;
  time_t start = time(NULL);

  file = fopen(output_file, "w");
  if(!file){
    perror("Failed to open file");
  }
  else{
    for(ulli i = 0; i < FILE_SIZE; ++i) fprintf(file, "%d ", rand() % (NUM_MAX - NUM_MIN) + NUM_MIN);
    fclose(file);
  }  
  return time(NULL) - start;
}

int main(int argc, char *argv[]){
  if(argc != 2){
    printf("%s <output_file\n", argv[0]);
    return 1;
  }

  time_t all_time = generate_file(argv[1]);
  printf("Time to generate file %s: %ld\n", argv[1], all_time);
  return 0;

}
