import java.util.Scanner;

public class TP01Q12 {
    //Metodo de adicao
    static int sum(int n){
        int res;
        if(n == 0) res = 0; //Deconsiderar 0
        else res = (n%10) + sum(n/10); //Ultimo digito + a recursao do numero dividido por 10
        return res;
    }
    //Recursao para ler linhas
    static void mainRecur(Scanner sc){
        if(sc.hasNextInt()){
            int in = sc.nextInt();
            System.out.println(sum(in));
            mainRecur(sc);
        }
    }
    public static void main(String[] args){
        Scanner sc = new Scanner(System.in);
        mainRecur(sc);
        sc.close();
    }
}