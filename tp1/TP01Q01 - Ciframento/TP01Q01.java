import java.util.Scanner;

public class TP01Q01 {
    static String cypher(String str){   //Metodo para processar uma
        String res = "";                //string e retornar ela cifrada
        for(int i = 0; i < str.length(); i++){
            int ch = (int)(str.charAt(i))+3; //Conversao p/ int com valor
            res += (char)ch;                 //ASCII, adicionando 3
        }
        return res;
    }

    public static void main(String[] args){
        Scanner sc = new Scanner(System.in); 
        while(sc.hasNext()){
            String in = sc.nextLine();
            if(!(in.charAt(0) == 'F' && in.charAt(1) == 'I' && in.charAt(2) == 'M')){
                String out = cypher(in); //Percorrer input ate palavra chave
                System.out.println(out);
            }
        }
        sc.close();
    }    
}
