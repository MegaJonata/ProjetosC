#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// =====================
// ESTRUTURAS
// =====================

struct Territorios {
    int tropas;
    char nome[30];
    char cor[10];
};

struct Jogador {
    char nome[30];
    char cor[10];
    char *missao;
};

// =====================
// FUNÇÕES
// =====================

void limpaBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void imprimir(struct Territorios *d, int tam) {

    printf("\n===== MAPA =====\n");

    for(int i = 0; i < tam; i++) {

        printf("\n[%d] %s\n", i, d[i].nome);
        printf("COR: %s\n", d[i].cor);
        printf("TROPAS: %d\n", d[i].tropas);
    }
}

void atribuirMissao(char *destino,
                     char *missoes[],
                     int totalMissoes) {

    int sorteio = rand() % totalMissoes;

    strcpy(destino, missoes[sorteio]);
}

void atacar(struct Territorios *ataque,
            struct Territorios *defesa) {

    int dadoAtq = (rand() % 6) + 1;
    int dadoDef = (rand() % 6) + 1;

    printf("\nATACANTE TIROU: %d", dadoAtq);
    printf("\nDEFENSOR TIROU: %d\n", dadoDef);

    if(dadoAtq > dadoDef) {

        defesa->tropas--;

        printf("ATACANTE VENCEU A BATALHA!\n");

        if(defesa->tropas <= 0) {

            strcpy(defesa->cor, ataque->cor);

            defesa->tropas = 1;

            if(ataque->tropas > 1)
                ataque->tropas--;

            printf("TERRITORIO CONQUISTADO!\n");
        }
    }
    else {

        ataque->tropas--;

        printf("DEFENSOR VENCEU A BATALHA!\n");
    }
}

int verificarMissao(char *missao,
                    struct Territorios *mapa,
                    int tamanho,
                    char *corJogador) {

    int contador = 0;

    if(strcmp(missao, "Conquistar 3 territorios") == 0) {

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, corJogador) == 0)
                contador++;
        }

        return contador >= 3;
    }

    if(strcmp(missao,
              "Possuir um territorio com 10 tropas") == 0) {

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, corJogador) == 0 &&
               mapa[i].tropas >= 10)
                return 1;
        }
    }

    if(strcmp(missao,
              "Controlar todos os territorios da sua cor") == 0) {

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, corJogador) != 0)
                return 0;
        }

        return 1;
    }

    if(strcmp(missao,
              "Conquistar pelo menos 2 territorios") == 0) {

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, corJogador) == 0)
                contador++;
        }

        return contador >= 2;
    }

    if(strcmp(missao,
              "Possuir mais de 15 tropas no total") == 0) {

        int total = 0;

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, corJogador) == 0)
                total += mapa[i].tropas;
        }

        return total > 15;
    }

    return 0;
}

// =====================
// MAIN
// =====================

int main() {

    srand(time(NULL));

    int tamTerritorio;

    printf("QUANTOS TERRITORIOS TEREMOS? ");
    scanf("%d", &tamTerritorio);

    struct Territorios *distribuir;

    distribuir = calloc(
        tamTerritorio,
        sizeof(struct Territorios)
    );

    if(distribuir == NULL) {

        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    // =====================
    // JOGADORES
    // =====================

    struct Jogador jogador1;
    struct Jogador jogador2;

    strcpy(jogador1.nome, "Jogador 1");
    strcpy(jogador1.cor, "AZUL");

    strcpy(jogador2.nome, "Jogador 2");
    strcpy(jogador2.cor, "VERMELHO");

    jogador1.missao = malloc(100);
    jogador2.missao = malloc(100);

    if(jogador1.missao == NULL ||
       jogador2.missao == NULL) {

        printf("Erro ao alocar memoria!\n");

        free(distribuir);

        return 1;
    }

    // =====================
    // MISSÕES
    // =====================

    char *missoes[] = {

        "Conquistar 3 territorios",
        "Possuir um territorio com 10 tropas",
        "Controlar todos os territorios da sua cor",
        "Conquistar pelo menos 2 territorios",
        "Possuir mais de 15 tropas no total"
    };

    int totalMissoes = 5;

    atribuirMissao(
        jogador1.missao,
        missoes,
        totalMissoes
    );

    atribuirMissao(
        jogador2.missao,
        missoes,
        totalMissoes
    );

    printf("\nMISSAO DO %s: %s\n",
           jogador1.nome,
           jogador1.missao);

    printf("MISSAO DO %s: %s\n",
           jogador2.nome,
           jogador2.missao);

    // =====================
    // CADASTRO DOS TERRITÓRIOS
    // =====================

    for(int i = 0; i < tamTerritorio; i++) {

        printf("\n--- TERRITORIO %d ---\n", i);

        printf("NOME: ");
        scanf("%29s", distribuir[i].nome);

        printf("COR: ");
        scanf("%9s", distribuir[i].cor);

        printf("TROPAS: ");
        scanf("%d", &distribuir[i].tropas);
    }

    imprimir(distribuir, tamTerritorio);

    // =====================
    // TURNO
    // =====================

    int atacante;
    int defensor;

    printf("\nESCOLHA O TERRITORIO ATACANTE: ");
    scanf("%d", &atacante);

    printf("ESCOLHA O TERRITORIO DEFENSOR: ");
    scanf("%d", &defensor);

    if(atacante == defensor) {

        printf("Territorios iguais!\n");
    }
    else if(atacante < 0 ||
            atacante >= tamTerritorio ||
            defensor < 0 ||
            defensor >= tamTerritorio) {

        printf("Indice invalido!\n");
    }
    else {

        atacar(
            &distribuir[atacante],
            &distribuir[defensor]
        );
    }

    imprimir(distribuir, tamTerritorio);

    // =====================
    // VERIFICAÇÃO DE MISSÃO
    // =====================

    if(verificarMissao(
        jogador1.missao,
        distribuir,
        tamTerritorio,
        jogador1.cor)) {

        printf("\n%s VENCEU!\n",
               jogador1.nome);
    }

    if(verificarMissao(
        jogador2.missao,
        distribuir,
        tamTerritorio,
        jogador2.cor)) {

        printf("\n%s VENCEU!\n",
               jogador2.nome);
    }

    // =====================
    // LIBERA MEMÓRIA
    // =====================

    free(jogador1.missao);
    free(jogador2.missao);
    free(distribuir);

    return 0;
}