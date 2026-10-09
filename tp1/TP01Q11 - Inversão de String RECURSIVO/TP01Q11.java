import java.util.Scanner;

public class TP01Q11 {
    //Metodo de inversao
    static String reverse(String str, int i){
        String res;
        if(i == -1) res = ""; //Deconsiderar posicao antes do inicio
        else res = str.charAt(i) + reverse(str, i-1); //Caractere atual + a recursao do restante invertido
        return res;
    }
    //Recursao para ler linhas ate a palavra chave FIM
    static void mainRecur(Scanner sc){
        String in = sc.nextLine();
        if(!(in.charAt(0) == 'F' && in.charAt(1) == 'I' && in.charAt(2) == 'M')){
            System.out.println(reverse(in, in.length()-1));
            mainRecur(sc);
        }
    }
    public static void main(String[] args){
        Scanner sc = new Scanner(System.in);
        mainRecur(sc);
        sc.close();
    }
}