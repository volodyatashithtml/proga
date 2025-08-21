#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_CAP_SIZE 32

////
typedef unsigned long long ulonglong;

typedef struct bitmassiv{
    unsigned char *data; // массив битов
    size_t size; // кол-во фактически задействованных битов
    size_t cap_size; // кол-во битов возможная для изменения без расширения(на данный момент)
} bitmas;
///////////////////////////////////////
void resize(bitmas*, size_t);
int read_bit(bitmas*,size_t); // использую раньше и пишу прототипы
void print_bit(bitmas*);

/////////////////////////////////////////
size_t amount_all_bytes(bitmas *bitarr){
    return (bitarr -> size + 7) / 8;
}
size_t amount_cap_bit(bitmas *bitarr){
    return amount_all_bytes(bitarr) * 8;
}
size_t index_byte(int index){
    return index / 8; 
}
size_t index_bit(int index){ 
    return index % 8; 
}
///////////////////////////////////////////

/*
    0            255

00000000         11111111 

1 1 1 1 

*/



////////////////////////////

bitmas *create_massive(){
    bitmas *bitarr = (bitmas*)malloc(sizeof(bitmas));
    if(!bitarr){
        perror("error, malloc: "); // проверка на ошибку 
        return 0;
    } 
    bitarr -> cap_size = DEFAULT_CAP_SIZE; //  на константу поменять
    bitarr -> data = (unsigned char*)calloc(amount_all_bytes(bitarr), sizeof(unsigned char)); // память
    if(!(bitarr -> data)){
        perror("ERROR PAMYAT");
        free(bitarr);          
        return 0;
    }
    bitarr -> size = 0;
    return bitarr;
}

/*

7 / 8 = 0

14 / 8 = 1



кап сайз 32

размер 1
индекс 1
вызываю ресайз


*/

//БАЗОВЫЕ ОПЕРАЦИИ С БИТАМИ
void set_bit(bitmas *bitarr, size_t index){
    if(index >= bitarr -> cap_size || index >= bitarr -> size){
        resize(bitarr, index);
    }
    bitarr -> data[index_byte(index)] |= (1 << (index_bit(index)));

}
/*

1 1 1 0 1 1 1 1 

0 0 0 1 0 0 0 0




ind 0 1 2 3 4 5 6 7
    1 1 1 1 0 0 0 0

ind 7 6 5 4 3 2 1 0
    1 0 0 0 0 0 0 0   со сдвигом на 3 влево

11110000
    |
00000001
   ||
11110001               OR 1 | 1 и разные дают 1

*/
void clear_bit(bitmas *bitarr, size_t index){
    if(index >= bitarr -> size || index >= bitarr -> cap_size){
        resize(bitarr, index);
    }
    bitarr -> data[index_byte(index)] &= ~(1 << (index_bit(index))); // вот сюда нужно 

}

/*
11110000

             чтобы сделать бит в ноль, делаем маску 00000001, шифтим до бита который нужно поменять
             инверсируем и применяем AND
11110000
    &
01111111
    ||
01110000
*/

/*
если хотим больше сделать
    увеличиваем размер
    если (индекс + 8) / 8 * 8 > мекущий кап сайз
        увеличиваем кап сайз
        мак же реалок, количество байт изменилось 

если хотим меньше сделать
    уменьшаем размер
    если (индекс + 8) / 8 * 8 < текущий кап сайз
        уменьшаем кап сайз
        так же реалочим сам массив, количестов байтов изменилось


*/






