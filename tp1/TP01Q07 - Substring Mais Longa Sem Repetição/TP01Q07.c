#include <stdio.h>

//Criacao manual de strlen()
int str_len(char str[]){
    int len = 0;
    while(str[len] != '\0') len++;
    return len;
}

//Metodo sliding window
int noRep(char str[]){
    int lastSeen[128];
    for(int i = 0; i < 128; i++) lastSeen[i] = -1; //memset manual

    int n = str_len(str);
    int maxLen = 0;
    int start = 0; //inicio da janela


    //Metodo direto da literatura
    for(int end = 0; end < n; end++){
        unsigned char c = str[end];
        if(lastSeen[c] >= start) start = lastSeen[c] + 1;
        lastSeen[c] = end;
        int currentLen = end - start + 1;
        if(currentLen > maxLen) maxLen = currentLen;
    }
    return maxLen;
}

int main(){
    char in[500];
    while(scanf("%[^\n]", in) >= 1){
        getchar(); //Flushar buffer
        if(in[0] == 'F' && in[1] == 'I' && in[2] == 'M') break;
        printf("%d\n", noRep(in));
    }
    return 0;
}