#include <stdio.h>
int str_len(char str[]){ //Criacao manual de strlen()
    int len = 0;
    while(str[len] != '\0') len++;
    return len;
}
void lower(char *p){ //Metodo para alterar uma string para ser toda minuscula usando valor ascii
    while(*p != '\0'){
        if(*p >= 'A' && *p <= 'Z') *p = *p + ('a' - 'A');
        p++;
    }
}
int isAnagram(char str0[], char str1[]){
    char ascii[128] = {0};
    int n0 = str_len(str0), n1 = str_len(str1);
    if(n0 != n1) return 0; //retornar falso se tamanho for diferente
    for(int i = 0; i < n0; i++) ascii[(int)str0[i]]++; //contar quais caracteres estao presente e adicionar no vetor de frequencia ascii[]
    for(int i = 0; i < n0; i++) if(ascii[(int)str1[i]] < 1) return 0; //averiguar diferencas
    return 1;
}
int main(){
    char in1[20], in2[20];
    //Ler linhas ate palavra chave FIM
    while(scanf("%s %s", in1, in2) >= 1 && !(in1[0] == 'F' && in1[1] == 'I' && in1[2] == 'M')){
        getchar(); //Flushar buffer
        lower(in1);
        lower(in2);
        printf("%s\n", (isAnagram(in1, in2) == 1)?"SIM":"NAO");
    }
}