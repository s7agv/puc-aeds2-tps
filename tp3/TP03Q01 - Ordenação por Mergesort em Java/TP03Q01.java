import java.io.BufferedReader;
import java.io.FileReader;
import java.util.Scanner;
class Data {
    private int ano, mes, dia;
    //Construtores
    Data(){
        this(1970, 01, 01);
    }
    Data(int a, int m, int d){
        this.set(a, m, d);
    }
    //Setters e getters
    public void set(int a, int m, int d){
        this.ano = a;
        this.mes = m;
        this.dia = d;
    }
    public int getAno(){ return this.ano; }
    public int getMes(){ return this.mes; }
    public int getDia(){ return this.dia; }
    //Funcoes
    public static Data parseData(String s) throws Exception{
        Data res = new Data();
        try {
            //Filtros
            if(s.length() != 10) throw new Exception("INVALID DATE LENGTH");
            if(s.charAt(4) != s.charAt(7)) throw new Exception("INVALID DATE SEPARATOR");
            String[] splStr = s.split("" + s.charAt(4));
            int preA = Integer.parseInt(splStr[0]); //ParseInt joga um erro se n/ for int
            int preM = Integer.parseInt(splStr[1]);
            int preD = Integer.parseInt(splStr[2]);
            //Limites entre 999-3000 AD, 1-12 meses, 1-31 dias (nao confere meses com menos de 31 dias)
            if((preA > 999 && preA < 3000) && (preM > 0 && preM < 13) && (preD > 0 && preD < 32)) res.set(preA, preM, preD);
            else throw new Exception("INVALID M/D/Y");
        } catch(Exception e){ throw new Exception("DATE PARSE ERROR:\n" + e); }
        return res;
    }
    public String format(){
        String res = "";
        //Ternarios pra testar se e necessario um digito zero antes do mes e dia
        res += (this.dia > 9)?this.dia + "/":"0" + this.dia + "/";
        res += (this.mes > 9)?this.mes + "/":"0" + this.mes + "/";
        res += this.ano;
        return res;
    }
}
class Veiculo {
    private int id, ano, cilindros;
    private String[] combustivel;
    private String marca, modelo, categoria, transmissao, tracao;
    private double cilindrada, consumoCidade, consumoEstrada, co2;
    private boolean turbo;
    private Data dataRegistro;
    //Construtores
    Veiculo(){
        Data d = new Data();
        String[] c = {"AR"};
        this.set(0, "ACME", "CARRO", 1970, "FICTICIO", c, 10, 3000.00, "MANUAL", "INTEGRAL", 1.1, 1.0, 0.0, true, d);
    }
    Veiculo(int id, String make, String model, int year, String cat, String[] fuel, int cyl, double cc, String trans, String drive, double cMpg, double hMpg, double c, boolean t, Data d){
        this.set(id, make, model, year, cat, fuel, cyl, cc, trans, drive, cMpg, hMpg, c, t, d);
    }
    //Setters e getters
    public void set(int id, String make, String model, int year, String cat, String[] fuel, int cyl, double cc, String trans, String drive, double cMpg, double hMpg, double c, boolean t, Data d){
        this.id = id;
        this.marca = make;
        this.modelo = model;
        this.ano = year;
        this.categoria = cat;
        this.combustivel = fuel;
        this.cilindros = cyl;
        this.cilindrada = cc;
        this.transmissao = trans;
        this.tracao = drive;
        this.consumoCidade = cMpg;
        this.consumoEstrada = hMpg;
        this.co2 = c;
        this.turbo = t;
        this.dataRegistro = d;
    }
    public int getId(){ return this.id; }
    public int getAno(){ return this.ano; }
    public int getCilindros(){ return this.cilindros; }
    public String[] getCombustivel(){ return this.combustivel; }
    public String getMarca(){ return this.marca; }
    public String getModelo(){ return this.modelo; }
    public String getCategoria(){ return this.categoria; }
    public String getTracao(){ return this.tracao; }
    public String getTransmissao(){ return this.transmissao; }
    public double getCilindrada(){ return this.cilindrada; }
    public double getConCid(){ return this.consumoCidade; }
    public double getConEs(){ return this.consumoEstrada; }
    public double getCo2(){ return this.co2; }
    public boolean getTurbo(){ return this.turbo; }
    public Data getData(){ return this.dataRegistro; }
    //Funcoes
    public static Veiculo parseVeiculo(String s) throws Exception{
        Veiculo res = new Veiculo();
        try {
            String[] splStr = s.split(",");
            if(splStr.length < 15) throw new Exception("NOT ENOUGH PARAMS");
            boolean t = (splStr[13].equals("true"))?true:false;
            String[] f = splStr[5].split(";");
            //ParseInt/Double disparam exception se entrada nao estiver formatada corretamente
            res.set(Integer.parseInt(splStr[0]), splStr[1], splStr[2], Integer.parseInt(splStr[3]), splStr[4], f, Integer.parseInt(splStr[6]), Double.parseDouble(splStr[7]), splStr[8], splStr[9], Double.parseDouble(splStr[10]), Double.parseDouble(splStr[11]), Double.parseDouble(splStr[12]), t, Data.parseData(splStr[14]));
        } catch(Exception e){ throw new Exception("VEHICLE PARSE ERROR:\nLine:`" + s + "`\n" + e); }
        return res;
    }
    public String format(){
        String res = "";
        res += "[" + this.id + " ## " + this.marca + " ## " + this.modelo + " ## " + this.ano + " ## " + this.categoria + " ## [";
        for(int i = 0; i < this.combustivel.length; i++) res += (i==0)?this.combustivel[i]:"," + this.combustivel[i];
        res += "] ## " + this.cilindros + " ## " + this.cilindrada + " ## " + this.transmissao + " ## " + this.tracao + " ## " + ((this.consumoCidade*10 == (int)(this.consumoCidade*10))?this.consumoCidade+"0":this.consumoCidade) + " ## " + ((this.consumoEstrada*10 == (int)(this.consumoEstrada*10))?this.consumoEstrada+"0":this.consumoEstrada) + " ## " + this.co2 + " ## " + this.turbo + " ## " + this.dataRegistro.format() + "]";
        return res;
    }
}
class LeitorCsv {
    public static Veiculo[] ler(String fp) throws Exception{
        int lineCt = 0;
        //Counter de linhas de entrada
        try(BufferedReader brCt = new BufferedReader(new FileReader(fp))){
            for(; brCt.readLine() != null; lineCt++);
        } catch (Exception e){ throw new Exception("ERROR COUNTING FILE LINES: " + e); }
        Veiculo[] res = new Veiculo[lineCt-1]; //lineCt-1 para pular a primeira linha de cabecalho
        //Preencher vetor de saida
        try(BufferedReader br = new BufferedReader(new FileReader(fp))){
            br.readLine(); //Pular cabecalho
            for(int i = 0; i < lineCt-1; i++) res[i] = Veiculo.parseVeiculo(br.readLine());
        } catch(Exception e){ throw new Exception("ERROR READING FILE: " + e); }
        return res;
    }
}

