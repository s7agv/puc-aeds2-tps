#include <stdio.h>
int str_len(char str[50]){
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}
void swap(char *a, char *b) {
    char tmp = *a;
    *a = *b;
    *b = tmp;
}
int main(){
    char in[50];
    //Ler linhas ate \n ate palavra chave FIM
    while(scanf("%[^\n]", in) >= 1 && !(in[0] == 'F' && in[1] == 'I' && in[2] == 'M')){
        getchar(); //Flushar buffer
        int n = str_len(in);
        //Swappar primeiro por ultimo caractere e encontrar no meio
        for(int i = 0, j = n-1; i < n/2; i++, j--) swap(&in[i], &in[j]);
        printf("%s\n", in);
    }
}