void resize(bitmas *bitarr, size_t index){
    //printf("new size: %ld\n", new_byte_size);
    if(index >= bitarr -> size){
        bitarr->size = index + 1; 
        size_t new_cap_size = amount_cap_bit(bitarr);
        size_t new_byte_size = new_cap_size / 8;

        if(new_cap_size >= bitarr -> cap_size){
            while(new_cap_size > bitarr -> cap_size){
                bitarr -> cap_size += 8;
            }
            unsigned char *temp = (unsigned char*)realloc(bitarr -> data, new_byte_size*sizeof(unsigned char));
            if(temp == NULL){
                perror("error realloc: ");
                return;
            }
            bitarr -> data = temp;
        }
    } else {
        size_t new_size = index + 1;
        size_t new_cap_size = (new_size + 7) / 8 * 8;  
        size_t new_byte_size = new_cap_size / 8;
        size_t null_bit = bitarr -> size - new_size;
        size_t null_bytes = null_bit / 8;
        if((index + 1) % 7 == 0){
           for(size_t i = amount_all_bytes(bitarr) - 1; i >= index / 7; i--){
                bitarr -> data[i] = 0;
                printf("%ld we do byte null\n", i);
            } 
            while(new_cap_size < bitarr -> cap_size){
                bitarr -> cap_size -= 8;
            }
            unsigned char *temp = (unsigned char*)realloc(bitarr -> data, new_byte_size*sizeof(unsigned char));
            if(temp == NULL){
                perror("error realloc: ");
                return;
            }
            bitarr -> data = temp;
            bitarr -> size = new_size;
            return;
        }
        if(null_bytes > 0){
            for(size_t i = amount_all_bytes(bitarr) - 1; i >= amount_all_bytes(bitarr) - null_bytes; i--){
                bitarr -> data[i] = 0;
                printf("%ld we do byte null\n", i);
            }
        }
        // print_bit(bitarr);       отладка
        // putchar('\n');
        if(null_bit % 8 > 0){
            for (size_t i = bitarr->size - null_bit; i < bitarr->size; i++) {
                if(!read_bit(bitarr, i)){
                    printf("%ld we skip\n", i);
                    continue;
                }
                clear_bit(bitarr, i);
                printf("%ld we do bit null\n", i);
            }
        }
        while(new_cap_size < bitarr -> cap_size){
            bitarr -> cap_size -= 8;
        }
        unsigned char *temp = (unsigned char*)realloc(bitarr -> data, new_byte_size*sizeof(unsigned char));
        if(temp == NULL){
            perror("error realloc: ");
            return;
        }
        bitarr -> data = temp;
        bitarr -> size = new_size;
    }
}



/*
11111111 11111111 11111111 11111111 
01234567 89012345 67890123 45678901




7 15 23 31

7 + 7 / 8 



15 + 7 / 8 = 2 * 8 = 16

15 - 1 % 7

23 - 2 % 7

31 - 3 % 7
*/
/*
resize непосредственно свзязан с set_bit, когда мы ставим бит в не инициализированную позицию, вызываем ресайз с этой
позицией и делаем дальнейшие проверки
*/

void inv_bit(bitmas *bitarr, size_t index){
    if(index >= bitarr -> cap_size || index >= bitarr -> size){
        resize(bitarr, index);
    }
    bitarr -> data[index_byte(index)] ^= (1 << (index_bit(index)));  //индексация в системе битов справа на лево
}

/*
1 1 1 1 1 1 1 1    0 0 0 0 0 0 0 1
0 1 2 3 4 5 6 7    7 6 5 4 3 2 1 0


1 1 1 1 1 1 1 1 



11110000                                    11110000
    ^                                           ^
00000001  XOR разные дают 1, одинаковые 0   10000000
   ||                                           ||
11110001                                    01110000

*/

int read_bit(bitmas *bitarr, size_t index){
    if(index >= bitarr -> size){
        printf("this bit ne syshestvuet");
        return -1;
    }
    return (bitarr -> data[index / 8] & (1 << (index_bit(index)))) != 0;
}
/*
11110000    11110000    
    &           &              
00010000    00000001       
   ||          ||
00010000    00000000 преобразуем в логику с помощью !=


вернет 1    вернет 0



*/



//ОПЕРАЦИИ С МАССИВОМ
void add_bit_in_end(bitmas *bitarr, size_t value){
    if(bitarr -> size == bitarr -> cap_size){
        resize(bitarr, bitarr -> size - 1);
    //  printf("we resized massive\n");
    }
    if(value == 1){
        set_bit(bitarr, bitarr -> size);
    //  printf("we set 1 in end\n");
    } else if (value == 0){
        clear_bit(bitarr, bitarr -> size);
    //  printf("we set 0 in end\n");
    }
}

void del_bit_end(bitmas *bitarr){
    if(bitarr -> size == 0){
        printf("Array empty");
    } else{
        bitarr -> size --;
    }
}

void inv_all_bit(bitmas *bitarr){
    for(int i = 0; i < amount_all_bytes(bitarr); i++){
        bitarr -> data[i] ^= 255;
    }
}

/*
10111001
11111111




1 0 1 0 1 0 1 0
1 1 1 1 1 1 1 1 
0 1 0 1 0 1 0 1 
*/

int get_value_bit_in_1(bitmas *bitarr){
    if(bitarr -> data == NULL){
        return -1;
    }
    size_t count = 0;
    for(int i = 0; i < bitarr -> size; i++){
        if(read_bit(bitarr, i)) count++;
    }
    return count;
}



