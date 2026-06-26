#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_HASH 10

/* ==========================
   ESTRUTURA DOS CÔMODOS
   ========================== */
typedef struct Sala {
    char nome[50];
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

/* ==========================
   BST DE PISTAS
   ========================== */
typedef struct PistaNode {
    char pista[100];
    struct PistaNode *esq;
    struct PistaNode *dir;
} PistaNode;

/* ==========================
   TABELA HASH
   ========================== */
typedef struct HashNode {
    char pista[100];
    char suspeito[50];
    struct HashNode *prox;
} HashNode;

HashNode *tabelaHash[TAM_HASH];

/* ==========================
   criarSala()
   Cria dinamicamente um cômodo
   ========================== */
Sala* criarSala(char nome[]) {
    Sala *nova = (Sala*) malloc(sizeof(Sala));

    strcpy(nova->nome, nome);
    nova->esquerda = NULL;
    nova->direita = NULL;

    return nova;
}

/* ==========================
   Função Hash
   ========================== */
int funcaoHash(char chave[]) {
    int soma = 0;

    for(int i = 0; chave[i] != '\0'; i++)
        soma += chave[i];

    return soma % TAM_HASH;
}

/* ==========================
   inserirNaHash()
   Associa pista -> suspeito
   ========================== */
void inserirNaHash(char pista[], char suspeito[]) {

    int indice = funcaoHash(pista);

    HashNode *novo =
        (HashNode*) malloc(sizeof(HashNode));

    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);

    novo->prox = tabelaHash[indice];
    tabelaHash[indice] = novo;
}

/* ==========================
   encontrarSuspeito()
   Consulta o suspeito
   associado à pista
   ========================== */
char* encontrarSuspeito(char pista[]) {

    int indice = funcaoHash(pista);

    HashNode *aux = tabelaHash[indice];

    while(aux != NULL) {

        if(strcmp(aux->pista, pista) == 0)
            return aux->suspeito;

        aux = aux->prox;
    }

    return NULL;
}

/* ==========================
   Cria nó da BST
   ========================== */
PistaNode* criarPistaNode(char pista[]) {

    PistaNode *novo =
        (PistaNode*) malloc(sizeof(PistaNode));

    strcpy(novo->pista, pista);

    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

/* ==========================
   inserirPista()
   Insere pista na BST
   ========================== */
PistaNode* inserirPista(PistaNode *raiz,
                        char pista[]) {

    if(raiz == NULL)
        return criarPistaNode(pista);

    if(strcmp(pista, raiz->pista) < 0)
        raiz->esq =
            inserirPista(raiz->esq, pista);

    else if(strcmp(pista, raiz->pista) > 0)
        raiz->dir =
            inserirPista(raiz->dir, pista);

    return raiz;
}

/* ==========================
   Exibe BST em ordem
   ========================== */
void exibirPistas(PistaNode *raiz) {

    if(raiz != NULL) {

        exibirPistas(raiz->esq);

        printf("- %s\n", raiz->pista);

        exibirPistas(raiz->dir);
    }
}

/* ==========================
   Regras das pistas
   ========================== */
char* obterPista(char sala[]) {

    if(strcmp(sala,"Hall de Entrada")==0)
        return "Pegadas de barro";

    if(strcmp(sala,"Biblioteca")==0)
        return "Livro roubado";

    if(strcmp(sala,"Escritorio")==0)
        return "Carta assinada";

    if(strcmp(sala,"Sala Secreta")==0)
        return "Chave escondida";

    if(strcmp(sala,"Sala de Estar")==0)
        return "Relogio quebrado";

    if(strcmp(sala,"Cozinha")==0)
        return "Faca com digitais";

    if(strcmp(sala,"Jardim")==0)
        return "Lenço rasgado";

    return NULL;
}

/* ==========================
   Contador de evidências
   ========================== */
void contarPistasSuspeito(
        PistaNode *raiz,
        char suspeito[],
        int *contador) {

    if(raiz == NULL)
        return;

    contarPistasSuspeito(
        raiz->esq,
        suspeito,
        contador);

    char *s =
        encontrarSuspeito(raiz->pista);

    if(s != NULL &&
       strcmp(s, suspeito) == 0)
        (*contador)++;

    contarPistasSuspeito(
        raiz->dir,
        suspeito,
        contador);
}

/* ==========================
   verificarSuspeitoFinal()
   Julgamento final
   ========================== */
void verificarSuspeitoFinal(
        PistaNode *raiz) {

    char suspeito[50];

    printf("\n=== JULGAMENTO FINAL ===\n");

    printf("Acuse um suspeito: ");
    scanf(" %[^\n]", suspeito);

    int total = 0;

    contarPistasSuspeito(
        raiz,
        suspeito,
        &total);

    printf("\nPistas encontradas contra %s: %d\n",
           suspeito,
           total);

    if(total >= 2)
        printf("ACUSACAO CONFIRMADA!\n");
    else
        printf("PROVAS INSUFICIENTES!\n");
}

/* ==========================
   explorarSalas()
   Navegação e coleta
   ========================== */
void explorarSalas(
        Sala *atual,
        PistaNode **arvorePistas) {

    char opcao;

    while(atual != NULL) {

        printf("\n=========================\n");
        printf("Voce esta em: %s\n",
               atual->nome);

        char *pista =
            obterPista(atual->nome);

        if(pista != NULL) {

            printf("Pista encontrada: %s\n",
                   pista);

            *arvorePistas =
                inserirPista(
                    *arvorePistas,
                    pista);
        }

        printf("\n");

        if(atual->esquerda)
            printf("e - Esquerda (%s)\n",
                   atual->esquerda->nome);

        if(atual->direita)
            printf("d - Direita (%s)\n",
                   atual->direita->nome);

        printf("s - Sair\n");

        printf("Opcao: ");
        scanf(" %c",&opcao);

        if(opcao=='s')
            break;

        else if(opcao=='e' &&
                atual->esquerda)
            atual = atual->esquerda;

        else if(opcao=='d' &&
                atual->direita)
            atual = atual->direita;

        else
            printf("Opcao invalida!\n");
    }
}

/* ==========================
   MAIN
   ========================== */
int main() {

    for(int i=0;i<TAM_HASH;i++)
        tabelaHash[i] = NULL;

    /* Associação pista -> suspeito */

    inserirNaHash(
        "Pegadas de barro",
        "Carlos");

    inserirNaHash(
        "Livro roubado",
        "Ana");

    inserirNaHash(
        "Carta assinada",
        "Carlos");

    inserirNaHash(
        "Chave escondida",
        "Marcos");

    inserirNaHash(
        "Relogio quebrado",
        "Ana");

    inserirNaHash(
        "Faca com digitais",
        "Carlos");

    inserirNaHash(
        "Lenço rasgado",
        "Marcos");

    /* Mapa da mansão */

    Sala *hall =
        criarSala("Hall de Entrada");

    hall->esquerda =
        criarSala("Biblioteca");

    hall->direita =
        criarSala("Sala de Estar");

    hall->esquerda->esquerda =
        criarSala("Escritorio");

    hall->esquerda->direita =
        criarSala("Sala Secreta");

    hall->direita->esquerda =
        criarSala("Cozinha");

    hall->direita->direita =
        criarSala("Jardim");

    PistaNode *arvorePistas = NULL;

    printf("=== DETECTIVE QUEST ===\n");

    explorarSalas(
        hall,
        &arvorePistas);

    printf("\n=== PISTAS COLETADAS ===\n");

    exibirPistas(arvorePistas);

    verificarSuspeitoFinal(
        arvorePistas);

    return 0;
}