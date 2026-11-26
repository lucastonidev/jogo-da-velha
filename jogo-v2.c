#include <stdio.h>

#define VAZIO ' '
#define HUMANO 'X'
#define COMPUTADOR 'O'

// Codigos ANSI para deixar o texto em negrito no terminal (Desafio Grupo 5)
#define NEGRITO "\033[1m"
#define RESET "\033[0m"

void inicializarTabuleiro(char tab[3][3]);
void exibirTabuleiro(char tab[3][3], int destaque[3][3]);
int verificarVitoria(char tab[3][3], char simbolo, int destaque[3][3]);
int verificarEmpate(char tab[3][3]);
void limparBuffer(void);
int escolherPrimeiroJogador(void);
void jogadaHumano(char tab[3][3]);
int minimax(char tab[3][3], int vezComputador);
void jogadaComputador(char tab[3][3]);

void inicializarTabuleiro(char tab[3][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            tab[i][j] = VAZIO;
        }
    }
}

void exibirTabuleiro(char tab[3][3], int destaque[3][3]) {
    int i, j;
    printf("\n    0   1   2\n");
    for (i = 0; i < 3; i++) {
        printf(" %d ", i);
        for (j = 0; j < 3; j++) {
            if (destaque != NULL && destaque[i][j] == 1) {
                printf(" " NEGRITO "%c" RESET " ", tab[i][j]);
            } else {
                printf(" %c ", tab[i][j]);
            }
            if (j < 2) {
                printf("|");
            }
        }
        printf("\n");
        if (i < 2) {
            printf("   ---+---+---\n");
        }
    }
    printf("\n");
}

// Verifica se o simbolo venceu. Se 'destaque' nao for NULL, marca as 3 posicoes vencedoras.
int verificarVitoria(char tab[3][3], char simbolo, int destaque[3][3]) {
    int i;

    // Verifica linhas
    for (i = 0; i < 3; i++) {
        if (tab[i][0] == simbolo && tab[i][1] == simbolo && tab[i][2] == simbolo) {
            if (destaque != NULL) {
                destaque[i][0] = 1;
                destaque[i][1] = 1;
                destaque[i][2] = 1;
            }
            return 1;
        }
    }

    // Verifica colunas
    for (i = 0; i < 3; i++) {
        if (tab[0][i] == simbolo && tab[1][i] == simbolo && tab[2][i] == simbolo) {
            if (destaque != NULL) {
                destaque[0][i] = 1;
                destaque[1][i] = 1;
                destaque[2][i] = 1;
            }
            return 1;
        }
    }

    // Verifica diagonal principal
    if (tab[0][0] == simbolo && tab[1][1] == simbolo && tab[2][2] == simbolo) {
        if (destaque != NULL) {
            destaque[0][0] = 1;
            destaque[1][1] = 1;
            destaque[2][2] = 1;
        }
        return 1;
    }

    // Verifica diagonal secundaria
    if (tab[0][2] == simbolo && tab[1][1] == simbolo && tab[2][0] == simbolo) {
        if (destaque != NULL) {
            destaque[0][2] = 1;
            destaque[1][1] = 1;
            destaque[2][0] = 1;
        }
        return 1;
    }

    return 0;
}

// Retorna 1 se nao houver mais espacos vazios no tabuleiro
int verificarEmpate(char tab[3][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (tab[i][j] == VAZIO) {
                return 0;
            }
        }
    }
    return 1;
}

// Limpa caracteres extras do teclado para evitar loop infinito no scanf
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Pergunta ao usuario quem inicia a partida
int escolherPrimeiroJogador(void) {
    int opcao;
    while (1) {
        printf("Quem comeca o jogo?\n");
        printf("1 - Jogador (X)\n");
        printf("2 - Computador (O)\n");
        printf("Escolha: ");

        if (scanf("%d", &opcao) == 1 && (opcao == 1 || opcao == 2)) {
            limparBuffer();
            return opcao;
        }

        printf("Opcao invalida! Digite 1 ou 2.\n\n");
        limparBuffer();
    }
}