//БИТОВЫЕ ОПЕРАЦИИ СО ВСЕМ МАССИВОМ
bitmas *AND_OR_XOR(bitmas *bitarr1, bitmas *bitarr2, char OP){
    if(bitarr1 -> data == NULL || bitarr2 -> data == NULL){
        return NULL;
    }
    bitmas *bitarr_res = create_massive();
    if(bitarr1 -> size != bitarr2 -> size){
        return NULL;
    }
    
    bitarr_res -> size = bitarr1 -> size;
    if(bitarr_res -> size > bitarr_res -> cap_size){
        resize(bitarr_res, bitarr_res -> size - 1);
    }

    for(int i = 0; i < (bitarr1 -> size + 7) / 8; i++){
        if(OP == '&'){
            bitarr_res -> data[i] = bitarr1 -> data[i] & bitarr2 -> data[i]; 
        } else if(OP == '|'){
            bitarr_res -> data[i] = bitarr1 -> data[i] | bitarr2 -> data[i]; 
        } else if(OP == '^'){
            bitarr_res -> data[i] = bitarr1 -> data[i] ^ bitarr2 -> data[i]; 
        }
    }
    return bitarr_res;
}
/*
переписать ресайз
  1 1

функция + 7 / 8

маски функция



1 1 1 0 1 0 1 0

0 0 0 0 1 0 1 0
0 0 0 0 1 1 1 0
*/
void right_shift(bitmas *bitarr, size_t shift){
    if(bitarr -> data == NULL) {
        printf("bitarr empty");
        return;
    } else if(shift == 0) return;

    size_t bytes_amount = amount_all_bytes(bitarr);
    size_t byte_shift = shift / 8;

    if(shift >= (bitarr -> size)){
        for(int i = 0; i < bytes_amount; i++){
            bitarr -> data[i] = 0;
        }
    } else {
        if(shift % 8 == 0){
            for(int i = bytes_amount - 1; i >= shift / 8; i--){
                printf("i:%d i-shift/8:%ld\n", i, i - (shift / 8));
                bitarr -> data[i] = bitarr -> data[i - (byte_shift)];
                printf("we do shift\n");
            }
        } else {
            for (int i = bitarr->size - 1; i >= shift; i--) {
                if (read_bit(bitarr, i - shift)) {
                    set_bit(bitarr, i);
                } else {
                    clear_bit(bitarr, i);
                }
                printf("%d ", i);
                print_bit(bitarr);
                putchar('\n');
            }
        }
        for(int i = 0; i < byte_shift; i++){
            bitarr -> data[i] = 0;
            printf("%d we do byte shift\n", i);
        }

        for(int i = shift - (shift % 8); i < shift; i++){
            clear_bit(bitarr, i);
            printf("%d we do bit shift\n", i);
        }
    }
}
// *
// тут переписать для байтов

// shift na 4
//             w   r
// ````````````i```i - shift
// 10101111    7   7 - 4 = 3 
// 10101110    6   6 - 4 = 2
// 10101110    5   5 - 4 = 1
// 10101010    4   4 - 4 = 0
// 10101010


// shift на 9

// 10000101 11111111

// сначала двигаем на байты

// 00000000 10000101

// bitarr -> size - 1

// потом на битик

// 00000000 01000010



/*


11111111 10101010 1111

00000000 11111111 1010



*/


/*




1) 10101010 11111111 11111111

2) 10101010 10101010 11111111

3) 00000000 10101010 11111111


сдвиг налево в 8

1) 10101010 11111111 11111

2) 10101010 11111111 1111100000000

3) 11111111 11111000 00000



00000000 01111111 111111

00000000 10101010 111111

11111111 11111100 000000




*/

void left_shift(bitmas *bitarr, size_t shift){
    if(bitarr -> data == NULL) {
        printf("bitarr empty");
        return;
    } else if(shift == 0){
        return;
    }
    size_t bytes_amount = amount_all_bytes(bitarr);
    size_t byte_shift = shift / 8;
    size_t bit_shift = shift % 8;

    if(shift >= bitarr -> size){
        for(size_t i = 0; i < bytes_amount; i++){
            bitarr -> data[i] = 0;
        }
    } else {
        if(bit_shift == 0){
            for(size_t i = 0; i < bytes_amount - byte_shift; i++){
                bitarr -> data[i] = bitarr -> data[i + byte_shift];
            }
        } else {
            for(size_t i = 0; i < bytes_amount - byte_shift - 1; i++){
                bitarr -> data[i] = (bitarr -> data[i + byte_shift] << bit_shift) | (bitarr -> data[i + byte_shift + 1] >> (8 - bit_shift));
            }
            bitarr -> data[bytes_amount - byte_shift - 1] = bitarr -> data[bytes_amount - 1] << bit_shift;
        }
        for(size_t i = bytes_amount - byte_shift; i < bytes_amount; i++){
            bitarr -> data[i] = 0;
        }
    }
    bitarr -> size = (bitarr -> size > shift) ? bitarr -> size - shift : 0;
}

