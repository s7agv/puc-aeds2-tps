import java.util.Scanner;

public class TP01Q08 {
    static boolean pwdCheck(String str){
        boolean res = false, spChar = false, upCase = false, loCase = false, num = false;
        boolean isLong = (str.length() >= 8);
        if(isLong){ //Ja confere se tem pelo menos 8 chars, pra tirar peso de comparacoes
            for(int i = 0; i < str.length(); i++){
                char ch = str.charAt(i);
                //Conferindo pela tabela ascii se str e valida
                if(ch >= '0' && ch <= '9') num = true;
                if(((int)ch >= 33 && (int)ch <= 47) || ((int)ch >= 58 && (int)ch <= 64) || ((int)ch >= 91 && (int)ch <= 96) || (int)ch >= 123 && (int)ch <= 126) spChar = true;
                if((int)ch >= 65 && (int)ch <= 90) upCase = true;
                if((int)ch >= 97 && (int)ch <= 122) loCase = true;
            }
        }
        if(spChar && upCase && loCase && num) res = true;
        return res;
    }

    public static void main(String[] args){
        Scanner sc = new Scanner(System.in);
        while(sc.hasNext()){
            String in = sc.nextLine();
            if(!(in.charAt(0) == 'F' && in.charAt(1) == 'I' && in.charAt(2) == 'M')){
                System.out.println((pwdCheck(in))?"SIM":"NAO"); //Implementacao
            }
        }
        sc.close();
    }    
}