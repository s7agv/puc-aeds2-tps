import java.util.*;

class Node {
    int val;
    Node left, right;
    public Node(int v){ this.val = v; }
}

class BST {
    Node root;
    private void preTravHelper(Node root){
        if(root != null){
            System.out.print(root.val + " ");
            preTravHelper(root.left);
            preTravHelper(root.right);
        }
    }
    private void postTravHelper(Node root){
        if(root != null){
            postTravHelper(root.left);
            postTravHelper(root.right);
            System.out.print(root.val + " ");
        }
    }
    private void ordTravHelper(Node root){
        if(root != null){
            ordTravHelper(root.left);
            System.out.print(root.val + " ");
            ordTravHelper(root.right);
        }
    }
    public void preTrav(){
        if(root != null){
            preTravHelper(root);
            System.out.println();
        } else System.out.println("V");
    }
    public void postTrav(){
        if(root != null){
            postTravHelper(root);
            System.out.println();
        } else System.out.println("V");
    }
    public void ordTrav(){
        if(root != null){
            ordTravHelper(root);
            System.out.println();
        } else System.out.println("V");
    }
    public void insert(int v){
        Node node = new Node(v);
        root = insertHelper(root, node);
    }
    private Node insertHelper(Node root, Node node){
        int nVal = node.val;
        if(root == null){
            root = node;
            return root;
        }
        else if(nVal < root.val) root.left = insertHelper(root.left, node);
        else root.right = insertHelper(root.right, node);
        return root;
    }
    public boolean search(int v){ return searchHelper(root, v); }
    private boolean searchHelper(Node root, int v){
        if(root != null) System.out.print(root.val + " ");
        return (root == null)?false:(root.val == v)?true:(v < root.val)?searchHelper(root.left, v):searchHelper(root.right, v);
    }
    int max = 0;
    private int heightCtHelper(Node root, int ct){
        if(root != null){
            heightCtHelper(root.left, ct+1);
            heightCtHelper(root.right, ct+1);
            if(ct > max){
                max = ct;
            }
            //System.out.println(root.val + " / " + ct);
            //return max;
        }
        return max;
    }
    public void heightCt(){
        if(root != null){
            int height = heightCtHelper(root, 0);
            System.out.println("Height: " + height);
        } else System.out.println("V");
    }
}

public class BSTEx {
    public static void main(String[] args){
        BST bst = new BST();
        Scanner sc = new Scanner(System.in);
        while(sc.hasNext()){
            String in = sc.nextLine();
            String[] splin = in.split(" ");
            switch(splin[0]){
                case "EM":
                    bst.ordTrav();
                    break;
                case "PRE":
                    bst.preTrav();
                    break;
                case "POS":
                    bst.postTrav();
                    break;
                case "I":
                    bst.insert(Integer.parseInt(splin[1]));
                    break;
                case "P":
                    System.out.println((bst.search(Integer.parseInt(splin[1])))?"S":"N");
                    break;
                case "H":
                    bst.heightCt();
                    break;
            }
        }
        sc.close();
    }
}