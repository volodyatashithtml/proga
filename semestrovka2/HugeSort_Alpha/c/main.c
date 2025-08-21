#include "merge_sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Размер нашего чанка
#define CHUNK_SIZE 20000000

// Слияния двух отсортированных файлов в один.
void merge_files(const char *file1, const char *file2, const char *outfile) {
	FILE *fp1 = fopen(file1, "r");
	FILE *fp2 = fopen(file2, "r");
	FILE *fpOut = fopen(outfile, "w");

	int num1, num2;
	int hasNum1 = (fscanf(fp1, "%d", &num1) == 1);
	int hasNum2 = (fscanf(fp2, "%d", &num2) == 1);
	
	while (hasNum1 && hasNum2) {
		if (num1 <= num2) {
			fprintf(fpOut, "%d ", num1);
			hasNum1 = (fscanf(fp1, "%d", &num1) == 1);
		} else {
			fprintf(fpOut, "%d ", num2);
			hasNum2 = (fscanf(fp2, "%d", &num2) == 1);
		}
	}
	while (hasNum1) {
		fprintf(fpOut, "%d ", num1);
		hasNum1 = (fscanf(fp1, "%d", &num1) == 1);
	}
	while (hasNum2) {
		fprintf(fpOut, "%d ", num2);
		hasNum2 = (fscanf(fp2, "%d", &num2) == 1);
	}
	
	fclose(fp1);
	fclose(fp2);
	fclose(fpOut);
}

int open_files(){
	FILE *file = fopen("file.txt", "w");
	while(1){
		char name[50];
		scanf("%s", name);
		if(strcmp(name, "go") == 0){
			fclose(file);
			break;
		} else {
			FILE *buf = fopen(name, "r");
			int num;
			while(fscanf(buf, "%d", &num) == 1){
				fprintf(file, "%d ", num);
			}	
			fclose(buf);
		}
	}
}

int main() {
	
	const char *output_filename = "sorted.txt";
	open_files();
	
	FILE *fpIn = fopen("file.txt", "r");
	
	int max_chunks = 1000;
	char **temp_files = malloc(max_chunks * sizeof(char *));

	int chunk_count = 0;
	int *buffer = malloc(CHUNK_SIZE * sizeof(int));

	clock_t start_time = clock();
	printf("Sorting...\n");

	//Разбиение файла на чанки
	while (1) {
		int count = 0;
		while (count < CHUNK_SIZE && fscanf(fpIn, "%d", &buffer[count]) == 1) {
			count++;// Пока count не превысил размер чанка мы заполняем буфер данными из fpIn
		}// Если превысили размер чанка то тоже выходим
		
		if (count == 0)
			break; // Если чисел больше нет то завершаем
		
		merge_sort_start(buffer, count); // Сортируем буфер
		
		char temp_filename[256];
		sprintf(temp_filename, "temp_%d.dat", chunk_count);// Сохраняем имя временного файла временно
		
		FILE *fpTemp = fopen(temp_filename, "w");
		
		for (int i = 0; i < count; i++) {
			fprintf(fpTemp, "%d ", buffer[i]);// Записываем отсортированный буфер
		}
		fclose(fpTemp);
		
		temp_files[chunk_count] = strdup(temp_filename);// Сохраняем на постоянно в 
		
		chunk_count++;
		
		if (chunk_count >= max_chunks) {
			max_chunks *= 2;// Чанков не хватило, добавим
			temp_files = realloc(temp_files, max_chunks * sizeof(char *));
			
		}
		
		if (feof(fpIn))
			break;// Конец общего файла
	}
	
	fclose(fpIn);
	free(buffer);

	clock_t end_sort = clock();
	printf("Sorting completed in %ld seconds\n", (end_sort - start_time) / CLOCKS_PER_SEC);
	printf("Merging...\n");
	
	
	//Слияние временных файлов
	int round = 0;
	int current_files = chunk_count;
	while (current_files > 1) {// Пока не сольём в один
		int new_max = (current_files + 1) / 2;
		char **new_temp_files = malloc(new_max * sizeof(char *));// Слитые временные файлы
				
		int new_count = 0;
		for (int i = 0; i < current_files; i += 2) {
			if (i + 1 < current_files) {
				char merged_filename[256];
				sprintf(merged_filename, "merge_%d_%d.dat", round, new_count);
				
				merge_files(temp_files[i], temp_files[i + 1], merged_filename);// Сливаем два файла обычным слиянием
				
				remove(temp_files[i]);// Стираем прошлое
				remove(temp_files[i + 1]);
				
				new_temp_files[new_count] = strdup(merged_filename);// Сохраняем имя нового файла
				new_count++;
			} else {// Если один файл то всё переносим
				new_temp_files[new_count] = strdup(temp_files[i]);
				new_count++;
			}
		}
		for (int i = 0; i < current_files; i++) {
			free(temp_files[i]);
		}
		free(temp_files);
		
		temp_files = new_temp_files;
		current_files = new_count;
		round++;
	}
	
	clock_t end_time = clock();
	printf("Total time: %ld seconds\n", (end_time - start_time) / CLOCKS_PER_SEC);
	rename(temp_files[0], output_filename);
	remove("file.txt");	
	free(temp_files[0]);
	free(temp_files);
	
	return 0;
}