// Le e valida a jogada do jogador humano
void jogadaHumano(char tab[3][3]) {
    int linha, coluna;
    char separador;
    char entrada[100];
    while (1) {
        printf("Sua vez (X). Digite linha e coluna (0 a 2): ");
        if (fgets(entrada, sizeof(entrada), stdin) == NULL || sscanf(entrada, "%d%c%d", &linha, &separador, &coluna) != 3 ||separador != ' ') {
            printf("\nEntrada invalida! Digite linha e coluna separados por espaco.\n");
            continue;
        }

        if (linha < 0 || linha > 2 || coluna < 0 || coluna > 2) {
            printf("\nPosicao fora do tabuleiro! Use valores de 0 a 2.\n");
            continue;
        }

        if (tab[linha][coluna] != VAZIO) {
            printf("\nEssa posicao ja esta ocupada! Tente outra.\n");
            continue;
        }

        tab[linha][coluna] = HUMANO;
        break;
    }
}

/*
 * Funcao Minimax: simula todas as jogadas possiveis a partir do estado atual.
 * Retorna:
 *   1  se o computador vence
 *  -1  se o humano vence
 *   0  se der empate
 * Assim, o computador sempre escolhe o caminho que garante vitoria ou empate.
 */
int minimax(char tab[3][3], int vezComputador) {
    int i, j, pontos, melhorPontos;

    if (verificarVitoria(tab, COMPUTADOR, NULL)) return 1;
    if (verificarVitoria(tab, HUMANO, NULL)) return -1;
    if (verificarEmpate(tab)) return 0;

    if (vezComputador) {
        // Computador tenta maximizar a pontuacao
        melhorPontos = -10;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                if (tab[i][j] == VAZIO) {
                    tab[i][j] = COMPUTADOR;
                    pontos = minimax(tab, 0);
                    tab[i][j] = VAZIO;
                    if (pontos > melhorPontos) {
                        melhorPontos = pontos;
                    }
                }
            }
        }
        return melhorPontos;
    } else {
        // Simula o humano tentando minimizar a pontuacao do computador
        melhorPontos = 10;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                if (tab[i][j] == VAZIO) {
                    tab[i][j] = HUMANO;
                    pontos = minimax(tab, 1);
                    tab[i][j] = VAZIO;
                    if (pontos < melhorPontos) {
                        melhorPontos = pontos;
                    }
                }
            }
        }
        return melhorPontos;
    }
}

// Testa todas as casas vazias usando o minimax e faz a melhor jogada possivel
void jogadaComputador(char tab[3][3]) {
    int i, j;
    int melhorPontos = -10;
    int melhorLinha = -1, melhorColuna = -1;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (tab[i][j] == VAZIO) {
                tab[i][j] = COMPUTADOR;
                int pontos = minimax(tab, 0);
                tab[i][j] = VAZIO;

                if (pontos > melhorPontos) {
                    melhorPontos = pontos;
                    melhorLinha = i;
                    melhorColuna = j;
                }
            }
        }
    }

    if (melhorLinha != -1 && melhorColuna != -1) {
        tab[melhorLinha][melhorColuna] = COMPUTADOR;
        printf("Computador (O) jogou na linha %d, coluna %d.\n", melhorLinha, melhorColuna);
    }
}

int main(void) {
    char tabuleiro[3][3];
    int destaque[3][3] = {0}; // Matriz para marcar as casas vencedoras em negrito
    int vez, fim = 0;
    char vencedor = VAZIO;

    inicializarTabuleiro(tabuleiro);

    printf("=== JOGO DA VELHA ===\n\n");
    vez = escolherPrimeiroJogador(); // 1 = Humano, 2 = Computador

    while (!fim) {
        exibirTabuleiro(tabuleiro, NULL);

        if (vez == 1) {
            jogadaHumano(tabuleiro);
            if (verificarVitoria(tabuleiro, HUMANO, destaque)) {
                vencedor = HUMANO;
                fim = 1;
            }
        } else {
            jogadaComputador(tabuleiro);
            if (verificarVitoria(tabuleiro, COMPUTADOR, destaque)) {
                vencedor = COMPUTADOR;
                fim = 1;
            }
        }

        if (!fim && verificarEmpate(tabuleiro)) {
            fim = 1;
        }

        // Alterna a vez entre 1 (Humano) e 2 (Computador)
        if (!fim) {
            vez = (vez == 1) ? 2 : 1;
        }
    }

    // Exibe o tabuleiro final com a linha/coluna/diagonal vitoriosa em negrito
    printf("\n=== FIM DE JOGO ===\n");
    exibirTabuleiro(tabuleiro, destaque);

    if (vencedor == COMPUTADOR) {
        printf("Vitoria do Computador (O)!\n");
    } else if (vencedor == HUMANO) {
        printf("Vitoria do Jogador (X)!\n");
    } else {
        printf("Empate!\n");
    }

    return 0;
}