#include <stdio.h>

int main(){
    char c;
    int count = 0, count1 = 0;
    while(1){
        char first = getchar(), end;
        c = first;
        while(1){
            if (c == ' ' || c == '.'){
                break;
            }
            end = c;
            c = getchar();
        }
        if (first == end){
            count++;
        } else if (first != end){
            count1++;
        }
        if (c == '.'){
            break;
        }

    }
    if (count1 == 0){
        printf("KAIIIF");
    } else {
        printf("NOO, NORM %d, NE NORM %d", count, count1);
    }
    return 0;
}