/*
shift na 4
            r   w
````````````i```i - shift
10101111    7   7 - 4 = 3 
10111111    6   6 - 4 = 2
10111111    5   5 - 4 = 1
11111111    4   4 - 4 = 0
11111111

            r   w
````````````i```i - shift
10000000    7   7 - 4 = 3 
10111111    6   6 - 4 = 2
10111111    5   5 - 4 = 1
11111111    4   4 - 4 = 0
11111111


*/ 
/*
01010101
*/
/*

1 1 1 1 0 0 0 0    



*/
/*
1 1 1 1 1 1 1 1  1 1 1 1 1 1 1 1  1 1 1 1
*/

//ЧТЕНИЕ ИЗ ФАЙЛА И ЗАПИСЬ В ФАЙЛ
bitmas *read_from_file(FILE *file){
    bitmas *bitarr_from_file = create_massive();
    int c;
    while((c = fgetc(file)) != EOF){
        if (c == '0'){
            add_bit_in_end(bitarr_from_file, 0);
        } else if(c == '1'){
            add_bit_in_end(bitarr_from_file, 1);
        } else {
            printf("error\n");
            break;
        }
    }
    return bitarr_from_file;
}

void *save_in_file(FILE *file, bitmas *bitarr){
    for(int i = 0; i < bitarr -> size; i++) fprintf(file, "%d", read_bit(bitarr, i));
}

/*
1 1 1 1 1 1 1 1  1 1 1  1  1  1  1  1  1 1 1 1 1 1 1 1
0 1 2 3 4 5 6 7  8 9 10 11 12 13 14 15

*/
//Функция для тестирования и проверки работоспособности
void print_bit(bitmas *bitarr){
    for(int i = 0; i < bitarr -> size; i++){
        printf("%d", read_bit(bitarr, i));
        if((i + 1) % 8 == 0){
            putchar(' ');
        }

    }
}

int get_value_bit_all(bitmas *bitarr){
    size_t count = 0;
    for(int i = 0; i < bitarr -> size; i++){
        if(read_bit(bitarr, i) == 1 || read_bit(bitarr, i) == 0) count++;
    }
    return count;
}


bitmas *perevod(ulonglong num){
    bitmas *bitarr = create_massive();
    int count = 0;
    for(; num > 0 ;){
        if(num % 2 == 0){
            add_bit_in_end(bitarr, 0);
        } else {
            add_bit_in_end(bitarr, 1);
        }
        count++;
        num /= 2;
    }
    //printf("%d %d %ld\n", count, count % 8, sizeof(ulonglong) - (count / 8) ); отладка
    if(count % 8 == 0){
        //printf("my sazhli suda"); отладка
        for(int i = count / 8; i < sizeof(ulonglong); i++){
            bitarr -> data[i] = 0;
            bitarr -> size += 8;
        }
        printf("we do resize in %ld\n", bitarr -> size);
    } else {
        // print_bit(bitarr);
        // putchar('\n');                               отладка
        // printf("bit size %ld\n", bitarr -> size);
        size_t null_bit = 8 - count % 8;
        for(int i = 0; i < null_bit; i++){
            clear_bit(bitarr, i + count);     // заполняем нулями до конца байта
        }
        // print_bit(bitarr);
        // printf("bit size %ld\n", bitarr -> size);    отладка
        // putchar('\n');
        for(int i = (count + 7) / 8; i < sizeof(ulonglong); i++){
            bitarr -> data[i] = 0;
            bitarr -> size += 8;
        }
    }
    bitarr -> cap_size = (sizeof(ulonglong) * 8) + 8;
    printf("%ld\n", bitarr -> cap_size);
    return bitarr;
}





/*

доп функции маленькие где считаю размеры и индексы   do

создание массива изначально с передаваемым параметром  do

ресайз и в обратную сторонуц do
 
шифты оптимизировать +-do

преобразование заготовленого числа из ll в массив битов in progress blyat

*/