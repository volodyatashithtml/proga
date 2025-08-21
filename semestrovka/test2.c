#include <stdio.h>
#include "bitmass.h"
typedef unsigned long long ull;
int main(){
    bitmas* bitarr = create_massive();
    for(int i = 0; i < 16; i++){
        if(i == 0){
            set_bit(bitarr, i);
        } else {
            if(i > 7){
                set_bit(bitarr, i);
            } else {
                clear_bit(bitarr, i);
            }
        }
    }
    set_bit(bitarr, 7);
    set_bit(bitarr, 5);
    printf("%ld\n", bitarr -> cap_size);
    for(int i = 0; i < (bitarr -> size + 7) / 8; i++){
        printf("%u ", bitarr -> data[i]);
    }
    putchar('\n');
    print_bit(bitarr);
    putchar('\n');


    print_bit(bitarr);
    putchar('\n');
    for(int i = 0; i < (bitarr -> size + 7) / 8; i++){
        printf("%u ", bitarr -> data[i]);
    }
    putchar('\n');
    left_shift(bitarr, 9);
    //resize(bitarr, 7);
    print_bit(bitarr);
    putchar('\n');
    printf("ВВеди число пж: ");
    ull num;
    scanf("%llu", &num);
    bitmas *bit_ll = perevod(num);
    //bit_ll -> data[2] = 255;
    print_bit(bit_ll);
    putchar('\n');
    printf("%d", (123456789 / 8) & 1);


    // size_t x = -3;
    // printf("%lu", x);
    // set_bit(bitarr, 0);
    // set_bit(bitarr, 1);
    // set_bit(bitarr, 2);
    // set_bit(bitarr, 3);
    // print_bit(bitarr);
    // printf("%u", bitarr -> data[0]);
    // putchar('\n');
    // clear_bit(bitarr, 4);
    // clear_bit(bitarr, 5);
    // clear_bit(bitarr, 6);
    // clear_bit(bitarr, 7);
    // print_bit(bitarr);
    // bitarr -> data[0 / 8] >> (0 % 8);
    // printf("%u", bitarr -> data[0]);
    // bitarr -> data[1] = 1;
    // bitarr -> size += 8;
    // bitarr -> cap_size *= 2;
    // putchar('\n');
    // print_bit(bitarr);
    //  putchar('\n');
    // printf("%d", read_bit(bitarr, 0));


}