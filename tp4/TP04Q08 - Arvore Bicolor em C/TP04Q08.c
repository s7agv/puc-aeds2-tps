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
    int i = 0;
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

//Struct no igual slides, com cor (1 = vermelho, 0 = preto)
typedef struct No {
    Veiculo e;
    int cor;
    struct No *esq, *dir;
} No;

No *raiz = NULL;

No *novoNo(Veiculo e, int cor){
    No *novo = (No*)malloc(sizeof(No));
    novo->e = e;
    novo->cor = cor;
    novo->esq = novo->dir = NULL;
    return novo;
}

No *rotDir(No *no){
    No *esq = no->esq;
    no->esq = esq->dir;
    esq->dir = no;
    return esq;
}
No *rotEsq(No *no){
    No *dir = no->dir;
    no->dir = dir->esq;
    dir->esq = no;
    return dir;
}

void balancear(No *bisavo, No *avo, No *pai, No *i){
    if(pai->cor){ //Pai e filho vermelhos: rotacionar o avo
        if(strcmp(pai->e.modelo, avo->e.modelo) > 0){
            if(strcmp(i->e.modelo, pai->e.modelo) < 0) avo->dir = rotDir(avo->dir);
            avo = rotEsq(avo);
        } else {
            if(strcmp(i->e.modelo, pai->e.modelo) > 0) avo->esq = rotEsq(avo->esq);
            avo = rotDir(avo);
        }
        if(bisavo == NULL) raiz = avo;
        else if(strcmp(avo->e.modelo, bisavo->e.modelo) < 0) bisavo->esq = avo;
        else bisavo->dir = avo;
        avo->cor = 0;
        avo->esq->cor = avo->dir->cor = 1;
    }
}

void inserirRec(Veiculo x, No *bisavo, No *avo, No *pai, No *i){
    if(i == NULL){
        if(strcmp(x.modelo, pai->e.modelo) < 0) i = pai->esq = novoNo(x, 1);
        else i = pai->dir = novoNo(x, 1);
        if(pai->cor) balancear(bisavo, avo, pai, i);
    } else {
        //Achou um 4-no: fragmentar e reequilibrar
        if(i->esq != NULL && i->dir != NULL && i->esq->cor && i->dir->cor){
            i->cor = 1;
            i->esq->cor = i->dir->cor = 0;
            if(i == raiz) i->cor = 0;
            else if(pai->cor) balancear(bisavo, avo, pai, i);
        }
        if(strcmp(x.modelo, i->e.modelo) < 0) inserirRec(x, avo, pai, i, i->esq);
        else if(strcmp(x.modelo, i->e.modelo) > 0) inserirRec(x, avo, pai, i, i->dir); //Chave repetida nao e inserida
    }
}

void inserir(Veiculo x){
    if(raiz == NULL) raiz = novoNo(x, 0);
    else if(raiz->esq == NULL && raiz->dir == NULL){
        if(strcmp(x.modelo, raiz->e.modelo) < 0) raiz->esq = novoNo(x, 1);
        else if(strcmp(x.modelo, raiz->e.modelo) > 0) raiz->dir = novoNo(x, 1);
    } else if(raiz->esq == NULL){ //Raiz e dir
        if(strcmp(x.modelo, raiz->e.modelo) < 0) raiz->esq = novoNo(x, 0);
        else if(strcmp(x.modelo, raiz->e.modelo) > 0 && strcmp(x.modelo, raiz->dir->e.modelo) < 0){
            raiz->esq = novoNo(raiz->e, 0);
            raiz->e = x;
        } else if(strcmp(x.modelo, raiz->dir->e.modelo) > 0){
            raiz->esq = novoNo(raiz->e, 0);
            raiz->e = raiz->dir->e;
            raiz->dir->e = x;
        }
        if(raiz->esq != NULL) raiz->esq->cor = raiz->dir->cor = 0;
    } else if(raiz->dir == NULL){ //Raiz e esq
        if(strcmp(x.modelo, raiz->e.modelo) > 0) raiz->dir = novoNo(x, 0);
        else if(strcmp(x.modelo, raiz->e.modelo) < 0 && strcmp(x.modelo, raiz->esq->e.modelo) > 0){
            raiz->dir = novoNo(raiz->e, 0);
            raiz->e = x;
        } else if(strcmp(x.modelo, raiz->esq->e.modelo) < 0){
            raiz->dir = novoNo(raiz->e, 0);
            raiz->e = raiz->esq->e;
            raiz->esq->e = x;
        }
        if(raiz->dir != NULL) raiz->esq->cor = raiz->dir->cor = 0;
    } else inserirRec(x, NULL, NULL, NULL, raiz);
    raiz->cor = 0;
}

int pesquisar(No *i, char *x){
    int res;
    if(i == NULL) res = 0;
    else if(strcmp(x, i->e.modelo) == 0) res = 1;
    else if(strcmp(x, i->e.modelo) < 0){
        printf("esq ");
        res = pesquisar(i->esq, x);
    } else {
        printf("dir ");
        res = pesquisar(i->dir, x);
    }
    return res;
}

void caminharCentral(No *i){
    if(i != NULL){
        caminharCentral(i->esq);
        char out[256];
        formatVeiculo(i->e, out);
        printf("%s\n", out);
        caminharCentral(i->dir);
    }
}

//Free da arvore
void freeArvore(No *i){
    if(i != NULL){
        freeArvore(i->esq);
        freeArvore(i->dir);
        free(i);
    }
}

int main(){
    Veiculo *vBuff = lerCsv(FILE_PATH, &lineCt);
    int in;
    while((scanf("%d", &in) == 1) && in != -1) //Ingerir IDs
        for(int i = 0; i < lineCt; i++) if(vBuff[i].id == in) inserir(vBuff[i]);
    char line[64];
    while(scanf(" %[^\n]", line) == 1 && strcmp(line, "FIM") != 0){
        printf("raiz ");
        printf("%s\n", (pesquisar(raiz, line))?"SIM":"NAO");
    }
    caminharCentral(raiz); //Printar resultado
    freeArvore(raiz);
    free(vBuff);
}
