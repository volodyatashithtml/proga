//проверка строки на циклическую перестановку другой
#include <stdio.h>
#include "word.h"
/*
int str_len(char *str){
    int len = 0;
    while(str[len] != '\0'){
        len++;
    }
    return len;
}

int substr(char *str_circle, char* str){
    int len_circle = str_len(str_circle);
    int len_str = str_len(str);
    int j;
    for(int i = 0; i <= len_circle - len_str; i++){
        for(j = 0; j < len_str; j++){
            if(str_circle[i + j] != str[j]){
                j = 0; 
                break;
            }
        }
        if(j == len_str){
            return 1;
        }
    }
    return 0;
}

int cycle_rot(char *str_circle, char *str){
    int len_circle = str_len(str_circle);
    int len_str = str_len(str);

    if(len_circle != len_str){
        return 0;
    }

    char double_circle[2 * len_str + 1];
    for(int i = 0; i < len_circle; i++){
        double_circle[i] = str_circle[i];
        double_circle[i + len_circle] = str_circle[i];
    }
    double_circle[2 * len_str] = '\0';

    return substr(double_circle, str);

}
int main(){
    char *circle = readword();
    char *str = readword();

    if(cycle_rot(circle, str)){
        printf("%s подстрока %s", str, circle);
    } else{
        printf("%s не подстрока %s", str, circle);
    }

}
*/

//степень двойки в одну строку 
/*
int is_power_of_two(int n) {
    return n > 0 && !(n & (n - 1));
}

int main(){
    printf("%d", is_power_of_two(4));
}
*/

// рекурсия
// int calculate_depth(int x) {
//     if (x < 0 || x > 600) return 0; // Условие выхода: глубина = 0
//     return x + calculate_depth(x / 3 - 3); // Увеличиваем глубину на 1
// }

// int main() {
//     int max_depth = 0;
//     int min_x = -1;

//     for (int x = 0; x <= 600; x++) {
//         int depth = calculate_depth(x);
//         if (depth > max_depth) {
//             max_depth = depth; // Обновляем максимальную глубину
//             min_x = x;         // Сохраняем минимальное x
//         }
//     }

//     printf("Минимальное x с максимальной глубиной рекурсии: %d\n", min_x);
//     printf("Максимальная глубина рекурсии: %d\n", max_depth);

//     return 0;
// }

// элементы меньше слева относительно a[0], больше справа
// #include <stdio.h>

// int partition(int *arr, int size) {
//     if (size <= 1) return 0; // Если массив пуст или состоит из одного элемента, ничего не делаем.

//     int item = arr[0]; // Первый элемент массива
//     int left = 1;       // Указатель на левую границу
//     int right = size - 1; // Указатель на правую границу

//     while(left <= right){
//         while(left <= right && arr[left] < item) left++;
//         while(left <= right && arr[right] >= item) right--;

//         if(left < right){
//             int tmp = arr[left];
//             arr[left] = arr[right];
//             arr[right] = tmp;
//         }

//         /*
//         5 3 8 6 2 7 4 1
//         5 3 4 2 6 7 8 1
//         5 3 4 2 6 7 8 1
//         */  
//     }

//     // Меняем первый элемент (pivot) с последним элементом из левой части (right)
//     arr[0] = arr[right];
//     arr[right] = item;

//     // Возвращаем новую позицию pivot
//     return right;
// }

// int main() {
//     // int size;
//     // scanf("%d", &size);
//     // int arr[size];
//     // for(int i = 0; i < size; i++){
//     //     scanf
//     // }

//     int arr[] = {5, 3, 8, 6, 2, 7, 4, 1};
//     int size = sizeof(arr) / sizeof(arr[0]);

//     // Выполняем разбиение массива
//     int pivot_index = partition(arr, size);

//     // Выводим результат
//     printf("Новая позиция pivot: %d\n", pivot_index);
//     printf("Преобразованный массив: ");
//     for (int i = 0; i < size; i++) {
//         printf("%d ", arr[i]);
//     }
//     printf("\n");

//     return 0;
// }

/*
5 3 8 6 2 7 4 1
5 3 4 2 6 7 8 1
5 3 4 2 6 7 8 1
*/
// 11 ходов

// int 
// find_dup(int *mas, int size) {
//     int left = 0, right = size - 1;

//     while (left < right) {
//         int mid = (left + right) / 2;

//         if (mas[mid] == mid) {
//             left = mid + 1;
//         } else {
//             right = mid;
//         }
//     }
    
//     return mas[left];
// }


// int main() {

//      // Пример массива
//     int a[11] = {0, 1, 2, 3, 4, 5, 6, 6, 7, 8, 9};

//     int duplicate = find_dup(a, 11);
//     printf("Повторяющееся значение: %d\n", duplicate);

//     return 0;
// }
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int x;
    struct node *left, *right;
} tree;

// Глобальная переменная для отслеживания значений в узлах
int current_value = 1;

// Функция для построения минимального АВЛ-дерева заданной высоты h
tree *build(int h) {
    if (h == 0) {
        return NULL; // Дерево высоты 0 — пустое
    }
    if (h == 1) {
        // Дерево высоты 1 — узел без потомков
        tree *new_node = (tree *)malloc(sizeof(tree));
        new_node->x = current_value++;
        new_node->left = new_node->right = NULL;
        return new_node;
    }

    // Создаем новый узел
    tree *new_node = (tree *)malloc(sizeof(tree));
    
    // Рекурсивно строим левое и правое поддеревья
    new_node->left = build(h - 1);
    new_node->x = current_value++;
    new_node->right = build(h - 2);

    return new_node;
}

// Функция для вывода дерева (симметричный обход)
void inorder(tree *root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->x);
    inorder(root->right);
}

// Тестирование
int main() {
    int h = 6; // Высота дерева
    tree *root = build(h);

    printf("Inorder traversal of the AVL tree:\n");
    inorder(root);
    printf("\n");

    return 0;
}
