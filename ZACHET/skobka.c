#include <stdio.h>
/*
Максимальная глубина вложенных скобок
Описание: найти максимальную глубину вложенности скобок в строке.
Ввод: Строка с выражением.
Вывод: Максимальная глубина вложенности или -1, если выражение некорректно.
Ограничение на сложность: O(n)

*/

int skobki(){
    char c;
    int validate_count = 0, max_vlozh_count = 0, max_vlozh = 0;
    while ((c = getchar()) != '\n'){
        if (validate_count < 0){
            break;
        } else{
            if (c == '('){
                validate_count++;
                max_vlozh_count++;
            } else if (c == ')'){
                validate_count--;
                if(max_vlozh_count > max_vlozh){
                    printf("cnt%d max%d\n", max_vlozh_count, max_vlozh);
                    max_vlozh = max_vlozh_count;
                    max_vlozh_count = 0;
                }
            }
        }
    }
    if (validate_count != 0){
        return -1;
    } else{
        printf("%d\n", max_vlozh);
        return 0;
    }
}

int main(){
    skobki();
    
}