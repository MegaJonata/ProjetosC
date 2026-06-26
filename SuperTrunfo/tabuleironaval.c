#include <stdio.h>
#include <stdlib.h>

#define TAM_TABULEIRO 10
#define TAM_HAB 5
#define TAM_NAVIO 3
int TamTabu = 10, Hab = 5, TamNavio = 3;

int main() {

    int tabuleiro[TamTabu][TamTabu];
    int cone[Hab][Hab];
    int cruz[Hab][Hab];
    int octaedro[Hab][Hab];

    int i, j;


    // 1 - Inicializa o tabuleiro com água (0)

    for (i = 0; i < TamTabu; i++) {
        for (j = 0; j < TamTabu; j++) {
            tabuleiro[i][j] = 0;
        }
    }

    // 2 - Posicionamento de navios

    // Navio horizontal
    int linhaH = 2, colunaH = 3;
    for (i = 0; i < TamNavio; i++) {
        tabuleiro[linhaH][colunaH + i] = 3;
    }

    // Navio vertical
    int linhaV = 6, colunaV = 1;
    for (i = 0; i < TamNavio; i++) {
        tabuleiro[linhaV + i][colunaV] = 3;
    }

    // Navio diagonal principal
    int linhaD1 = 0, colunaD1 = 0;
    for (i = 0; i < TamNavio; i++) {
        tabuleiro[linhaD1 + i][colunaD1 + i] = 3;
    }

    // Navio diagonal secundária
    int linhaD2 = 3, colunaD2 = 9;
    for (i = 0; i < TamNavio; i++) {
        tabuleiro[linhaD2 + i][colunaD2 - i] = 3;
    }

    // 3 - Construção da habilidade CONE
    
    for (i = 0; i < Hab; i++) {
        for (j = 0; j < Hab; j++) {

            if (j >= Hab/2 - i && j <= Hab/2 + i)
                cone[i][j] = 1;
            else
                cone[i][j] = 0;
        }
    }

    // 4 - Construção da habilidade CRUZ

    for (i = 0; i < Hab; i++) {
        for (j = 0; j < Hab; j++) {

            if (i == Hab/2 || j == Hab/2)
                cruz[i][j] = 1;
            else
                cruz[i][j] = 0;
        }
    }

    // 5 - Construção da habilidade OCTAEDRO (losango)

    for (i = 0; i < Hab; i++) {
        for (j = 0; j < Hab; j++) {

            if (abs(i - Hab/2) + abs(j - Hab/2) <= Hab/2)
                octaedro[i][j] = 1;
            else
                octaedro[i][j] = 0;
        }
    }

    // 6 - Aplicar habilidade CONE no tabuleiro
    
    int origemConeL = 5, origemConeC = 5;

    for (i = 0; i < Hab; i++) {
        for (j = 0; j < Hab; j++) {

            if (cone[i][j] == 1) {

                int linhaTab = origemConeL + i - Hab/2;
                int colunaTab = origemConeC + j - Hab/2;

                if (linhaTab >= 0 && linhaTab < Hab &&
                    colunaTab >= 0 && colunaTab < Hab) {

                    if (tabuleiro[linhaTab][colunaTab] == 0)
                        tabuleiro[linhaTab][colunaTab] = 5;
                }
            }
        }
    }

    // 7 - Aplicar habilidade CRUZ

    int origemCruzL = 2, origemCruzC = 7;

    for (i = 0; i < Hab; i++) {
        for (j = 0; j < Hab; j++) {

            if (cruz[i][j] == 1) {

                int linhaTab = origemCruzL + i - Hab/2;
                int colunaTab = origemCruzC + j - Hab/2;

                if (linhaTab >= 0 && linhaTab < TamTabu &&
                    colunaTab >= 0 && colunaTab < TamTabu) {

                    if (tabuleiro[linhaTab][colunaTab] == 0)
                        tabuleiro[linhaTab][colunaTab] = 5;
                }
            }
        }
    }

    // 8 - Aplicar habilidade OCTAEDRO

    int origemOctL = 7, origemOctC = 7;

    for (i = 0; i < Hab; i++) {
        for (j = 0; j < Hab; j++) {

            if (octaedro[i][j] == 1) {

                int linhaTab = origemOctL + i - Hab/2;
                int colunaTab = origemOctC + j - Hab/2;

                if (linhaTab >= 0 && linhaTab < TamTabu &&
                    colunaTab >= 0 && colunaTab < TamTabu) {

                    if (tabuleiro[linhaTab][colunaTab] == 0)
                        tabuleiro[linhaTab][colunaTab] = 5;
                }
            }
        }
    }

    // 9 - Exibir tabuleiro

    printf("\nTABULEIRO BATALHA NAVAL\n\n");

    for (i = 0; i < TamTabu; i++) {
        for (j = 0; j < TamTabu; j++) {

            if (tabuleiro[i][j] == 0)
                printf("0 ");
            else if (tabuleiro[i][j] == 3)
                printf("3 ");
            else if (tabuleiro[i][j] == 5)
                printf("5 ");
        }

        printf("\n");
    }

    return 0;
}