#include <stdio.h>

// домашка про слова

int main(){
    int count = 0, count2 = 0;
    char c;
    while(1){
        char start = getchar(), end;
        c = start;
        while(1){
            if (c == ' ' || c == '.'){
                break;
            }
            end = c;
            c = getchar();
        }
        if (start == end){
            count++;
        } else if (start != end) {
            count2++;
        }
        if (c == '.'){
            break;
        }
    }
    if (count2 == 0){
        printf("YEEES SIIIR\n");

    } else {
        printf("NO blyat, YEs slova %d, No slova %d\n", count, count2);
    }
}