#include <stdio.h>
#include "bitmass.h"

int main(){
    bitmas *bitarr1 = create_massive();
    bitmas *bitarr2 = create_massive();

    for(int i = 0; i < 8; i++){
        if(i < 4){
            set_bit(bitarr1, i);
            clear_bit(bitarr2, i);
        } else {
            clear_bit(bitarr1, i);
        }
    }
    set_bit(bitarr1, 8);
    printf("%ld %ld", bitarr1 -> size, bitarr2 -> size);
    bitmas *bit_res = AND_OR_XOR(bitarr1, bitarr2, '&');
    print_bit(bit_res);
    putchar('\n');
    printf("%ld %ld", bit_res -> size, bit_res -> cap_size);

}