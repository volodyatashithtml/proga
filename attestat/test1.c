#include <stdio.h>
#include <stdlib.h>
double isRealNumber(char* str){
    double result = 0.0;
    int dot = 0;
    double fractionalPart = 0.1;
    int i = 0;
    while (str[i]!= '\0') {
        if ((str[i]>='0' && str[i]<='9') || str[i] == '.'){
            if (str[i] == '.') {
                if (dot >= 1) {
                    result = 0;
                    break;
                }
                dot = 1;
            }else{
                if (dot){
                    result += (str[i] - '0') * fractionalPart;
                    fractionalPart *= 0.1;
                } else {
                    result = result * 10.0 + (str[i] - '0');
                }
            }
            i++;
        }else{
            printf("This isn`t a real Number");
            return 0;
        }
    }
    return result;
}
char* scanWord(int *flag){
        int j = 0, k = 8; 
        char c;
        char* word = malloc(k * sizeof(char)); 
        if (word == NULL) { 
            printf("Error with malloc"); 
            free(word); 
            return NULL; 
        } 
 
        while (1) { 
            if (j == k - 1) { 
                k += 8;
                word = realloc(word, k * sizeof(char)); 
                if (word == NULL) { 
                    printf("Error with realloc"); 
                    free(word);
                    return NULL; 
                } 
            } 
            c = getchar(); 
            if (c == ' ') { 
                break; 
            }
            if (c == '\n') { 
                if (flag != NULL) {
                *flag = 1;
                }
                break; 
            }
            word[j++] = c; 
        } 
        word[j] = '\0'; 
    return word;
}

int main() {
    char* str = scanWord(NULL);
    double result = isRealNumber(str);
    printf("\n%f",result);
}