#include <stdio.h>
#include "bitmass.h"

int main(){
    // bitmas *massiv = create_massive(8);
    // bitmas *massiv2 = create_massive(8);
    // // set_bit(massiv, 4);
    // // printf("%d\n", read_bit(massiv, 4));
    // // clear_bit(massiv, 4);
    // // printf("%d", read_bit(massiv, 4));
    // // putchar('\n');
    // // inv_bit(massiv, 4);
    // // putchar('\n');
    // // printf("%d %ld", read_bit(massiv, 4), massiv -> size);
    // // putchar('\n');
    // // set_bit(massiv, 16);
    // // printf("%d %ld\n", read_bit(massiv, 16), massiv -> size);
    // // del_bit_end(massiv);
    // set_bit(massiv, 4);
    // set_bit(massiv, 5);
    // set_bit(massiv, 6);
    // set_bit(massiv, 7);
    // set_bit(massiv2, 0);
    // set_bit(massiv2, 1);
    // set_bit(massiv2, 2);
    // set_bit(massiv2, 3);
    // clear_bit(massiv2, 4);
    // clear_bit(massiv2, 5);
    // clear_bit(massiv2, 6);
    // clear_bit(massiv2, 7);
    // printf("%d ", get_value_bit_in_1(massiv));
    // // add_bit_in_end(massiv, 0);
    // printf("%d ", get_value_bit_in_1(massiv2));
    // putchar('\n');
    // print_bit(massiv);
    // putchar('\n');
    // print_bit(massiv2);
    // bitmas *bitmas_res = AND_OR_XOR(massiv, massiv2, '^');
    // putchar('\n');
    // printf("%d ", get_value_bit_all(bitmas_res));
    // putchar('\n');
    // print_bit(bitmas_res);

    // FILE *file = fopen("bitarr.txt", "r+");
    // bitmas *bitarr_from_file = read_from_file(file);
    // putchar('\n');
    // print_bit(bitarr_from_file);
    // fclose(file);
    // FILE *fptr = fopen("bitarr_save.txt", "r+");
    // save_in_file(fptr, massiv);

    // // bitmas_res -> data[0] = 0;
    // // putchar('\n');
    // // print_bit(bitmas_res);
    // putchar('\n');
    // printf("%ld\n", bitmas_res -> size);
    // print_bit(bitmas_res);
    // for(int i = 8; i < 22; i++){
    //     set_bit(bitmas_res, i);
    // }
    // putchar('\n');
    // print_bit(bitmas_res);
    // putchar('\n');
    // left_shift(bitmas_res, 16);
    // putchar('\n');
    // print_bit(bitmas_res);
    // putchar('\n');
    // // for(int i = 0; i < (bitmas_res -> size + 7) / 8; i++){
    // //     printf("%u ", bitmas_res -> data[i]);
    // // }
    // // putchar('\n');
    // // bitmas *bitarr_test = create_massive(8);
    // // for(int i = 0; i < 20; i++){
    // //     set_bit(bitarr_test, i);
    // // }
    // // for(int i = 0; i < (bitmas_res -> size + 7) / 8; i++){
    // //     printf("%u ", bitmas_res -> data[i]);
    // // }
    bitmas *bitarr = create_massive(8);
    for(int i = 0; i < 24; i++){
        if(i % 2 == 0){
            set_bit(bitarr, i);
        } else{
            clear_bit(bitarr, i);
        }
    }
    print_bit(bitarr);

    FILE *fptr = fopen("new_mass.txt", "r+");
    save_in_file(fptr, bitarr);
    rewind(fptr);
    bitmas *bit_file = read_from_file(fptr);
    fclose(fptr);

    putchar('\n');
    print_bit(bit_file);
    putchar('\n');
    printf("bit end size:%ld, bit_file size:%ld",bitarr -> size, bit_file -> size );
    putchar('\n');
    printf("bit end cap_size:%ld, bit_file cap_size:%ld",bitarr -> cap_size, bit_file -> cap_size );

    //bitmas *bit_res = AND_OR_XOR(bitarr, bit_file, '&');
    putchar('\n');

    //right_shift(bit_file, 8);
    //print_bit(bit_file);
    putchar('\n');
    clear_bit(bit_file, 0);
    clear_bit(bit_file, 2);
    clear_bit(bit_file, 4);
    clear_bit(bit_file, 6);
    print_bit(bit_file);
    putchar('\n');
    inv_all_bit(bit_file);
    print_bit(bit_file);
    putchar('\n');
    for(int i = 0; i < (bit_file -> size + 7) / 8; i++){
        printf("%u ", bit_file -> data[i]);
    }
    del_bit_end(bit_file);
    putchar('\n');
    print_bit(bit_file);
    putchar('\n');
    for(int i = 0; i < (bit_file -> size + 7) / 8; i++){
        printf("%u ", bit_file -> data[i]);
    }
    












   //free_bitmas(bit_file);
    //free_bitmas(bitarr);




}