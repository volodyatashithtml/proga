/*
 Дана последовательность из n интервалов (a_i, b_i), где ai < bi. Используя 
 объединение интервалов, составить новую последовательность 
 из упорядоченных непересекающихся интервалов (b_i < a_i+1). Исходная последовательность неупорядочена.

*/

#include <stdio.h>
#include <stdlib.h>

#include "list.h"


int main(){
    node *intervals = NULL;
    circle_push_back(&intervals, 2);
    print_list(intervals);
    putchar('\n');
    sort_list(intervals);
    print_list(intervals);
    putchar('\n');
    split_int(intervals);
    //clean_intervals(intervals);
    print_list(intervals);
    putchar('\n');

}
/*
1 4 1 6 2 5 6 7
*/