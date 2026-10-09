#include <stdio.h>

//Criacao manual de strlen()
int str_len(char str[]){
    int len = 0;
    while(str[len] != '\0') len++;
    return len;
}
//Metodo para processar uma string e retornar ela cifrada
int cypher(char *str, int i){
    if(i == str_len(str)) return 1;
    int ch = (int)(str[i])+3; //Conversao p/ int com valor ASCII, adicionando 3
    str[i] = (char)ch;
    return cypher(str, i+1);
}


void mainRecur(){
    char in[500];
    if((scanf("%[^\n]", in) < 1) || (in[0] == 'F' && in[1] == 'I' && in[2] == 'M')) return;
    getchar(); //Flushar buffer
    //Implementacao de funcoes
    cypher(in, 0);
    printf("%s\n", in);
    return mainRecur();
}
int main(){
    mainRecur();
}
