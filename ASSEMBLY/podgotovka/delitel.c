#include <stdio.h>

int main(){
    int num = 33, dva_v_step = 2, cnt = 0; 
    while(dva_v_step < num){
        dva_v_step *= 2;
        cnt++;
    }
    printf("%d\n", cnt);

}


void sort_list(node **head_ref) {
    if (!head_ref || !(*head_ref)) return;

    int swapped = 1;

    while (swapped) {
        swapped = 0;
        node **ptr = head_ref;

        while ((*ptr) && (*ptr)->next) {
            node *a = *ptr;
            node *b = a->next;

            if (a->size_word > b->size_word) {
                // Меняем a и b местами
                a->next = b->next;
                b->next = a;
                *ptr = b;

                swapped = 1;
            }

            ptr = &((*ptr)->next);
        }
    }
}