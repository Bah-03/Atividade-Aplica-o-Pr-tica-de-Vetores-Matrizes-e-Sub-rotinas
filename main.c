#include <stdio.h>
#include <stdlib.h>

#define MAX_ATLETAS 50
#define MAX_PROVAS 10

// ===== PROTÓTIPOS =====
void cadastrarAtletas(char nome[][50], int n);
void cadastrarPontuacoes(char nome[][50], float pontos[][MAX_PROVAS], int n, int p);
void calcularMedias(float pontos[][MAX_PROVAS], float medias[], int n, int p);
void ordenarRanking(float medias[], int ranking[], int n);

int contarEmpate(float medias[], int ranking[], int inicio, int n);
void realizarDesempateGrupo(char nome[][50], float desempate[], int ranking[], int inicio, int qtd);
void ajustarRankingGrupo(float desempate[], int ranking[], int inicio, int qtd);

void mostrarRelatorio(char nome[][50], char competicao[], float medias[], int ranking[], int n);

// ===== MAIN =====
int main() {

    int qtdAtletas, qtdProvas;
    char competicao[30];

    char nome[MAX_ATLETAS][50];
    float pontos[MAX_ATLETAS][MAX_PROVAS];
    float medias[MAX_ATLETAS];
    float desempate[MAX_ATLETAS];
    int ranking[MAX_ATLETAS];

    printf("=== SPORTRANKING - SISTEMA DE CLASSIFICACAO DE ATLETAS ===\n");

    printf("Informe a competicao (sem espacos): ");
    scanf("%29s", competicao);

    printf("Quantos atletas irao participar? (max %d): ", MAX_ATLETAS);
    scanf("%d", &qtdAtletas);

    if (qtdAtletas <= 0 || qtdAtletas > MAX_ATLETAS) {
        printf("Quantidade invalida de atletas.\n");
        return 0;
    }

    printf("Quantas provas terao? (max %d): ", MAX_PROVAS);
    scanf("%d", &qtdProvas);

    if (qtdProvas <= 0 || qtdProvas > MAX_PROVAS) {
        printf("Quantidade invalida de provas.\n");
        return 0;
    }

    cadastrarAtletas(nome, qtdAtletas);
    cadastrarPontuacoes(nome, pontos, qtdAtletas, qtdProvas);
    calcularMedias(pontos, medias, qtdAtletas, qtdProvas);
    ordenarRanking(medias, ranking, qtdAtletas);

    // ===== DESEMPATE EM TODAS AS POSICOES =====
    int i = 0, qtd;

    while (i < qtdAtletas) {
        qtd = contarEmpate(medias, ranking, i, qtdAtletas);

        if (qtd > 1) {
            printf("\n*** EMPATE NA POSICAO %d! REALIZANDO DESEMPATE ***\n", i + 1);
            realizarDesempateGrupo(nome, desempate, ranking, i, qtd);
            ajustarRankingGrupo(desempate, ranking, i, qtd);
        }

        i += qtd;
    }

    mostrarRelatorio(nome, competicao, medias, ranking, qtdAtletas);

    return 0;
}

// ===== PROCEDIMENTOS =====

void cadastrarAtletas(char nome[][50], int n) {
    int i;
    printf("\n=== CADASTRO DE ATLETAS ===\n");
    for (i = 0; i < n; i++) {
        printf("Nome do atleta %d (sem espacos): ", i + 1);
        scanf("%49s", nome[i]);
    }
}

void cadastrarPontuacoes(char nome[][50], float pontos[][MAX_PROVAS], int n, int p) {
    int i, j;
    printf("\n=== REGISTRO DE PONTUACOES ===\n");
    for (i = 0; i < n; i++) {
        printf("\nPontuacoes de %s:\n", nome[i]);
        for (j = 0; j < p; j++) {
            printf("Prova %d: ", j + 1);
            scanf("%f", &pontos[i][j]);
        }
    }
}

void calcularMedias(float pontos[][MAX_PROVAS], float medias[], int n, int p) {
    int i, j;
    float soma;
    for (i = 0; i < n; i++) {
        soma = 0;
        for (j = 0; j < p; j++) soma += pontos[i][j];
        medias[i] = soma / p;
    }
}

void ordenarRanking(float medias[], int ranking[], int n) {
    int i, j, temp;
    for (i = 0; i < n; i++) ranking[i] = i;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (medias[ranking[j]] > medias[ranking[i]]) {
                temp = ranking[i];
                ranking[i] = ranking[j];
                ranking[j] = temp;
            }
        }
    }
}

// ===== FUNCOES DE DESEMPATE =====

// Conta quantos atletas estao empatados a partir de uma posicao
int contarEmpate(float medias[], int ranking[], int inicio, int n) {
    int i, cont = 1;
    float valor = medias[ranking[inicio]];

    for (i = inicio + 1; i < n; i++) {
        if (medias[ranking[i]] == valor)
            cont++;
        else
            break;
    }
    return cont;
}

void realizarDesempateGrupo(char nome[][50], float desempate[], int ranking[], int inicio, int qtd) {
    int i, idx;
    printf("\n=== PROVA DE DESEMPATE ===\n");

    for (i = 0; i < qtd; i++) {
        idx = ranking[inicio + i];
        printf("Pontuacao de %s: ", nome[idx]);
        scanf("%f", &desempate[i]);
    }
}

void ajustarRankingGrupo(float desempate[], int ranking[], int inicio, int qtd) {
    int i, j, temp;
    float t;

    for (i = 0; i < qtd - 1; i++) {
        for (j = i + 1; j < qtd; j++) {
            if (desempate[j] > desempate[i]) {

                temp = ranking[inicio + i];
                ranking[inicio + i] = ranking[inicio + j];
                ranking[inicio + j] = temp;

                t = desempate[i];
                desempate[i] = desempate[j];
                desempate[j] = t;
            }
        }
    }
}

void mostrarRelatorio(char nome[][50], char competicao[], float medias[], int ranking[], int n) {
    int i, idx;

    printf("\n=== RELATORIO FINAL - SPORTRANKING ===\n");
    printf("Competicao: %s\n\n", competicao);

    for (i = 0; i < n; i++) {
        idx = ranking[i];

        printf("%dº lugar - %s | Media: %.2f", i + 1, nome[idx], medias[idx]);

        if (i == 0) printf(" | Medalha: OURO");
        else if (i == 1) printf(" | Medalha: PRATA");
        else if (i == 2) printf(" | Medalha: BRONZE");

        printf("\n");
    }
}
