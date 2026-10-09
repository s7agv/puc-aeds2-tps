#include <stdio.h>
int main(){
    int in;
    //Ler linhas ate EOF
    while((scanf("%d", &in) >= 1)){
        int sum = 0;
        while(in > 0){
            sum += in%10; //Somar o valor do ultimo algarismo
            in = in/10; //dividir com int math por 10 para ir pra proximo algarismo
        }
        printf("%d\n", sum);
    }
}