#include <stdio.h>

int main(){
    int n; 
    scanf("%d", &n);
    int pred, this, next, count = 0;
    scanf("%d %d", &pred, &this);
    for(int i = 3; i <= n; i++){
        scanf("%d", &next);
        if(this > next & this > pred){
            count++;
        }
        pred = this;
        this = next;
    }
    printf("%d\n", count);
    return 0;
}