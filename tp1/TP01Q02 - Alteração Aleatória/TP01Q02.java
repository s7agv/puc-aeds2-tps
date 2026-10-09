import java.util.Random;
import java.util.Scanner;

public class TP01Q02 {

    //charSwap recebe o objeto random para manter o fator aleatorio
    static String charSwap(String str, Random gen){
        char rand0 = (char)('a' + (Math.abs(gen.nextInt()) % 26));
        char rand1 = (char)('a' + (Math.abs(gen.nextInt()) % 26));
        String out = "";
        for(int i = 0; i < str.length(); i++){
            if(str.charAt(i) == rand0){
                out += rand1;
            } else {
                out += str.charAt(i);
            }
        }
        return out;
    }
    

    public static void main(String[] args){
        Scanner sc = new Scanner(System.in);
        Random gen = new Random();
        gen.setSeed(4);
        while(sc.hasNext()){
            String in = sc.nextLine();
            if(in.length() < 3){
                System.out.println(charSwap(in, gen)); //charSwap e chamada uma vez por linha, levando em conta a palavra chave
            } else if(!(in.charAt(0) == 'F' && in.charAt(1) == 'I' && in.charAt(2) == 'M')){
                System.out.println(charSwap(in, gen));
            }
        }
        sc.close();
    }
}