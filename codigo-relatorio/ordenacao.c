/* =====================================================================
   ordenacao.c  -  Implementacao dos metodos de ordenacao
   Algoritmos e Estruturas de Dados - 2026-02
   ===================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include "ordenacao.h"

/* ---------------------------------------------------------------------
   1) BUBBLE SORT (com parada antecipada quando nao ha trocas)
   --------------------------------------------------------------------- */
void bubble_sort(int v[], int n)
{
    int i, j, tmp, trocou;

    for (i = 0; i < n - 1; i++) {
        trocou = 0;
        for (j = 0; j < n - 1 - i; j++) {
            if (v[j] > v[j + 1]) {
                tmp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = tmp;
                trocou = 1;
            }
        }
        /* Se nao houve troca na passagem, o vetor ja esta ordenado */
        if (trocou == 0) {
            return;
        }
    }
}

/* ---------------------------------------------------------------------
   2) INSERTION SORT
   --------------------------------------------------------------------- */
void insertion_sort(int v[], int n)
{
    int i, j, chave;

    for (i = 1; i < n; i++) {
        chave = v[i];
        j = i - 1;
        /* Desloca elementos maiores para a direita para abrir espaco */
        while (j >= 0 && v[j] > chave) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

/* ---------------------------------------------------------------------
   3) SELECTION SORT
   --------------------------------------------------------------------- */
void selection_sort(int v[], int n)
{
    int i, j, menor, tmp;

    for (i = 0; i < n - 1; i++) {
        menor = i;
        for (j = i + 1; j < n; j++) {
            if (v[j] < v[menor]) {
                menor = j;
            }
        }
        if (menor != i) {
            tmp = v[i];
            v[i] = v[menor];
            v[menor] = tmp;
        }
    }
}

/* ---------------------------------------------------------------------
   4) MERGE SORT (usa vetor auxiliar de tamanho n -> memoria extra O(n))
   --------------------------------------------------------------------- */
static void intercala(int v[], int ini, int meio, int fim, int aux[])
{
    int i = ini, j = meio + 1, k = ini;

    while (i <= meio && j <= fim) {
        /* <= garante estabilidade preservando a ordem relativa em empates */
        if (v[i] <= v[j]) {
            aux[k++] = v[i++];
        } else {
            aux[k++] = v[j++];
        }
    }
    while (i <= meio) {
        aux[k++] = v[i++];
    }
    while (j <= fim) {
        aux[k++] = v[j++];
    }
    for (k = ini; k <= fim; k++) {
        v[k] = aux[k];
    }
}

static void merge_rec(int v[], int ini, int fim, int aux[])
{
    int meio;

    if (ini >= fim) {
        return;
    }
    meio = ini + (fim - ini) / 2;
    merge_rec(v, ini, meio, aux);
    merge_rec(v, meio + 1, fim, aux);
    intercala(v, ini, meio, fim, aux);
}

void merge_sort(int v[], int n)
{
    int *aux;

    if (n <= 1) {
        return;
    }
    aux = (int *) malloc((size_t) n * sizeof(int));
    if (aux == NULL) {
        fprintf(stderr, "ERRO: sem memoria para o vetor auxiliar.\n");
        return;
    }
    merge_rec(v, 0, n - 1, aux);
    free(aux);
}

/* ---------------------------------------------------------------------
   5a) QUICK SORT INGENUO - pivo no ultimo elemento (particao de Lomuto)
   --------------------------------------------------------------------- */
static int particiona(int v[], int ini, int fim)
{
    int pivo = v[fim];
    int i = ini - 1;
    int j, tmp;

    for (j = ini; j < fim; j++) {
        if (v[j] <= pivo) {
            i++;
            tmp = v[i];
            v[i] = v[j];
            v[j] = tmp;
        }
    }
    tmp = v[i + 1];
    v[i + 1] = v[fim];
    v[fim] = tmp;
    return i + 1;
}

static void quick_rec(int v[], int ini, int fim)
{
    int p;

    if (ini >= fim) {
        return;
    }
    p = particiona(v, ini, fim);
    quick_rec(v, ini, p - 1);
    quick_rec(v, p + 1, fim);
}

void quick_sort_ingenuo(int v[], int n)
{
    if (n <= 1) {
        return;
    }
    quick_rec(v, 0, n - 1);
}

/* ---------------------------------------------------------------------
   5b) QUICK SORT COM MEDIANA DE TRES
   --------------------------------------------------------------------- */
static void troca(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

static void mediana_de_tres(int v[], int ini, int fim)
{
    int meio = ini + (fim - ini) / 2;

    if (v[meio] < v[ini]) {
        troca(&v[meio], &v[ini]);
    }
    if (v[fim] < v[ini]) {
        troca(&v[fim], &v[ini]);
    }
    if (v[fim] < v[meio]) {
        troca(&v[fim], &v[meio]);
    }
    /* Coloca a mediana no fim para reaproveitar a particao de Lomuto */
    troca(&v[meio], &v[fim]);
}

static void quick_m3_rec(int v[], int ini, int fim)
{
    int p;

    if (ini >= fim) {
        return;
    }
    mediana_de_tres(v, ini, fim);
    p = particiona(v, ini, fim);
    quick_m3_rec(v, ini, p - 1);
    quick_m3_rec(v, p + 1, fim);
}

void quick_sort_m3(int v[], int n)
{
    if (n <= 1) {
        return;
    }
    quick_m3_rec(v, 0, n - 1);
}

/* ---------------------------------------------------------------------
   6) COUNTING SORT - exige faixa conhecida de valores: 0 .. k-1
   --------------------------------------------------------------------- */
void counting_sort(int v[], int n, int k)
{
    int *cont;
    int *saida;
    int i;

    if (n <= 1 || k <= 0) {
        return;
    }
    cont = (int *) calloc((size_t) k, sizeof(int));
    saida = (int *) malloc((size_t) n * sizeof(int));

    if (cont == NULL || saida == NULL) {
        fprintf(stderr, "ERRO: sem memoria no counting_sort.\n");
        free(cont);
        free(saida);
        return;
    }

    for (i = 0; i < n; i++) {
        cont[v[i]]++;
    }
    for (i = 1; i < k; i++) {
        cont[i] += cont[i - 1];
    }
    /* Percorrer de tras para frente preserva a estabilidade */
    for (i = n - 1; i >= 0; i--) {
        saida[--cont[v[i]]] = v[i];
    }
    for (i = 0; i < n; i++) {
        v[i] = saida[i];
    }

    free(cont);
    free(saida);
}
