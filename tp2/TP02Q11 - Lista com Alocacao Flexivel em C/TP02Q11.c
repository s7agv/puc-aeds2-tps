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


//Struct celula igual slides
typedef struct Celula {
    Veiculo e;
    struct Celula *prox;
} Celula;

//Struct da lista p/ guardar p e u (nao quero lidar com Celula**)
typedef struct Lista {
    Celula *p, *u;
} Lista;

int size(Lista *l){
    Celula *i = l->p->prox;
    int ct = 0;
    while (i != NULL) {
        ct++;
        i = i->prox;
    }
    return ct;
}

Celula *novaCelula(Veiculo e) {
    Celula *nova = (Celula*)malloc(sizeof(Celula));
    nova->e = e;
    nova->prox = NULL;
    return nova;
}

void start(Lista *l) {
    Veiculo n = {0};
    l->p = novaCelula(n);
    l->u = l->p;
}

void inserirInicio(Lista *l, Veiculo x) {
    Celula *tmp = novaCelula(x);
    tmp->prox = l->p->prox;
    l->p->prox = tmp;
    if (l->p == l->u) {
        l->u = tmp;
    }
    tmp = NULL;
}

void inserirFim(Lista *l, Veiculo x) {
    l->u->prox = novaCelula(x);
    l->u = l->u->prox;
}

void inserir(Lista *l, Veiculo x, int pos) {
    int tamanho = size(l);
    if (pos < 0 || pos > tamanho) {
        return; //Posicao invalida, nao insere nada
    } else if (pos == 0) {
        inserirInicio(l, x);
    } else if (pos == tamanho) {
        inserirFim(l, x);
    } else {
        Celula *i = l->p;
        for (int j = 0; j < pos; j++, i = i->prox);
        Celula *tmp = novaCelula(x);
        tmp->prox = i->prox;
        i->prox = tmp;
        tmp = i = NULL;
    }
}

Veiculo removerInicio(Lista *l) {
    Veiculo e = {0}; //Resultado vazio, devolvido se a lista estiver vazia
    if (l->p == l->u)
        return e;
    Celula *tmp = l->p;
    l->p = l->p->prox;
    e = l->p->e;
    tmp->prox = NULL;
    free(tmp); tmp = NULL;
    return e;
}

Veiculo removerFim(Lista *l) {
    Veiculo e = {0}; //Resultado vazio
    if (l->p == l->u)
        return e;
    Celula *i;
    for (i = l->p; i->prox != l->u; i = i->prox);
    e = l->u->e;
    l->u = i; free(l->u->prox);
    i = l->u->prox = NULL;
    return e;
}

Veiculo remover(Lista *l, int pos) {
    Veiculo e = {0}; //Resultado vazio
    int tamanho = size(l);
    if (l->p == l->u) {
        return e;
    } else if (pos < 0 || pos >= tamanho) {
        return e;
    } else if (pos == 0) {
        e = removerInicio(l);
    } else if (pos == tamanho - 1) {
        e = removerFim(l);
    } else {
        Celula *i = l->p;
        for (int j = 0; j < pos; j++, i = i->prox);
        Celula *tmp = i->prox;
        e = tmp->e;
        i->prox = tmp->prox;
        tmp->prox = NULL;
        free(tmp);
        i = tmp = NULL;
    }
    return e;
}

void mostrar(Lista *l){
    Celula *i = l->p->prox;
    while(i != NULL){
        char *out = (char*)malloc(256*sizeof(char));
        formatVeiculo(i->e, out);
        printf("%s\n", out);
        i = i->prox;
        free(out);
    }
}

int main(){
    Veiculo *vBuff = lerCsv(FILE_PATH, &lineCt);
    Lista vFiltered; start(&vFiltered);
    int in;
    while((scanf("%d", &in) == 1) && in != -1) //Ingerir IDs
        for(int i = 0; i < lineCt; i++) if(vBuff[i].id == in) inserirFim(&vFiltered, vBuff[i]); //Preencher lista com IDs selecionados
    int n;
    scanf("%d", &n); //Numero de iteracoes
    getchar(); //Flushar \n
    for(int i = 0; i < n; i++){
        char command[3];
        scanf("%2s", command);
        switch(command[0]){
            case 'I': //Percorre e acha o Veiculo com o ID mencionado e adiciona no inicio
                switch(command[1]){
                    case 'I':
                        int eIId;
                        scanf("%d", &eIId);
                        for(int k = 0; k < lineCt; k++) if(vBuff[k].id == eIId) inserirInicio(&vFiltered, vBuff[k]);
                        break;
                    case '*':
                        int eAId, ePos;
                        scanf("%d %d", &ePos, &eAId);
                        for(int k = 0; k < lineCt; k++) if(vBuff[k].id == eAId) inserir(&vFiltered, vBuff[k], ePos);
                        break;
                    case 'F':
                        int eFId;
                        scanf("%d", &eFId);
                        for(int k = 0; k < lineCt; k++) if(vBuff[k].id == eFId) inserirFim(&vFiltered, vBuff[k]);
                        break;
                }
                break;
            case 'R': //Percorre e acha o Veiculo com o ID mencionado e adiciona na pos especificada
                switch(command[1]){
                    case 'I':
                        Veiculo rmI = removerInicio(&vFiltered);
                        printf("(R)%s %s\n", rmI.marca, rmI.modelo);
                        break;
                    case '*':
                        int ePos;
                        scanf("%d", &ePos);
                        Veiculo rmA = remover(&vFiltered, ePos);
                        printf("(R)%s %s\n", rmA.marca, rmA.modelo);
                        break;
                    case 'F':
                        Veiculo rmF = removerFim(&vFiltered);
                        printf("(R)%s %s\n", rmF.marca, rmF.modelo);
                        break;
                }
                break;
        }
    }
    mostrar(&vFiltered); //Printar resultado
    free(vBuff);
}