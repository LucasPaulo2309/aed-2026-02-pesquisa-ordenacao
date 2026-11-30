/* =====================================================================
   main.c  -  Programa de testes e medicao de tempo (Parte 2)
   Algoritmos e Estruturas de Dados - 2026-02
   ===================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ordenacao.h"

#define FAIXA 1000000   /* valores sorteados entre 0 e FAIXA - 1 */

/* Gerador deterministico: produz os mesmos vetores em qualquer maquina */
static unsigned long semente = 12345UL;

static int proximo_aleatorio(int limite)
{
    semente = semente * 1103515245UL + 12345UL;
    return (int) ((semente >> 16) % (unsigned long) limite);
}

typedef enum { ALEATORIO, ORDENADO, INVERTIDO } Cenario;

static const char *CENARIOS[3] = { "aleatorio", "ordenado", "invertido" };

enum { BUBBLE, INSERTION, SELECTION, MERGE, QUICK_M3, COUNTING, QUICK_ING };

static const char *NOMES[7] = {
    "Bubble Sort", "Insertion Sort", "Selection Sort", "Merge Sort",
    "Quick Sort M3", "Counting Sort", "Quick Sort ing."
};

static void preenche(int v[], int n, Cenario c)
{
    int i, escala;
    long long passo = (n > 1) ? (long long) (n - 1) : 1LL;

    semente = 12345UL;
    for (i = 0; i < n; i++) {
        escala = (int) (((long long) i * (FAIXA - 1)) / passo);
        switch (c) {
            case ALEATORIO:
                v[i] = proximo_aleatorio(FAIXA);
                break;
            case ORDENADO:
                v[i] = escala;
                break;
            case INVERTIDO:
                v[i] = (FAIXA - 1) - escala;
                break;
        }
    }
}

static void executa(int alg, int v[], int n)
{
    switch (alg) {
        case BUBBLE:
            bubble_sort(v, n);
            break;
        case INSERTION:
            insertion_sort(v, n);
            break;
        case SELECTION:
            selection_sort(v, n);
            break;
        case MERGE:
            merge_sort(v, n);
            break;
        case QUICK_M3:
            quick_sort_m3(v, n);
            break;
        case COUNTING:
            counting_sort(v, n, FAIXA);
            break;
        case QUICK_ING:
            quick_sort_ingenuo(v, n);
            break;
    }
}

/* Confere se o vetor ficou em ordem crescente ao final da ordenacao */
static int esta_ordenado(const int v[], int n)
{
    int i;
    for (i = 1; i < n; i++) {
        if (v[i - 1] > v[i]) {
            return 0;
        }
    }
    return 1;
}

/* Mede o tempo medio da ordenacao; se for muito curto para o relogio,
   repete e desconta o custo de restaurar o vetor de trabalho */
static double mede(int alg, int n, Cenario c, int *ok)
{
    int *mestre = (int *) malloc((size_t) n * sizeof(int));
    int *v = (int *) malloc((size_t) n * sizeof(int));
    clock_t t0, t1;
    double t_total, t_copias;
    int r, reps;

    if (mestre == NULL || v == NULL) {
        free(mestre);
        free(v);
        *ok = 0;
        return -1.0;
    }

    preenche(mestre, n, c);

    /* Medicao isolada: apenas a chamada da ordenacao fica entre t0 e t1 */
    memcpy(v, mestre, (size_t) n * sizeof(int));
    t0 = clock();
    executa(alg, v, n);
    t1 = clock();
    t_total = (double) (t1 - t0) / CLOCKS_PER_SEC;
    *ok = esta_ordenado(v, n);

    if (*ok && t_total < 0.05) {
        reps = (t_total > 0.0) ? (int) (0.3 / t_total) + 1 : 200;
        if (reps > 20000) {
            reps = 20000;
        }

        t0 = clock();
        for (r = 0; r < reps; r++) {
            memcpy(v, mestre, (size_t) n * sizeof(int));
            executa(alg, v, n);
        }
        t1 = clock();
        t_total = (double) (t1 - t0) / CLOCKS_PER_SEC;

        /* Mede apenas o custo de copia para descontar do tempo total */
        t0 = clock();
        for (r = 0; r < reps; r++) {
            memcpy(v, mestre, (size_t) n * sizeof(int));
        }
        t1 = clock();
        t_copias = (double) (t1 - t0) / CLOCKS_PER_SEC;

        t_total = (t_total - t_copias) / reps;
        if (t_total < 0.0) {
            t_total = 0.0;
        }
    }

    free(mestre);
    free(v);
    return t_total;
}

static void tabela(const char *rotulo, const int alg[], int qtd_alg,
                   const int tam[], int qtd_tam, int so_aleatorio)
{
    int a, t, c, ok, ultimo_cenario;
    double tempos[8];

    printf("\n=========== %s ===========\n", rotulo);
    ultimo_cenario = so_aleatorio ? 1 : 3;

    for (c = 0; c < ultimo_cenario; c++) {
        printf("\nCenario: vetor %s\n", CENARIOS[c]);
        printf("%-17s", "Algoritmo");
        for (t = 0; t < qtd_tam; t++) {
            printf("%11d", tam[t]);
        }
        printf("   razao\n");

        for (a = 0; a < qtd_alg; a++) {
            printf("%-17s", NOMES[alg[a]]);
            for (t = 0; t < qtd_tam; t++) {
                tempos[t] = mede(alg[a], tam[t], (Cenario) c, &ok);
                if (!ok) {
                    printf("     FALHOU");
                } else if (tempos[t] < 0.001) {
                    printf("%11.6f", tempos[t]);
                } else {
                    printf("%11.4f", tempos[t]);
                }
            }
            if (tempos[qtd_tam - 2] > 1e-7) {
                printf("   %5.2f", tempos[qtd_tam - 1] / tempos[qtd_tam - 2]);
            }
            printf("\n");
        }
    }
}

int main(void)
{
    int quadraticos[3] = { BUBBLE, INSERTION, SELECTION };
    int tam_pequeno[4] = { 5000, 10000, 20000, 40000 };

    int eficientes[3] = { MERGE, QUICK_M3, COUNTING };
    int tam_grande[4] = { 500000, 1000000, 2000000, 4000000 };

    int pivos[2] = { QUICK_ING, QUICK_M3 };
    int tam_pivo[4] = { 2000, 4000, 8000, 16000 };

    printf("Tempos em segundos, media de execucoes com a mesma semente.\n");
    printf("A coluna 'razao' e t(2n)/t(n) entre os dois maiores tamanhos.\n");

    tabela("ALGORITMOS QUADRATICOS", quadraticos, 3, tam_pequeno, 4, 0);
    tabela("ALGORITMOS EFICIENTES", eficientes, 3, tam_grande, 4, 0);
    tabela("O PIVO DO QUICK SORT", pivos, 2, tam_pivo, 4, 0);

    return 0;
}
