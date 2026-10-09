#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_PATH "/tmp/veiculos.csv"
int lineCt = 500; //Numero de veiculos no CSV (estou assumindo que isso era o n do diagrama)

//Funcoes auxiliares
int str_len(char *s){
    int ct;
    for(ct = 0; s[ct] != '\0'; ct++);
    return ct;
}
void str_cpy(char *d, char *s){
    int i;
    for(i = 0; s[i] != '\0'; i++) d[i] = s[i];
    d[i] = '\0';
}
void lower(char *p, char *res){ //Metodo para alterar uma string para ser toda minuscula usando valor ascii
    while(*p != '\0'){
        if(*p >= 'A' && *p <= 'Z') *res = *p + ('a' - 'A');
        else *res = *p;
        p++;
        res++;
    }
    *res = '\0';
}


typedef struct Data{
    int ano, mes, dia;
} Data;
//Setter
void set(Data *data, int a, int m, int d) {
    data->ano = a;
    data->mes = m;
    data->dia = d;
}
//Funcoes
Data parseData(char *s){
    Data data = {1970, 1, 1}; //Data padrao, usada caso o parse falhe
    int aInt = 0, mInt = 0, dInt = 0;
    //Filtros
    if(str_len(s)+1 != 11){
        printf("STR LENGTH ERROR: %d when should be 11 (%s)", str_len(s), s);
        return data;
    }
    if(s[4] != s[7]){
        printf("SEPARATOR MISMATCH ERROR");
        return data;
    }
    sscanf(s, "%d-%d-%d", &aInt, &mInt, &dInt);
    //Limites entre 1000-2999 AD, 1-12 meses, 1-31 dias (nao confere meses com menos de 31 dias)
    if((aInt > 999 && aInt < 3000) && (mInt > 0 && mInt < 13) && (dInt > 0 && dInt < 32)) set(&data, aInt, mInt, dInt);
    else return data;
    return data;
}
//Formata a data no padrao DD/MM/AAAA
void formatData(Data data, char* buffer){ sprintf(buffer, "%02d/%02d/%04d", data.dia, data.mes, data.ano); }


typedef struct Veiculo{
    int id, ano, cilindros, turbo;
    char marca[32], modelo[32], categoria[32], transmissao[32], tracao[32], combustivel[2][16];
    double cilindrada, consumoCidade, consumoEstrada, co2;
    Data dataRegistro;
} Veiculo;
//Setter
void setVeiculo(Veiculo *v, int id, char make[32], char model[32], int year, char cat[32], char fuel[2][16], int cyl, double cc, char trans[32], char drive[32], double cMpg, double hMpg, double c, int t, Data d){
    v->id = id;
    str_cpy(v->marca, make);
    str_cpy(v->modelo, model);
    v->ano = year;
    str_cpy(v->categoria, cat);
    str_cpy(v->combustivel[0], fuel[0]);
    str_cpy(v->combustivel[1], fuel[1]);
    v->cilindros = cyl;
    v->cilindrada = cc;
    str_cpy(v->transmissao, trans);
    str_cpy(v->tracao, drive);
    v->consumoCidade = cMpg;
    v->consumoEstrada = hMpg;
    v->co2 = c;
    v->turbo = t;
    v->dataRegistro = d;
}
//Funcoes
Veiculo* parseVeiculo(char *s){
    Veiculo *veiculo = (Veiculo*)malloc(sizeof(Veiculo));
    int idP, anoP, cilindrosP;
    char marcaP[32], modeloP[32], categoriaP[32], transmissaoP[32], tracaoP[32], combustivelP[32], dataRegistroP[12], turboP[6];
    double cilindradaP, consumoCidadeP, consumoEstradaP, co2P;
    //Le os campos da linha do CSV e parsa com sscanf
    sscanf(s, "%d,%[^,],%[^,],%d,%[^,],%[^,],%d,%lf,%[^,],%[^,],%lf,%lf,%lf,%[^,],%s", &idP, marcaP, modeloP, &anoP, categoriaP, combustivelP, &cilindrosP, &cilindradaP, transmissaoP, tracaoP, &consumoCidadeP, &consumoEstradaP, &co2P, turboP, dataRegistroP);
    char combustivelF[2][16] = {"", ""};
    //Combustivel pode ter 1 ou 2 valores separados por ;
    sscanf(combustivelP, "%[^;];%s", combustivelF[0], combustivelF[1]);
    setVeiculo(veiculo, idP, marcaP, modeloP, anoP, categoriaP, combustivelF, cilindrosP, cilindradaP, transmissaoP, tracaoP, consumoCidadeP, consumoEstradaP, co2P, (strcmp(turboP, "true"))?0:1, parseData(dataRegistroP));
    return veiculo;
}
void formatVeiculo(Veiculo veiculo, char* buffer){
    char d[12] = {""}, f[32] = {""};
    formatData(veiculo.dataRegistro, d);
    //Ternario pra testar se existe um segundo combustivel antes de formatar a lista
    (veiculo.combustivel[1][0] > 0)?sprintf(f, "%s,%s", veiculo.combustivel[0], veiculo.combustivel[1]):sprintf(f, "%s", veiculo.combustivel[0]);
    sprintf(buffer, "[%05d ## %s ## %s ## %04d ## %s ## [%s] ## %d ## %.1lf ## %s ## %s ## %.2lf ## %.2lf ## %.1lf ## %s ## %s]", veiculo.id, veiculo.marca, veiculo.modelo, veiculo.ano, veiculo.categoria, f, veiculo.cilindros, veiculo.cilindrada, veiculo.transmissao, veiculo.tracao, veiculo.consumoCidade, veiculo.consumoEstrada, veiculo.co2, (veiculo.turbo)?"true":"false", d);
}
void vSwap(Veiculo *a, Veiculo *b) {
    Veiculo tmp = *a;
    *a = *b;
    *b = tmp;
}


