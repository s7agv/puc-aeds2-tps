#include <stdio.h>
#include <stdlib.h>
int main(){
    int n;
    while(scanf("%d", &n) == 1 && (n != -1 || n != EOF)){
        int *arr = (int*)malloc(sizeof(int)*n*2);
        int i = 0, k = n;
        while(k--){
            scanf("%d %d", &arr[i], &arr[i+1]);
            i += 2;
        }
        int min = arr[(n*2)-1], max = arr[(n*2)-1];
        i = n*2;
        while(i--){
            if(arr[i] > max) max = arr[i];
            if(arr[i] < min) min = arr[i];
        }
        int ogN = n*2;
        n = (max-min)+1;
        char *arr2 = (char*)calloc(n, sizeof(char));
        i = 0;
        while(i < ogN){
            char ch = (i%2 == 0)?'{':'}';
            arr2[arr[i]-min] = ((arr2[arr[i]-min] == '}' && ch == '{')||(arr2[arr[i]-min] == '{' && ch == '}'))?0:ch;
            i++;
        }
        arr = (int*)calloc(ogN, sizeof(int));
        int open = -1, close = -1, braceCt = 0, j = 0, f = 0;
        i = 0;
        while(i < n){
            if(arr2[i] == '{'){
                if(braceCt == 0) open = i;
                braceCt++;
            }
            if(arr2[i] == '}'){
                braceCt--;
                if(braceCt <= 0){
                    arr[j] = open+1;
                    arr[j+1] = i+1;
                    j += 2;
                }
            }
            i++;
        }
        arr[j] = -1;
        while(arr[f] >= 0){
            printf("[%d, %d] ", arr[f], arr[f+1]);
            f += 2;
        }
        printf("\n");
        free(arr);
        free(arr2);
    }
}