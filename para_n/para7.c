/*

int f(){
    static int x = 1;
    x++

}

f()
auto все локальный переменные по умолчанию всегда auto

литтерал
x = 1; (1 - это литерал, информация до записи в память)
2.0 - вещественный литерал 
'c' - int
const char s[] = "hello"  //- int() 'это для понимания, а не синтаксис

char *s[] = "hello" //так можно писать, но строка не меняется, а указатель меняется, лучше писать const char *s[] = "hello"

strlen(const char* s) //функция чтобы узнать размер строки

strlen(const char* s) = char *s/strlen(s) 
//non const -> const // так можно
//const -> non const //ТАК ДЕЛАТЬ НЕЛЬЗЯ БЛЯТЬ ДОЛБАЕБ СУКА ТОЛЬКО ПОСМЕЦ ТЕБЯ ВЫЕБУТ 5 БОМЖЕЙ СПИДОЗНЫХ

unsigned strlen(const char* s) // unsigned - число без минуса
char* strcpy(char*, dest, const char* source); копирование
char* strncpy(char*, dest, const char* source, unsigned n); копируем не больше чем n
strcat() // присоеденение второй строки к первой
strncat() // присоеденение n элементов второй строки
int strcmp(const char* s1, const char* s2) // сравнение строк
int strncmp
char* strchr(const char* s, char c)  //ищет первое вхождение символа 'с' в строке
char* strstr(const char * s1, const char* s2) // одна строка входит в другую

NULL = (void*) 0  // нулевой указатель

Динамические массивы
подключаем stdlib.c
две функции для работы с ними
void* malloc(unsigned nbytes) // параметр - количество памяти
void* calloc(unsigned n, insigned size) // несколько символов по какой то памяти
void* realloc(void* p+r, unsigned nbytes)

int * arr = (int *) calloc(n, sizeoff(int)); sizeoff // кол во памяти инта
void free(char* s) free arr

Двойной динамический массив

// фотка вызова динамического массива

//считывание???
char* readline(){
    int default_size = 64, i = 0, c, n = default_size;
    char * buf = calloc(n, sizeof(char));
    if(buf == NULL){
        return NULL;        
    }
    while((c = getchar()) != '\n'){
        if(i == n - 1){
            n += default_size;
            buf = realloc(buf, n*sizeoff(char));
            if(buf == NULL){
                return NULL;
            }
        }
        buf[i++] = c;
    }
    buff[i] = '/0']
    return buf;
}

//ДОМАШКА
//Написать туже самую функция только для предложения 

*/
/*
Ввод предложения, найти саммое длинное слово
Ввод предложения, посчитать кол-во полиндромов
Посчитать кол-во слов, которые встречаются только один раз
Отсортировать предложение методом пузырька
*/