//Le o CSV e printa um ponteiro/vetor de veiculos
Veiculo* lerCsv(char fp[], int *n){
    Veiculo *res = malloc((*n)*sizeof(Veiculo));
    FILE *CSV = fopen(fp, "r");
    char line[256];
    //Pular linha de cabecalho
    while(fgetc(CSV) != '\n');
    int i = 0;
    //Preencher vetor de saida
    while(fscanf(CSV, "%[^\n]%*c", line) == 1){
        Veiculo *l = parseVeiculo(line);
        res[i] = *l;
        free(l);
        i++;
    }
    fclose(CSV);
    return res;
}

//Struct fila circular
typedef struct Circ{
    Veiculo vet[6];
    int p, u;
} Circ;
//Metodos seguindo padrao slides, mas adaptado para mudar o struct c, e manipular Veiculo em vez de int
void start(Circ *c){ c->p = c->u = 0; }

Veiculo remover(Circ *c){
    Veiculo res;
    if(c->p == c->u) return res;
    res = c->vet[c->p];
    c->p = (c->p + 1)%6;
    printf("(R)%s %s\n", res.marca, res.modelo); //Printa ja a funcao pra economizar dor de cabeca
    return res;
}

void inserir(Circ *c, Veiculo x){
    if(((c->u + 1)%6) == c->p) remover(c); //Remove um elemento quando estiver cheia
    c->vet[c->u] = x;
    c->u = (c->u + 1)%6;
}

void mostrar(Circ *c){
    int i = c->p;
    while(i != c->u){
        char *out = (char*)malloc(256*sizeof(char));
        formatVeiculo(c->vet[i], out);
        printf("%s\n", out);
        i = ((i + 1)%6);
        free(out);
    }
}

int main(){
    Veiculo *vBuff = lerCsv(FILE_PATH, &lineCt);
    Circ vFiltered; start(&vFiltered);
    int in;
    while((scanf("%d", &in) == 1) && in != -1) //Ingerir IDs
        for(int i = 0; i < lineCt; i++) if(vBuff[i].id == in) inserir(&vFiltered, vBuff[i]); //Preencher fila circular com IDs selecionados
    int n;
    scanf("%d", &n); //Numero de iteracoes
    getchar(); //Flushar \n
    for(int i = 0; i < n; i++){
        char command;
        int id;
        //Executar comandos
        if(scanf(" %c", &command) == 1 && command == 'R') remover(&vFiltered);
        else if(command == 'I'){
            scanf("%d", &id);
            for(int k = 0; k < lineCt; k++) if(vBuff[k].id == id) inserir(&vFiltered, vBuff[k]);
        }
    }
    mostrar(&vFiltered); //Printar resultado
    free(vBuff);
}