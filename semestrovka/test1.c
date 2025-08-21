#include <stdio.h>
#include "bitarranuar.h"
int main(){
    barray *bitarr = create_barray(8);
    for(int i = 0; i < 16; i++){
        if(i % 2 == 0){
            setBit(bitarr, i);
        } else {
            clearBit(bitarr, i);
        }
    }
    printBarr(bitarr);
    putchar('\n');
    printf("size:%u cap_size%u", bitarr -> size, bitarr -> temp_max);
    putchar('\n');
    FILE *fptr = fopen("new_mass.txt", "r+");
    writeBarrFile(bitarr, fptr);
    printBarr(bitarr);
    putchar('\n');
    barray *bitarr_file = readBarrFile(fptr);
    printf("size:%u cap_size%u", bitarr_file -> size, bitarr_file -> temp_max);
    putchar('\n');
    printBarr(bitarr);
    putchar('\n');
    
}