public class TP03Q01 {
    static int carCmp(Veiculo x, Veiculo y){ //Comparar veiculo baseado no enunciado
        int res;
        if(x.getConCid() > y.getConCid() || (x.getConCid() == y.getConCid() && x.getCategoria().compareTo(y.getCategoria()) > 0)){
            res = 1;
        } else if(x.getConCid() < y.getConCid() || (x.getConCid() == y.getConCid() && x.getCategoria().compareTo(y.getCategoria()) < 0)){
            res = -1;
        } else {
            res = 0;
        }
        return res;
    }
    static void vSwap(Veiculo[] arr, int i, int j){
        Veiculo t = arr[i];
        arr[i] = arr[j];
        arr[j] = t;
    }

    //Junta os dois arrays
    static void merge(Veiculo arr[], int l, int m, int r){
        int n1 = m - l + 1;
        int n2 = r - m;
        //Arrays temporarios
        Veiculo esq[] = new Veiculo[n1];
        Veiculo dir[] = new Veiculo[n2];
        //Copiar pra arrays tmp
        for(int i = 0; i < n1; ++i) esq[i] = arr[l + i];
        for(int j = 0; j < n2; ++j) dir[j] = arr[m + 1 + j];
        int i = 0, j = 0, k = l;
        while(i < n1 && j < n2) {
            if(carCmp(esq[i], dir[j]) <= 0) {
                arr[k] = esq[i];
                i++;
            } else {
                arr[k] = dir[j];
                j++;
            }
            k++;
        }
        while(i < n1){
            arr[k] = esq[i];
            i++;
            k++;
        }
        while(j < n2) {
            arr[k] = dir[j];
            j++;
            k++;
        }
    }
    static void mergeSort(Veiculo arr[], int l, int r){
        if(l < r){
            //meio
            int m = l+(r-l)/2;
            //Recursivamente ordenar metades
            mergeSort(arr, l, m);
            mergeSort(arr, m + 1, r);
            //Merjar
            merge(arr, l, m, r);
        }
    }
    public static void main(String[] args){
        try {
            int allocLim = 5;
            String fp = "/tmp/veiculos.csv";
            Veiculo[] csv = LeitorCsv.ler(fp);
            Veiculo[] filtered = new Veiculo[allocLim];
            Scanner sc = new Scanner(System.in); 
            int n = 0;
            while(sc.hasNext()){
                String in = sc.nextLine();
                int lineCt = csv.length;
                int parsedIn = Integer.parseInt(in);
                //Percorrer sequencialmente ate encontrar o id correto
                for(int i = 0; i < lineCt; i++){
                    if(csv[i].getId() == parsedIn){
                        filtered[n] = csv[i]; //Preencher array filtrado
                        //Crescer array filtrado dinamicamente por dobra
                        if(n+2>allocLim){
                            allocLim *= 2;
                            Veiculo[] tmp = new Veiculo[allocLim];
                            for(int k = 0; k < allocLim/2; k++) tmp[k] = filtered[k];
                            filtered = tmp;
                        }
                        n++;
                    }
                }
            }
            //Algoritmo merge sort
            mergeSort(filtered, 0, n-1);
            //Printar
            for(int i = 0; i < n; i++) System.out.println(filtered[i].format());
            sc.close();
        } catch(Exception e){ System.err.println("Error:\n" + e); } 
    }
}
