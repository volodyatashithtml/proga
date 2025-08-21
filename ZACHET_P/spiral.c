#include <stdio.h>

/*
11 12 13     11 12 13 23 33 32 31 21 22 
21 22 23     
31 32 33



11 12 13 14 15
21 22 23 24 25
31 32 33 34 35 
41 42 43 44 45

11 12 13 14 15       25 35 45      44 43 42 41     31 21    22 23 24     34 33 32  
j+                   i+            j-              i-       j+           i+          j-            


4 3 3 2 2 1 1 

16


растет j 
растет i
падает j
падает i
растет j



*/
void spiral(int n, int m, int matrix[n][m]){
    int top = 0, bottom = n - 1, left = 0, right = m - 1;

    while(left <= bottom && left <= right){
        for(int i = left; i <= right; i++){
            printf("%d ",matrix[top][i]);
        }
        top++;
        //top to bottom
        for(int i = top; i <= bottom; i++){
            printf("%d ",matrix[i][right]);
        }
        right--;
        //right to left

        if(top <= bottom){
            for(int i = right; i >= left; i--){
                printf("%d ",matrix[bottom][i]);
            }
            bottom--;
        }
        if(left <= right){
            for(int i = bottom; i >= top; i--){
                printf("%d ",matrix[i][left]);
            }
            left++;
        }
    }

}




int main(){
    int n = 4, val = 1;
    int matrix[4][4] = {
        {  1,  2,  3,  4},
        { 12, 13, 14, 5},
        { 11, 16, 15, 6},
        { 10, 9, 8,7}
    };
    
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            printf("%d ", matrix[i][j]);
        }
        putchar('\n');
    }
    spiral(n, n, matrix);
}


/*
1 2 3 4
2 1 4 3
3 4 1 2 
4 3 2 1



*/