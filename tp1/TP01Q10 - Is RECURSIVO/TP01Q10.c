#include <stdio.h>

//Criacao manual de strlen()
int str_len(char str[]){
    int len = 0;
    while(str[len] != '\0') len++;
    return len;
}
//Funcoes booleanas pra conferir vogal, consoante, inteiro
int isVow(char ch){
    int res = 0;
    if(ch=='a'||ch=='e'||ch=='i'||ch=='o'||ch=='u'||ch=='A'||ch=='E'||ch=='I'||ch=='O'||ch=='U') res = 1;
    return res;
}
int isCon(char ch){
    int res = 0;
    int isLetter = 0;
    if((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) isLetter = 1; //Estabelecer se e uma letra
    if(isLetter == 1 && isVow(ch) == 0) res = 1; //Se e letra e nao e vogal, e consoante
    return res;
}
int isInt(char ch){
    int res = 0;
    if(ch >= '0' && ch <= '9') res = 1;
    return res;
}

int vowx1(char str[], int i){
    if(isVow(str[i]) == 0) return 0;
    if(i == str_len(str)-1) return 1; //retornar 1 se conseguir chegar no final
    return vowx1(str, i+1);
}
int conx2(char str[], int i){
    if(isCon(str[i]) == 0) return 0;
    if(i == str_len(str)-1) return 1;
    return conx2(str, i+1);
}
int intx3(char str[], int i){
    if(isInt(str[i]) == 0) return 0;
    if(i == str_len(str)-1) return 1;
    return intx3(str, i+1);
}
int realx4(char str[], int i){
    int rest; //Usado pra conferir o numero de pontos decimais
    if(i == str_len(str)-1){
        rest = 0;
    } else {
        rest = realx4(str, i+1);
    }

    if(rest == -1) return -1;
    if(isInt(str[i])) return rest;
    if((str[i] == '.' || str[i] == ',') && rest == 0) return 1; //primeiro separador encontrado
    return -1;
}
void mainRecur(){
    char in[500];
    if((scanf("%[^\n]", in) < 1) || (in[0] == 'F' && in[1] == 'I' && in[2] == 'M')) return;
    getchar(); //Flushar buffer
    //Implementacao de funcoes
    printf("%s", (vowx1(in, 0))?"SIM ":"NAO ");
    printf("%s", (conx2(in, 0))?"SIM ":"NAO ");
    printf("%s", (intx3(in, 0))?"SIM ":"NAO ");
    printf("%s\n", (realx4(in, 0) != -1)?"SIM":"NAO");
    return mainRecur();
}
int main(){
    mainRecur();
}
/*
int main(){
    char in[500];
    while(scanf("%[^\n]", in) >= 1 && !(in[0] == 'F' && in[1] == 'I' && in[2] == 'M')){
        getchar(); //Flushar buffer
        //Implementacao de funcoes
        printf("%s", (vowx1(in, 0))?"SIM ":"NAO ");
        printf("%s", (conx2(in, 0))?"SIM ":"NAO ");
        printf("%s", (intx3(in, 0))?"SIM ":"NAO ");
        printf("%s\n", (realx4(in, 0))?"SIM":"NAO");
        decPtCt = 0;
    }
}
*/