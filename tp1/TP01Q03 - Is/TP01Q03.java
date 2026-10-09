import java.util.Scanner;

public class TP01Q03 {
    static boolean exists(char ch, String str){ //Funcao para conferir se um char
        boolean res = false;                    //existe numa String
        int i = 0;
        while(!res && i < str.length()){
            if(str.charAt(i) == ch) res = true;
            i++;
        }
        return res;
    }
    static boolean isVow(char ch){ //Funcao para conferir se o char e vogal
        boolean res = false;
        String vows = "AEIOUaeiou";
        if(exists(ch, vows)) res = true;
        return res;
    }
    static boolean isCon(char ch){ //Funcao para conferir se o char e consoante
        boolean res = false;
        String cons = "qwrtypsdfghjklzxcvbnmQWRTYPSDFGHJKLZXCVBNM";
        if(exists(ch, cons)) res = true;
        return res;
    }
    static boolean isInt(char ch){ //Funcao para conferir se o char e inteiro
        boolean res = false;
        String ints = "0123456789";
        if(exists(ch, ints)) res = true;
        return res;
    }
    static boolean vowx1(String str){
        boolean res = true;
        for(int i = 0; i < str.length(); i++) if(!isVow(str.charAt(i))) res = false;
        return res; //Se encontrar nao-vogal return false
    }
    static boolean conx2(String str){
        boolean res = true;
        for(int i = 0; i < str.length(); i++) if(!isCon(str.charAt(i))) res = false;
        return res; //Se encontrar nao-consoante return false
    }
    static boolean intx3(String str){
        boolean res = true;
        for(int i = 0; i < str.length(); i++) if(!isInt(str.charAt(i))) res = false;
        return res; //Se encontrar nao-inteiro return false
    }
    static boolean realx4(String str){
        boolean res = true;
        int decPtCt = 0;
        /*Dentro do for um if confere se o char atual nao e um int, nesse caso
        ele confere se nao e um ponto decimal e que nao a primeira instancia de
        um ponto decimal, incrementando o count de ponto decimal na propria condicao*/
        for(int i = 0; i < str.length(); i++) if(!isInt(str.charAt(i))) if(!((str.charAt(i) == '.' || str.charAt(i) == ',') && decPtCt++ == 0)) res = false;
        return res; //Se encontrar nao-real return false
    }

    public static void main(String[] args){
        Scanner sc = new Scanner(System.in); 
        while(sc.hasNext()){
            String in = sc.nextLine();
            if(!(in.charAt(0) == 'F' && in.charAt(1) == 'I' && in.charAt(2) == 'M')){
                System.out.print((vowx1(in))?"SIM ":"NAO "); //Implementacao
                System.out.print((conx2(in))?"SIM ":"NAO ");
                System.out.print((intx3(in))?"SIM ":"NAO ");
                System.out.println((realx4(in))?"SIM":"NAO");
            }
        }
        sc.close();
    }    
}
