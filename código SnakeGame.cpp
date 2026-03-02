#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define name 50
#define rank 100
#define N 10   // tamanho da area do jogo

// -------------------------
// STRUCT DO JOGADOR
// -------------------------
typedef struct {
    char nome[name];
    int x, y;        // posição da cobra
    int pontos;
} Jogador;

// -------------------------
void jogar(Jogador *j);
void salvarPontuacao(Jogador j);
void verRank();
void ordemRank(Jogador r[], int n);
void desenharMapa(int cobraX, int cobraY, int comidaX, int comidaY);

// -------------------------
int main() {
    int opcao;
    Jogador jogador;

    srand(time(NULL));
    
    while (1) {
        printf("\n=== MENU COBRA ===\n");
        printf("1 - Jogar\n");
        printf("2 - Ver Ranking\n");
        printf("3 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            printf("\nDigite seu nome: ");
            scanf("%s", jogador.nome);

            jogador.x = 0;
            jogador.y = 0;
            jogador.pontos = 0;

            jogar(&jogador);
            salvarPontuacao(jogador);
        }
        else if (opcao == 2) {
            verRank();
        }
        else if (opcao == 3) {
            printf("Saindo...\n");
            break;
        }
        else {
            printf("Opcao invalida!\n");
        }
    }

    return 0;
}

// -------------------------
void jogar(Jogador *j) {
    char comando;
    int comidaX = rand() % N;
    int comidaY = rand() % N;

    while (1) {

        system("cls || clear");
	printf("Jogador: %s | Pontos: %d\n\n", j->nome, j->pontos);
	
	printf("Controles:\n");
	printf("  W = mover para cima\n");
	printf("  S = mover para baixo\n");
	printf("  A = mover para esquerda\n");
	printf("  D = mover para direita\n");
	printf("  Q = sair do jogo\n\n");
	
	printf("Legenda do mapa:\n");
	printf("  C = cobra\n");
	printf("  F = comida\n");
	printf("  . = espaco vazio\n\n");
	
	// desenha o mapa
	desenharMapa(j->x, j->y, comidaX, comidaY);
	
	printf("\nMovimento: ");

        scanf(" %c", &comando);

        if (comando == 'q' || comando == 'Q') {
            printf("Jogo encerrado!\n");
            break;
        }

        // movimentação
        if (comando == 'w' && j->x > 0) j->x--;
        if (comando == 's' && j->x < N-1) j->x++;
        if (comando == 'a' && j->y > 0) j->y--;
        if (comando == 'd' && j->y < N-1) j->y++;

        // se pegou comida
        if (j->x == comidaX && j->y == comidaY) {
            j->pontos++;
            comidaX = rand() % N;
            comidaY = rand() % N;
        }
    }
}

// -------------------------
void desenharMapa(int cobraX, int cobraY, int comidaX, int comidaY) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            if (i == cobraX && j == cobraY)
                printf(" C ");
            else if (i == comidaX && j == comidaY)
                printf(" F ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

// -------------------------
void salvarPontuacao(Jogador j) {
    FILE *f = fopen("snake_resultados.txt", "a");
    if (!f) {
        printf("Erro ao abrir arquivo!\n");
        return;
    }
    fprintf(f, "%s %d\n", j.nome, j.pontos);
    fclose(f);

    printf("Pontuacao salva com sucesso!\n");
}

// -------------------------
void verRank() {
    FILE *f = fopen("snake_resultados.txt", "r");
    if (!f) {
        printf("Nenhum resultado encontrado.\n");
        return;
    }

    Jogador ranking[rank];
    int count = 0;

    while (fscanf(f, "%s %d", ranking[count].nome, &ranking[count].pontos) != EOF) {
        count++;
        if (count >= rank) break;
    }
    fclose(f);

    ordemRank(ranking, count);

    printf("\n--- RANK DOS JOGADORES ---\n");
    for (int i = 0; i < count; i++) {
        printf("%dº - %s: %d pontos\n", i+1, ranking[i].nome, ranking[i].pontos);
    }
}

// -------------------------
void ordemRank(Jogador r[], int n) {
    Jogador temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (r[j].pontos < r[j+1].pontos) {
                temp = r[j];
                r[j] = r[j+1];
                r[j+1] = temp;
            }
        }
    }
}
