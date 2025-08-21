/*
Поиск пути в лабиринте
Описание: найти путь из стартовой точки в конечную в лабиринте N*M.
Ввод: Матрица лабиринта, стартовая и конечная точки.
Вывод: Список координат пути или сообщение о его отсутствии.
Ограничение на сложность: N*M.
*/


#include <stdio.h>
#include <stdlib.h>

void init_matrix(int n, int m, int matrix[n][m]){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            scanf("%d", &matrix[i][j]);
        }
    }
}

void print_matrix(int n, int m, int matrix[n][m]){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            printf("%d ", matrix[i][j]);
        }
        putchar('\n');
    }
}

/*
Поиск пути в лабиринте
Описание: найти путь из стартовой точки в конечную в лабиринте N*M.
Ввод: Матрица лабиринта, стартовая и конечная точки.
Вывод: Список координат пути или сообщение о его отсутствии.
Ограничение на сложность: N*M.



я иду влево

потому что не могу пойти вправо, вниз, вверх
так же я не иду влево, если до этого шшел в противоположном направлении


*/

void labirint(int n, int m, int matrix[n][m], int start_i, int start_j, int end_i, int end_j){

    if(start_i == end_i && start_j == end_j){
        printf("%d[%d][%d]", matrix[start_i][start_j], start_i, start_j);
        return;
    }
    printf("%d[%d][%d] -> ", matrix[start_i][start_j], start_i, start_j);

    if(matrix[start_i][start_j] == matrix[start_i + 1][start_j] && matrix[start_i][start_j] != matrix[start_i - 1][start_j]){ // вниз
        labirint(n, m, &(*matrix), start_i + 1, start_j, end_i, end_j);

    } else if(matrix[start_i][start_j] == matrix[start_i][start_j + 1]){ //вправо
        labirint(n, m, &(*matrix), start_i, start_j + 1, end_i, end_j);

    } else if(matrix[start_i][start_j] == matrix[start_i - 1][start_j] && start_i - 1 >= 0 && matrix[start_i][start_j] != matrix[start_i + 1][start_j]){ //ввверх
        labirint(n, m, &(*matrix), start_i - 1, start_j, end_i, end_j);

    }else if(matrix[start_i][start_j] == matrix[start_i][start_j - 1] && start_j - 1 >= 0){ //влево
        labirint(n, m, &(*matrix), start_i, start_j - 1, end_i, end_j);
    }
}



// void labirint(int n, int m, int matrix[n][m], int start_i, int start_j, int end_i, int end_j){
//     while(start_i != end_i && start_j != end_j){
//         if(matrix[start_i][start_j] == matrix[start_i + 1][start_j]){

//         }
//     }
// }




int main(){
    int n = 4, m = 4, matrix[n][m];
    init_matrix(n, m, &(*matrix));
    print_matrix(n, m, &(*matrix));
    labirint(n, m, &(*matrix), 0, 0, 3, 3);
}