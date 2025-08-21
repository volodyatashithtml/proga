#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern void print(float** matr, size_t n, size_t m);
extern size_t min_colum(float **matr, size_t n, size_t pos);
extern void change_lines(float **matr, size_t from, size_t to, size_t start, size_t end);
extern void gauss(float **matr, size_t n, size_t m);
size_t min_colum_c(float **matr, size_t m, size_t i, size_t j){
	size_t min = i;
	for(size_t k = i; k < m; ++k) min = matr[k][j] < matr[min][j] ? k : min;
	return min;
}

void change_lines_c(float **matr, size_t from, size_t to, size_t start, size_t end){
	float buf;
	for(size_t i = start; i < end; ++i){
		buf = matr[from][i];
		matr[from][i] = matr[to][i];
		matr[to][i] = buf;
	}
}

void gauss_c(float **matr, size_t n, size_t m){
	float alpha, min;
	for(size_t i = 0; i < n; ++i){
		min = min_colum(matr, m, i);
		change_lines(matr, i, min, i, m);
		for(size_t j = i + 1; j < n; ++j){
			alpha = -matr[j][i] / matr[i][i];
			for(size_t k = i; k < m; ++k){
				matr[j][k] += matr[i][k] * alpha;
			}
		}
	}
}

void print_c(float **matr, size_t n, size_t m){
	for(size_t i = 0; i < n; ++i){
		for(size_t j = 0; j < m; ++j){
			printf("%g ", matr[i][j]);
		}
		putchar('\n');
	}
}


float **generate( size_t n, size_t m){
	float **matr = malloc(n * sizeof(float*));
	for(int i = 0; i < n; ++i){
		matr[i] = malloc(m * sizeof(float));
		for(int j = 0; j < m; ++j){
			matr[i][j] = rand() % 100;
		}
	}
	return matr;
}

void clean(float **matr, size_t n){
	for(size_t i = 0; i < n; ++i) free(matr[i]);
	free(matr);
}
int main(){
	srand(time(NULL));
	size_t n = 9;
	float **matr = generate(n, n);
	print(matr, n, n);
	gauss(matr, n, n);
	putchar('\n');
	print(matr, n, n);
	clean(matr, n);
	return 0;
}
