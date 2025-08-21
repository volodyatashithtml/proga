/*

Структуры йоус
сзоднание структуры

struct name{
    int x;
    float y;
    char arr[64];

}
теперь можно создавать пееременные с типом данным name

struct name f;

int i = 0;

a.x = 10;
i = a.x;


struct name b = {1 , 1.0, "Hello"}; порядок инициализации важен, в том порядке, как и задавал в структуре
                {1}; остальным дасться 0, первому присваивание
                {.y = 2.0}; поле с указанным именем, остальным 0
.

структуры могут быть вложенными

struct name{
    int x;
    float y;
    char arr[64];
    sctruct name2{
    ...
    ...
    ...

    } x;
    название поля чтобц было удобнеее
}


структуры без названия
struct {
    ...
    ...
    ...
} x;


Использование анонимных структур внутри


struct name{
    int x;
    float y;
    char arr[64];
    sctruct{
    ...
    int i;
    ...

    } ;
    
}


Память выравнивается по максимальному элементы
struct name{
    int x; 4 байта
    short y; 2+2 байта по фпакт семь, а по итогу 12 байт
    char z; 1+3 байт
}


struct  name *ptr = &a

ptr -> a

typedef float temperature; создание ситнонима структур

typedef struct name{            
    int x;
    float y;
    char arr[64];
    sctruct{
    ...
    int i;
    ...

    } ;
    
} New struct;

typedef struct {
    int x;
    float y;
    char arr[64];
    sctruct{         //тут просто создаем синоним
    ...
    int i;
    ...

    } ;
    
} New struct;

//
UNION
union name {
    int x;
    float y;
    char c;

}
union та же структура, но мы можем использовать что то одно из списка структуры
// консервируем 

enum - перечесление целочисленных именованых констант

enum Day{ 
    MONDAY,
    TUESDAY, // если не указывать значения то 0, 1, 2, 3;
    ...
    SUNDAY
}
enum Day a; новый тип данных 
if a == MONDAY аля макросы, только прогерские








*/