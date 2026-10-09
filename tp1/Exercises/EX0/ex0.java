//Fila circular
import java.util.Scanner;
class Q {
    int[] arr;
    int f, l;
    Q(){ this(5); }
    Q(int size){
        arr = new int[size+1];
        f = l = 0;
    }
    void insert(int x) throws Exception{
        if((l+1)%arr.length == f) throw new Exception("ARRAY FULL");
        arr[l] = x;
        l = (l+1)%arr.length;
    }
    int remove() throws Exception{
        if(l == f) throw new Exception("ARRAY EMPTY");
        int a = arr[f];
        f = (f+1)%arr.length;
        return a;
    }
    void remEven(int x) throws Exception{
        if(x > arr.length-1) x = arr.length-1;
        for(int i = f, j = 0, m = 0; j < x; i = (i+1)%arr.length, m++){
            if(((arr[i] & 1) == 0 && m < arr.length-1) || (m >= arr.length-1)){
                try {
                    System.out.print(this.remove() + " ");
                    j++;
                } catch(Exception e) {
                    throw new Exception("CANT REMOVE ELEMENTS: " + e);
                }
            } else {
                l = (l+1)%arr.length;
                f = (f+1)%arr.length;
                for(int k = 0; k <= j; k++){
                    int tmp = arr[Math.floorMod(f-k-1, arr.length)];
                    arr[Math.floorMod(f-k-1, arr.length)] = arr[Math.floorMod(f-k-2, arr.length)];
                    arr[Math.floorMod(f-k-2, arr.length)] = tmp;
                }
            }
        }
        System.out.println();
    }
    void print(){ for(int i = f; i != l; i = (i+1)%arr.length) System.out.print(arr[i] + " "); }
}
public class ex0 {
    public static void main(String args[]){
        Scanner sc = new Scanner(System.in); 
        while(sc.hasNext()){
            int arrSize = sc.nextInt(), dropCt = sc.nextInt(), i = 0;
            Q boxQ = new Q(arrSize);
            while(i < arrSize){
                int x = sc.nextInt();
                try {
                    boxQ.insert(x);
                } catch(Exception e) { System.out.println("Error: " + e); }
                i++;
            }
            try {
                System.out.print("DES: ");
                boxQ.remEven(dropCt);
                System.out.print("RESTA: ");
                boxQ.print();
                System.out.println();
            } catch(Exception e) {
                System.out.println("ERROR ENCOUNTERED\n" + e);
            }
            
        }
        sc.close();
    }
}