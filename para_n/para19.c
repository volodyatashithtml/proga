/*

ПЕРЕДАЕМ В МЭЙН ПАРАМЕТРЫ???
*/

#include <stdio.h>

int main(int argc, char **argv) {
    printf("argc - %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("%d - %s\n", i, argv[i]);
    }

    printf("%d\n", argv[argc] == NULL);
}

/*
КАК РАБОТАТЬ С УТЕЧКОЙ ПАМЯТИ???
я знаю как с valgrind работать(


ОТЛАДКА 
еомпилируем с флагом -g
пишем gdb и файл

через b write breakpoint na func cherez b main or b main:n
run
step or next
p переменная    для вывода значений переменной



*/
/*
ЧИАТАЕМ ДАННЫ С СТРОК В ПЕРЕМЕННЫЕ??
*/

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    int x;
    float y = 1;
    char s[1000] = "123 4.5";
    
    sscanf(s, "%d", &x);
    printf("%d\n", x);

    sprintf(s, "%f", y);
    printf("%s\n", s);
}

/*

#include <stdlib.h>
#include <time.h>
РАНДОМ В СТДЛИБ??????????????

#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    [0, b] - rand() % (b + 1)
    [a, b] - rand() % (b - a + 1) + a
}
*/

/*
ФУНКЦИИ ВРЕМЕНИ ?!?!?!?!?!

НЕ БУДЕТ
*/

/*
ДОСРОЧНО ЗАКАНЧИВАЕМ РАБОТУ ПРОГРАММЫ

exit()

abort(); аварийное завершение программы

atxit(func) что выдать при выходе



#include <stdlib.h>
#include <stdio.h>

void clean(int n, void *arg) {
    printf("%d\n", *((int*)arg));
}

int x = 1;

int main() {
    on_exit(clean, (void*)&x);
    if (x == 1) {
        return 0;
    }
}
*/

/*
ВРЕМЯ НА ПРОЦЕССОРЕ ??!???? время

#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>

и еще чото я забыл
time_t структура которая 

t показывает секунды



#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>

int main() {
    time_t mytime;
    time(&mytime);
    struct tm *now = localtime(&mytime);

    printf("(%d, %d, %d)\n", now->tm_hour, now->tm_min, now->tm_sec);
    printf("%s\n", ctime(&mytime));
 
}  
    #include <stdlib.h>
    #include <time.h>
    #include <unistd.h>
    #include <stdio.h>

    int main() {
        time_t start, end;
        time(&start);
        long long i = 0, n = 10000000000;
        while (i < n) i++;
        time(&end);
        printf("%ld\n", end - start);
    }  


*/
/*

STRING.H VOZVRASHENIE

   strcpy strncpy
    strdup strndup

    memcpy();
    memset();

*/